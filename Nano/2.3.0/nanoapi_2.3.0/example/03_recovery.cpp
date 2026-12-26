// 第 3 课：观察首次恢复和同日重连。全程只读，Ctrl+C 退出。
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

class RecoverySpi : public HSNanoSpi
{
public:
    explicit RecoverySpi(HSNanoApi *api) : api_(api) {}

    // 每个实例只初始化一次。同日重连保留委托表和累计成交量。
    void OnInitReady() override
    {
        auto *pre = api_->GetPrePosition();
        if (pre && pre->ErrorID() == 0)
            std::printf("[OnInitReady] 交易日=%d 日初持仓=%d 条\n", api_->GetTradingDay(), pre->Count());
    }

    void OnRtnOrder(const NanoOrder *order) override
    {
        // 恢复与实时回报都按键覆盖。零号补单用交易所和主场单号区分。
        if (order->SessionID == 0 && order->OrderRef == 0)
            zeroOrders_[{order->ExchangeID, order->OrderSysID}] = *order;
        else
            orders_[{order->SessionID, order->OrderRef}] = *order;
    }

    void OnRtnTrade(const NanoTrade *trade) override
    {
        // SDK 已对同一实例跨重连的成交去重。不要再累加委托中的 TradeVolume。
        tradeVolume_ += trade->TradeVolume;
    }

    void OnReady() override
    {
        std::printf("[OnReady] 恢复完成，委托 %zu 笔，累计成交 %lld 手\n",
                    orders_.size() + zeroOrders_.size(), tradeVolume_);
    }

    void OnEvent(int eventType) override
    {
        if (eventType == HS_ET_TradeDisConnect)
            std::printf("连接断开，保留本地数据，等待 SDK 自动重连\n");
        else if (eventType == HS_ET_NeedRestart)
        {
            std::printf("会话失效，通知主线程重建实例\n");
            needRestart = true;
        }
    }

    std::atomic<bool> needRestart{false};

private:
    HSNanoApi *api_;
    std::map<std::pair<int, NanoRef>, NanoOrder> orders_;
    std::map<std::pair<int, NanoOrderSysID>, NanoOrder> zeroOrders_;
    long long tradeVolume_{0};
};

int main(int argc, char *argv[])
{
    if (argc < 8)
    {
        std::printf("请通过 ./run.sh 03 运行本课程。\n");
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

        RecoverySpi spi(api);
        int ret = api->Start(&spi, &login);
        if (ret != 0)
        {
            std::printf("Start ErrorID=%d\n", ret);
            ReleaseNanoApi(api);
            return 1;
        }

        while (!stopRequested && !spi.needRestart)
            std::this_thread::sleep_for(std::chrono::milliseconds(200));

        // 仅 NeedRestart 进入下一轮，新 SPI 从空表开始恢复。
        api->Stop();
        ReleaseNanoApi(api);
    }
    return 0;
}
