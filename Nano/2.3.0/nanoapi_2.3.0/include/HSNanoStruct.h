#ifndef HS_NANO_STRUCT_H
#define HS_NANO_STRUCT_H
#include "HSNanoDataType.h"

#pragma pack(push, 8)

// 登录参数
struct NanoLogin
{
    NanoAccountID AccountID;
    NanoPassword Password;
    int BindSessionID;
    NanoAppID AppID;
    NanoAuthCode AuthCode;
};

// 裸协议连接信息
struct NanoRawProtocolInfo
{
    NanoAddress IP; // 裸协议连接IP
    int Port; // 裸协议连接端口
    unsigned long long TradeToken; // 交易令牌
};

// 交易所状态信息
struct NanoExchangeStatus
{
    int ExchangeID; // 交易所代码
    char ExchangeStatus; // 交易所状态
    char TradingFlag; // 申报标志
};

// 报单请求
struct NanoSubmitOrder
{
    int Direction; // 买卖方向
    int OffsetFlag; // 开平标志
    double OrderPrice; // 报单价格
    int OrderVolume; // 报单数量
    int OrderCommand; // 报单指令
    NanoRef OrderRef; // 报单引用；1..0x1FFFFF，当前会话内唯一
    int SeatIndex; // 席位索引
};

// 撤单请求
struct NanoCancelOrder
{
    int SessionID; // 会话号
    NanoRef OrderRef; // 报单引用
    int ExchangeID; // 交易所代码
    NanoOrderSysID OrderSysID; // 主场单号，0 表示未提供
    int SeatIndex; // 席位索引
};

// 报单信息
struct NanoOrder
{
    NanoAccountID AccountID; // 账号
    NanoOrderSysID OrderSysID; // 主场单号，0 表示无可用单号
    int SessionID; // 会话号
    NanoRef OrderRef; // 报单引用
    int ExchangeID; // 交易所代码
    NanoInstrumentID InstrumentID; // 合约代码
    int Direction; // 买卖方向
    int OffsetFlag; // 开平标志
    char HedgeType; // 投机/套保/套利类型
    double OrderPrice; // 报单价格
    int OrderVolume; // 报单数量
    char OrderStatus; // 报单状态
    int TradeVolume; // 成交数量
    int CancelVolume; // 撤单数量
    double TradePrice; // 成交价格
    int InsertDate; // 报单日期
    int InsertTime; // 报单时间
    int ReportTime; // 申报时间
    int OrderCommand; // 报单指令
    NanoExchangeAccountID ExchangeAccountID; // 交易编码
    int SeatIndex; // 席位索引
    int ErrorID; // 错误号；0 表示本次主推无错误，非 0 按错误码表查询
};

// 成交信息
struct NanoTrade
{
    NanoAccountID AccountID; // 账号
    NanoTradeID TradeID; // 成交编号，0 表示无可用编号
    NanoOrderSysID OrderSysID; // 主场单号，0 表示无可用单号
    int SessionID; // 会话号
    NanoRef OrderRef; // 报单引用
    int ExchangeID; // 交易所代码
    NanoInstrumentID InstrumentID; // 合约代码
    int Direction; // 买卖方向
    int OffsetFlag; // 开平标志
    char HedgeType; // 投机/套保/套利类型
    int TradeVolume; // 成交数量
    double TradePrice; // 成交价格
    int TradeTime; // 成交时间
    NanoCombPositionID CombPositionID; // 组合持仓编号
    double TradeCommission; // 成交手续费
};

