// 第 1 课：登录后在主线程查询静态快照和动态数据。
#include "HSNanoApi.h"

#include <cstdio>
#include <cstdlib>
#include <cstring>

int main(int argc, char *argv[])
{
    if (argc < 8)
    {
        std::printf("请通过 ./run.sh 01 运行本课程。\n");
        return 1;
    }

    const char *configPath   = argv[1];
    const char *accountId    = argv[2];
    const char *password     = argv[3];
    const int bindSessionId  = std::atoi(argv[4]);
    const char *appId        = argv[5];
    const char *authCode     = argv[6];
    const char *instrumentId = argv[7];

    std::printf("SDK 版本: %s\n", GetNanoApiVersion());

    // 1. 创建 API（加载公共配置 HSNanoConfig.ini）
    HSNanoApi *api = NewNanoApi(configPath);
    if (api == nullptr)
    {
        std::printf("[失败] NewNanoApi 返回 nullptr\n");
        return 1;
    }

    // 2. 填写登录参数并同步启动（Start 返回 0 前已完成首次 OnReady）
    NanoLogin login{};
    std::strncpy(login.AccountID, accountId, sizeof(login.AccountID) - 1);
    std::strncpy(login.Password, password, sizeof(login.Password) - 1);
    login.BindSessionID = bindSessionId; // 1~12 当前会话私有流，13~24 账户全量流
    std::strncpy(login.AppID, appId, sizeof(login.AppID) - 1);
    std::strncpy(login.AuthCode, authCode, sizeof(login.AuthCode) - 1);

    HSNanoSpi spi;
    int ret = api->Start(&spi, &login);
    if (ret != 0)
    {
        std::printf("[失败] Start ErrorID=%d（请对照 README.md 报错速查表）\n", ret);
        ReleaseNanoApi(api);
        return 1;
    }

    std::printf("TradingDay=%d SessionID=%d\n", api->GetTradingDay(), api->GetSessionID());

    // 3. 查看合约静态快照（内存只读，无需释放；后续报单必须传入该指针）
    const NanoInstrumentInfo *info = api->GetInstrumentInfoByID(instrumentId);
    if (info == nullptr || info->Instrument == nullptr)
    {
        std::printf("[提示] 未找到合约 [%s]，请检查 account.env 中的 INSTRUMENT_ID\n", instrumentId);
    }
    else
    {
        const NanoInstrument &ins = *info->Instrument;
        std::printf("[合约] InstrumentID=%s ExchangeID=%d LowerLimit=%.4f UpperLimit=%.4f PriceTick=%.4f Multiple=%d\n",
                    ins.InstrumentID, ins.ExchangeID, ins.LowerLimitPrice, ins.UpperLimitPrice,
                    ins.PriceTick, ins.VolumeMultiple);
        if (info->Margin[0] != nullptr)
            std::printf("[保证金] LongRatio=%.4f ShortRatio=%.4f\n",
                        info->Margin[0]->LongMarginRatio, info->Margin[0]->ShortMarginRatio);
        if (info->Commission != nullptr)
            std::printf("[手续费] LongOpenRatio=%.6f LongCloseTodayRatio=%.6f\n",
                        info->Commission->LongOpenCommissionRatio,
                        info->Commission->LongCloseTodayCommissionRatio);
    }

    if (ResultSet<NanoSeatInfo> *seats = api->GetSeatInfo())
    {
        if (seats->ErrorID() == 0)
            std::printf("[席位] 可用席位数=%d\n", seats->Count());
        else
            std::printf("[席位] GetSeatInfo ErrorID=%d\n", seats->ErrorID());
    }

    // 4. 动态查询资金、持仓、委托、成交（所有 Qry* 返回的非空 ResultSet 必须调用 Release()）
    if (ResultSet<NanoFund> *fundRes = api->QryFund())
    {
        if (fundRes->ErrorID() == 0 && fundRes->Count() > 0)
        {
            const NanoFund *f = fundRes->Get(0);
            std::printf("[资金] AccountID=%s Equity=%.2f Available=%.2f Margin=%.2f\n",
                        f->AccountID, f->Equity, f->AvailableBalance, f->Margin);
        }
        else
        {
            std::printf("[资金] QryFund ErrorID=%d\n", fundRes->ErrorID());
        }
        fundRes->Release();
    }

    if (ResultSet<NanoPosition> *posRes = api->QryPosition(nullptr)) // nullptr 查询全部持仓
    {
        if (posRes->ErrorID() == 0)
        {
            std::printf("[持仓] 共 %d 条\n", posRes->Count());
            for (int i = 0; i < posRes->Count(); ++i)
            {
                const NanoPosition *p = posRes->Get(i);
                std::printf("  [%d] InstrumentID=%s Direction=%d Volume=%d(Today=%d, Yd=%d, Avail=%d)\n",
                            i + 1, p->InstrumentID, p->Direction,
                            p->PositionVolume, p->TodayPositionVolume,
                            p->YdPositionVolume, p->AvailablePositionVolume);
            }
        }
        else
        {
            std::printf("[持仓] QryPosition ErrorID=%d\n", posRes->ErrorID());
        }
        posRes->Release();
    }

    if (ResultSet<NanoOrder> *orderRes = api->QryOrder(nullptr)) // nullptr 查询全部委托
    {
        if (orderRes->ErrorID() == 0)
        {
            std::printf("[委托] 共 %d 条\n", orderRes->Count());
        }
        else
        {
            std::printf("[委托] QryOrder ErrorID=%d\n", orderRes->ErrorID());
        }
        orderRes->Release();
    }

    if (ResultSet<NanoTrade> *tradeRes = api->QryTrade(nullptr)) // nullptr 查询全部成交
    {
        if (tradeRes->ErrorID() == 0)
        {
            std::printf("[成交] 共 %d 条\n", tradeRes->Count());
        }
        else
        {
            std::printf("[成交] QryTrade ErrorID=%d\n", tradeRes->ErrorID());
        }
        tradeRes->Release();
    }

    // 5. 停止并释放
    api->Stop();
    ReleaseNanoApi(api);
    std::printf("第 1 课完成。\n");
    return 0;
}
