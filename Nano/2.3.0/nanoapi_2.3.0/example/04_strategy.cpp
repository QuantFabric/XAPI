// 第 4 课：单合约策略。假设账户只交易该合约，且没有其他合约的昨仓。
// 默认不模拟行情。就绪后收到任何已报委托都会尝试撤单，请用独立模拟账户。
#include "HSNanoApi.h"

#include <atomic>
#include <chrono>
#include <csignal>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <map>
#include <thread>
#include <utility>

volatile std::sig_atomic_t stopRequested = 0;

void HandleSignal(int)
{
    stopRequested = 1;
}

class MyStrategy : public HSNanoSpi
{
public:
    MyStrategy(HSNanoApi *api, const char *instrumentId)
        : api_(api), instrumentId_(instrumentId) {}

    // 每条满足条件的行情都发一笔限价开仓单。
    void OnMarketData(double lastPrice)
    {
        if (!ready_)
            return;

        if (lastPrice > 100)
            Sell(lastPrice, 1);
        else if (lastPrice < 100)
            Buy(lastPrice, 1);
    }

    // 每个实例只加载一次昨仓，净仓等于多头手数减空头手数。
    void OnInitReady() override
    {
        tradingDay_ = api_->GetTradingDay();
        const auto *info = api_->GetInstrumentInfoByID(instrumentId_);
        auto *pre = api_->GetPrePosition();
        if (!info || !info->Instrument || !pre || pre->ErrorID() != 0)
        {
            std::printf("无法加载合约 %s 或日初持仓，暂停交易\n", instrumentId_);
            return;
        }
        for (int i = 0; i < pre->Count(); ++i)
        {
            const auto *p = pre->Get(i);
            netPosition_ += p->Direction == HS_DC_Buy ? p->YdPositionVolume : -p->YdPositionVolume;
        }
        instrumentInfo_ = info;
    }

    void OnRtnOrder(const NanoOrder *order) override
    {
        // 恢复和实时回报都覆盖原记录。零号补单用交易所和主场单号区分。
        if (order->SessionID == 0 && order->OrderRef == 0)
            zeroOrders_[{order->ExchangeID, order->OrderSysID}] = *order;
        else
            orders_[{order->SessionID, order->OrderRef}] = *order;

        std::printf("委托回报 OrderRef=%lld Status=%c\n", order->OrderRef, order->OrderStatus);
        // 首启和重连回放期间不撤单。就绪后不区分委托来源。
        if (ready_ && order->OrderStatus == HS_OS_Reported)
            Cancel(*order);
    }

    // 恢复和实时成交走同一条路径。买入增加净仓，卖出减少净仓。
    void OnRtnTrade(const NanoTrade *trade) override
    {
        netPosition_ += trade->Direction == HS_DC_Buy ? trade->TradeVolume : -trade->TradeVolume;
        std::printf("成交 %lld，%s 净仓=%d\n", trade->TradeID, instrumentId_, netPosition_);
    }

    void OnReady() override
    {
        // 首启和同日重连都在委托、成交回放完成后刷新会话号。
        sessionId_ = api_->GetSessionID();
        std::printf("[OnReady] 交易日=%d 会话号=%d 委托=%zu 笔 %s 净仓=%d\n",
                    tradingDay_, sessionId_, orders_.size() + zeroOrders_.size(),
                    instrumentId_, netPosition_);
        ready_ = sessionId_ > 0 && instrumentInfo_ != nullptr;
    }

    void OnEvent(int eventType) override
    {
        ready_ = false;
        if (eventType == HS_ET_NeedRestart)
            needRestart = true;
        else if (eventType == HS_ET_TradeDisConnect)
            std::printf("暂停交易，等待自动重连\n");
    }

    void OnRspFailedSubmitOrder(const NanoOrderError *error) override
    {
        std::printf("报单 %lld 被拒 ErrorID=%d\n", error->OrderRef, error->ErrorID);
    }