// 资金信息
struct NanoFund
{
    NanoAccountID AccountID; // 账号
    double YdBalance; // 上日余额
    double YdPositionMargin; // 上日持仓保证金
    double YdFundEquity; // 上日资金权益
    double FundEquity; // 资金权益
    double OptionsMarketValue; // 期权市值
    double Equity; // 总权益
    double AvailableBalance; // 可用资金
    double WithdrawBalance; // 可取资金
    double Margin; // 保证金
    double FrozenMargin; // 冻结保证金
    double ExerciseFrozenMargin; // 行权冻结保证金
    double RiskDegree; // 风险度
    double Premium; // 权利金
    double FrozenPremium; // 冻结权利金
    double Commission; // 手续费
    double FrozenCommission; // 冻结手续费
    double CloseProfit; // 平仓盈亏
    double PositionProfit; // 持仓盈亏
    double CloseProfitByDate; // 平仓盯市盈亏
    double PositionProfitByDate; // 持仓盯市盈亏
    double Deposit; // 转入金额
    double Withdraw; // 转出金额
    double RealRiskDegree; // 实时风险度
};

// 持仓查询条件
struct NanoQryPosition
{
    int ExchangeID; // 交易所代码
    NanoInstrumentID InstrumentID; // 合约代码
};

// 委托查询条件
struct NanoQryOrder
{
    int ExchangeID; // 交易所代码
    NanoInstrumentID InstrumentID; // 合约代码
    NanoOrderSysID OrderSysID; // 主场单号，0 表示不按主场单号过滤
};

// 成交查询条件
struct NanoQryTrade
{
    int ExchangeID; // 交易所代码
    NanoInstrumentID InstrumentID; // 合约代码
};

// 日初静态持仓信息（上日结转，盘中不变）
struct NanoPrePosition
{
    NanoAccountID AccountID; // 账号
    int ExchangeID; // 交易所代码
    NanoInstrumentID InstrumentID; // 合约代码
    int Direction; // 买卖方向
    char HedgeType; // 投机/套保/套利类型
    int YdPositionVolume; // 上日持仓数量
};

// 持仓信息
struct NanoPosition
{
    NanoAccountID AccountID; // 账号
    int ExchangeID; // 交易所代码
    NanoInstrumentID InstrumentID; // 合约代码
    int Direction; // 买卖方向
    char HedgeType; // 投机/套保/套利类型
    int YdPositionVolume; // 上日持仓数量
    int PositionVolume; // 持仓数量
    int TodayPositionVolume; // 今日持仓数量
    int AvailablePositionVolume; // 可用持仓数量
    int TodayAvailablePositionVolume; // 今日可用持仓数量
    double PositionMargin; // 持仓保证金
    double Premium; // 权利金
    double Commission; // 手续费
    int OpenFrozenVolume; // 开仓冻结数量
    int CloseFrozenVolume; // 平仓冻结数量
    int CombVolume; // 组合数量
    int ExerciseFrozenVolume; // 行权冻结数量
    double FrozenMargin; // 冻结保证金
    double ExerciseFrozenMargin; // 行权冻结保证金
    double FrozenPremium; // 冻结权利金
    double FrozenCommission; // 冻结手续费
    int OpenVolume; // 开仓量
    int CloseVolume; // 平仓量
    double OpenBalance; // 开仓金额
    double CloseBalance; // 平仓金额
    double OpenCost; // 开仓成本
    double PositionCost; // 持仓成本
    double PositionProfit; // 持仓盈亏
    double CloseProfit; // 平仓盈亏
    double OptionsMarketValue; // 期权市值
    NanoInstrumentID UnderlyingInstrID; // 期权对应的标的合约代码
    int TASPositionVolume; // TAS持仓数量
};

// 保证金信息
struct NanoMargin
{
    NanoAccountID AccountID; // 账号
    int ExchangeID; // 交易所代码
    NanoInstrumentID InstrumentID; // 合约代码
    NanoInstrumentID UnderlyingInstrID; // 期权对应的标的合约代码
    char HedgeType; // 投机/套保/套利类型
    double LongMarginRatio; // 多头保证金率
    double LongMargin; // 多头保证金
    double ShortMarginRatio; // 空头保证金率
    double ShortMargin; // 空头保证金
};

