// 第 2 课：首次就绪时发一笔真实委托，已报或部成后撤余量。请使用模拟环境。
#include "HSNanoApi.h"

#include <atomic>
#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <thread>

class OrderSpi : public HSNanoSpi
{
public:
    OrderSpi(HSNanoApi *api, const char *instrumentId)
        : api_(api), instrumentId_(instrumentId) {}

    void OnReady() override
    {
        if (done || orderRef_ != 0)
            return;

        const auto *info = api_->GetInstrumentInfoByID(instrumentId_);
        sessionId_ = api_->GetSessionID();
        orderRef_ = api_->GetNextOrderRef();
        if (!info || !info->Instrument || sessionId_ <= 0 || orderRef_ <= 0)
        {
            std::printf("请检查合约、会话号和报单引用\n");
            done = true;
            return;
        }

        const NanoInstrument &ins = *info->Instrument;
        NanoSubmitOrder order{};
        order.Direction = HS_DC_Buy;
        order.OffsetFlag = HS_OF_Open;
        order.OrderCommand = HS_CT_Limit;
        order.OrderPrice = ins.LowerLimitPrice;
        order.OrderVolume = ins.MinLimitOrderVolume > 0 ? ins.MinLimitOrderVolume : 1;
        order.OrderRef = orderRef_;

        std::printf("买开 %s %d 手 @ %.4f SessionID=%d OrderRef=%lld\n",
                    instrumentId_, order.OrderVolume, order.OrderPrice, sessionId_, orderRef_);
        int ret = api_->SubmitOrder(&order, info);
        if (ret != 0)
        {
            std::printf("报单发送失败 ErrorID=%d\n", ret);
            done = true;
        }
    }

    void OnRtnOrder(const NanoOrder *order) override
    {
        // 首次 OnReady 前会回放历史委托，只处理本次试单。
        if (done || orderRef_ == 0 || order->SessionID != sessionId_ || order->OrderRef != orderRef_)
            return;

        const char status = order->OrderStatus;
        std::printf("委托状态=%c 已成=%d 已撤=%d ErrorID=%d\n",
                    status, order->TradeVolume, order->CancelVolume, order->ErrorID);
        if (status == HS_OS_Canceled || status == HS_OS_CanceledWithPartsTraded ||
            status == HS_OS_Traded || status == HS_OS_Abandoned)
        {
            done = true;
        }
        else if (!cancelSent_ && (status == HS_OS_Reported || status == HS_OS_PartsTraded))
        {
            NanoCancelOrder cancel{};
            cancel.SessionID = sessionId_;
            cancel.OrderRef = orderRef_;
            int ret = api_->CancelOrder(&cancel);
            cancelSent_ = ret == 0;
            if (ret != 0)
                std::printf("撤单发送失败 ErrorID=%d，请核对委托\n", ret);
        }
    }

    void OnRspFailedSubmitOrder(const NanoOrderError *error) override
    {
        if (orderRef_ > 0 && error->SessionID == sessionId_ && error->OrderRef == orderRef_)
        {
            std::printf("柜台拒单 ErrorID=%d\n", error->ErrorID);
            done = true;
        }
    }

    void OnRspFailedCancelOrder(const NanoCancelOrderError *error) override
    {
        if (orderRef_ > 0 && error->SessionID == sessionId_ && error->OrderRef == orderRef_)
            std::printf("撤单失败 ErrorID=%d，请核对委托\n", error->ErrorID);
    }

    void OnEvent(int) override
    {
        std::printf("交易中断，结束试单，请核对未确认委托\n");
        done = true;
    }

    std::atomic<bool> done{false};

private:
    HSNanoApi *api_;
    const char *instrumentId_;
    int sessionId_{0};
    NanoRef orderRef_{0};
    bool cancelSent_{false};
};

int main(int argc, char *argv[])
{
    if (argc < 8)
    {
        std::printf("请通过 ./run.sh 02 运行本课程。\n");
        return 1;
    }

    NanoLogin login{};
    std::strncpy(login.AccountID, argv[2], sizeof(login.AccountID) - 1);
    std::strncpy(login.Password, argv[3], sizeof(login.Password) - 1);
    login.BindSessionID = std::atoi(argv[4]);
    std::strncpy(login.AppID, argv[5], sizeof(login.AppID) - 1);
    std::strncpy(login.AuthCode, argv[6], sizeof(login.AuthCode) - 1);

    HSNanoApi *api = NewNanoApi(argv[1]);
    if (!api)
        return 1;
    OrderSpi spi(api, argv[7]);
    int ret = api->Start(&spi, &login);
    if (ret != 0)
    {
        std::printf("Start ErrorID=%d\n", ret);
        ReleaseNanoApi(api);
        return 1;
    }

    for (int i = 0; i < 150 && !spi.done; ++i)
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
    if (!spi.done)
        std::printf("等待终态超时，请核对委托，退出不会自动撤单\n");

    api->Stop();
    ReleaseNanoApi(api);
    return 0;
}