    void OnRspFailedCancelOrder(const NanoCancelOrderError *error) override
    {
        std::printf("撤单 %lld 被拒 ErrorID=%d\n", error->OrderRef, error->ErrorID);
    }

    std::atomic<bool> needRestart{false};

private:
    void Buy(double price, int volume)
    {
        SubmitOrder(HS_DC_Buy, price, volume);
    }

    void Sell(double price, int volume)
    {
        SubmitOrder(HS_DC_Sell, price, volume);
    }

    void SubmitOrder(int direction, double price, int volume)
    {
        NanoSubmitOrder order{};
        order.Direction = direction;
        order.OffsetFlag = HS_OF_Open;
        order.OrderCommand = HS_CT_Limit;
        order.OrderPrice = price;
        order.OrderVolume = volume;
        order.OrderRef = api_->GetNextOrderRef();
        if (order.OrderRef == 0)
            return;

        int ret = api_->SubmitOrder(&order, instrumentInfo_);
        if (ret != 0)
            std::printf("报单发送失败 ErrorID=%d\n", ret);
    }

    void Cancel(const NanoOrder &order)
    {
        NanoCancelOrder cancel{};
        cancel.SessionID = order.SessionID;
        cancel.OrderRef = order.OrderRef;
        int ret = api_->CancelOrder(&cancel);
        if (ret != 0)
            std::printf("撤单发送失败 ErrorID=%d\n", ret);
    }

    HSNanoApi *api_;
    const char *instrumentId_;
    const NanoInstrumentInfo *instrumentInfo_{nullptr};

    // 以下业务数据只在 SDK 串行回调中读写。
    int tradingDay_{0};
    int sessionId_{0};
    int netPosition_{0};
    std::map<std::pair<int, NanoRef>, NanoOrder> orders_;
    std::map<std::pair<int, NanoOrderSysID>, NanoOrder> zeroOrders_;

    std::atomic<bool> ready_{false};
};

int main(int argc, char *argv[])
{
    if (argc < 8)
    {
        std::printf("请通过 ./run.sh 04 运行本课程。\n");
        return 1;
    }

    NanoLogin login{};
    std::strncpy(login.AccountID, argv[2], sizeof(login.AccountID) - 1);
    std::strncpy(login.Password, argv[3], sizeof(login.Password) - 1);
    login.BindSessionID = std::atoi(argv[4]);
    std::strncpy(login.AppID, argv[5], sizeof(login.AppID) - 1);
    std::strncpy(login.AuthCode, argv[6], sizeof(login.AuthCode) - 1);

    std::signal(SIGINT, HandleSignal);
    std::signal(SIGTERM, HandleSignal);
    while (!stopRequested)
    {
        HSNanoApi *api = NewNanoApi(argv[1]);
        if (!api)
            return 1;

        MyStrategy spi(api, argv[7]);
        int ret = api->Start(&spi, &login);
        if (ret != 0)
        {
            std::printf("Start ErrorID=%d\n", ret);
            ReleaseNanoApi(api);
            return 1;
        }

        // 同步查询放在主线程。静态快照由 SDK 管理，动态查询结果需释放。
        if (auto *fund = api->QryFund())
        {
            if (fund->ErrorID() == 0 && fund->Count() > 0)
                std::printf("可用资金=%.2f\n", fund->Get(0)->AvailableBalance);
            else
                std::printf("QryFund ErrorID=%d\n", fund->ErrorID());
            fund->Release();
        }

        while (!stopRequested && !spi.needRestart)
        {
            // 接入行情时调用 OnMarketData。取消下面的注释会每秒尝试买开 1 手。
            // spi.OnMarketData(99.0);
            std::this_thread::sleep_for(std::chrono::seconds(1));
        }

        // 仅 NeedRestart 进入下一轮，新 SPI 从昨仓和当日委托、成交重新恢复。
        api->Stop();
        ReleaseNanoApi(api);
    }
    return 0;
}