// 手续费信息
struct NanoCommission
{
    NanoAccountID AccountID; // 账号
    int ExchangeID; // 交易所代码
    char ProductType; // 产品类型
    NanoInstrumentID InstrumentID; // 合约代码
    NanoInstrumentID UnderlyingInstrID; // 期权对应的标的合约代码
    double LongOpenCommissionRatio; // 多头开仓手续费率
    double LongOpenCommission; // 多头开仓手续费
    double LongCloseCommissionRatio; // 多头平仓手续费率
    double LongCloseCommission; // 多头平仓手续费
    double LongCloseTodayCommissionRatio; // 多头平今手续费率
    double LongCloseTodayCommission; // 多头平今手续费
    double ShortOpenCommissionRatio; // 空头开仓手续费率
    double ShortOpenCommission; // 空头开仓手续费
    double ShortCloseCommissionRatio; // 空头平仓手续费率
    double ShortCloseCommission; // 空头平仓手续费
    double ShortCloseTodayCommissionRatio; // 空头平今手续费率
    double ShortCloseTodayCommission; // 空头平今手续费
    double ExerciseCommissionRatio; // 行权手续费率
    double ExerciseCommission; // 行权手续费
};

// 合约信息
struct NanoInstrument
{
    int ExchangeID; // 交易所代码
    NanoInstrumentID InstrumentID; // 合约代码
    NanoProductID ProductID; // 合约品种编码
    char ProductType; // 产品类型
    int MaxMarketOrderVolume; // 市价单最大报单量
    int MinMarketOrderVolume; // 市价单最小报单量
    int MaxLimitOrderVolume; // 限价单最大报单量
    int MinLimitOrderVolume; // 限价单最小报单量
    int VolumeMultiple; // 合约数量乘数
    double PriceTick; // 最小变动价位
    NanoInstrumentID UnderlyingInstrID; // 期权对应的标的合约代码
    double ExercisePrice; // 行权价
    char OptionsType; // 期权类型
    char TradingFlag; // 交易标志
    int MarketDate; // 上市日
    int ExpireDate; // 到期日
    int BeginExerciseDate; // 行权开始日期
    int EndExerciseDate; // 行权截至日期
    int BeginDeliveryDate; // 开始交割日
    int EndDeliveryDate; // 结束交割日
    char CombType; // 组合类型
    double UpperLimitPrice; // 涨停板价
    double LowerLimitPrice; // 跌停板价
};

constexpr int MAX_HEDGE_TYPE = 3;

// 合约交易信息
struct NanoInstrumentInfo
{
    const NanoInstrument* Instrument;
    const NanoMargin* Margin[MAX_HEDGE_TYPE];
    const NanoCommission* Commission;
};

// 席位信息
struct NanoSeatInfo
{
    int ExchangeID; // 交易所代码
    int SeatIndex; // 席位索引
    NanoSeatID SeatID; // 席位号
    NanoAddress FrontAddress; // 交易所前置地址
};

// 报撤单错误信息
struct NanoOrderError
{
    int SessionID; // 会话号
    NanoRef OrderRef; // 报单引用
    int ErrorID; // 错误号；0 表示正确应答
};

// 撤单失败信息，按请求中的两种定位方式关联。
struct NanoCancelOrderError
{
    int SessionID;
    NanoRef OrderRef;
    int ExchangeID;
    NanoOrderSysID OrderSysID; // 主场单号，0 表示无可用单号
    int ErrorID;
};

// 动态查询（Qry*）结果归调用方所有，使用后必须调用 Release()。
// 静态查询（GetInstrumentInfo/GetSeatInfo/GetPrePosition）结果由 API 内部快照管理，调用 Release() 无副作用。
template <class T>
class ResultSet
{
protected:
    virtual ~ResultSet() {}
public:
    // 错误号，0表示成功；非0时调用方按错误码表查询原因
    virtual int ErrorID() const = 0;
    // 结果条数；ErrorID() == 0 && Count() == 0 表示查询成功但无数据
    virtual int Count() const = 0;
    // 获取指定位置结果，越界返回 nullptr；元素指针随所属结果集有效
    virtual const T* Get(int index) const = 0;
    virtual void Release() = 0;
};

#pragma pack(pop)

#endif
