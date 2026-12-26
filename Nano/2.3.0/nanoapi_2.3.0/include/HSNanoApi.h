#ifndef HS_NANO_API_H
#define HS_NANO_API_H
#define NANO_API_EXPORT __attribute__((visibility("default")))

#include "HSNanoError.h"
#include "HSNanoStruct.h"

class HSNanoSpi
{
public:
    virtual ~HSNanoSpi() = default;

    // 首启静态数据就绪通知（仅触发一次）；可读合约、席位、日初持仓、交易日和会话号，此时禁止报撤单与动态查询
    virtual void OnInitReady() {}

    // 通知交易已就绪，可以开始或恢复交易
    virtual void OnReady() {}

    // 通知异常事件；收到通知表示交易已中断
    virtual void OnEvent(int eventType) {}

    // 通知原报单状态变化和交易所报单废单
    virtual void OnRtnOrder(const NanoOrder *order) {}

    // 通知成交
    virtual void OnRtnTrade(const NanoTrade *trade) {}

    // 通知柜台报单失败
    virtual void OnRspFailedSubmitOrder(const NanoOrderError *error) {}

    // 通知柜台撤单失败
    virtual void OnRspFailedCancelOrder(const NanoCancelOrderError *error) {}

    // 通知交易所状态变化
    virtual void OnRtnExchangeStatus(const NanoExchangeStatus *exchangeStatus) {}
};

class HSNanoApi
{
public:
    // 启动 API。spi 和 login 不能为空；成功返回 0，失败返回错误码
    virtual int Start(HSNanoSpi *spi, const NanoLogin *login) = 0;

    // 停止 API。成功返回 0，失败返回错误码
    virtual int Stop() = 0;

    // 提交报单。submit 和 instrumentInfo 不能为空；返回 0 仅表示请求已发送
    virtual int SubmitOrder(const NanoSubmitOrder *submit,
                            const NanoInstrumentInfo *instrumentInfo) = 0;

    // 提交撤单。cancel 不能为空；返回 0 仅表示请求已发送
    virtual int CancelOrder(const NanoCancelOrder *cancel) = 0;

    // 获取当前会话下一个可用报单引用；返回 0 表示获取失败
    virtual NanoRef GetNextOrderRef() = 0;

    // 获取当前交易日（YYYYMMDD）；自 OnInitReady 起可读，未就绪或已停机返回 0
    virtual int GetTradingDay() = 0;

    // 获取柜台分配的交易会话号；自 OnInitReady 起可读，未就绪或已停机返回 0
    virtual int GetSessionID() = 0;

    // 在串行 OnReady 回调中按值复制裸协议连接信息；未就绪或无权限时返回空信息
    virtual const NanoRawProtocolInfo& GetRawProtocolInfo() = 0;

    // 按合约代码获取静态信息；未找到或未就绪时返回 nullptr
    virtual const NanoInstrumentInfo* GetInstrumentInfoByID(const char *instrumentID) = 0;

    // 获取全部合约静态信息；通过 ResultSet::ErrorID() 判断结果
    virtual ResultSet<NanoInstrumentInfo>* GetInstrumentInfo() = 0;

    // 获取全部席位信息；通过 ResultSet::ErrorID() 判断结果
    virtual ResultSet<NanoSeatInfo>* GetSeatInfo() = 0;

    // 获取日初静态持仓（仅含 YdPositionVolume > 0，API 托管快照，Release() 无副作用）
    // 通过 ResultSet::ErrorID() 判断结果；就绪无昨仓返回 ErrorID()==0 && Count()==0
    virtual ResultSet<NanoPrePosition>* GetPrePosition() = 0;

    // 四个同步查询只允许在 Ready 状态的非回调线程调用。
    // 查询资金；通过 ResultSet::ErrorID() 判断结果
    virtual ResultSet<NanoFund>* QryFund() = 0;

    // 查询持仓；positionFilter 为 nullptr 时查询全部
    virtual ResultSet<NanoPosition>* QryPosition(const NanoQryPosition *positionFilter) = 0;

    // 查询委托；orderFilter 为 nullptr 时查询全部
    virtual ResultSet<NanoOrder>* QryOrder(const NanoQryOrder *orderFilter) = 0;

    // 查询成交；tradeFilter 为 nullptr 时查询全部
    virtual ResultSet<NanoTrade>* QryTrade(const NanoQryTrade *tradeFilter) = 0;
};

extern "C"
{
    // 获取 API 版本号
    NANO_API_EXPORT const char *GetNanoApiVersion();

    // 创建 API；configFileName 为 nullptr 时使用默认配置，失败返回 nullptr
    NANO_API_EXPORT HSNanoApi *NewNanoApi(const char *configFileName = nullptr);

    // 销毁 API；传入 nullptr 返回 0，禁止在 SPI 回调线程调用
    // 返回 ERROR_STOP_IN_CALLBACK 时对象未销毁（须保留指针并在非回调线程重释），其余返回值对象均已销毁
    NANO_API_EXPORT int ReleaseNanoApi(HSNanoApi *api);
}
#endif
