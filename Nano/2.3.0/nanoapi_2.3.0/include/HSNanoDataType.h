#ifndef HS_NANO_DATATYPE_H
#define HS_NANO_DATATYPE_H

using NanoProductID = char[5];
using NanoSeatID = char[17];
using NanoPassword = char[16];
using NanoAccountID = char[19];
using NanoInstrumentID = char[23];
using NanoOrderSysID = long long;
using NanoTradeID = long long;
using NanoExchangeAccountID = char[32];
using NanoAppID = char[32];
using NanoCombPositionID = char[33];
using NanoAddress = char[64];
using NanoAuthCode = char[128];
using NanoRef = long long;

// 交易所代码
const int HS_EI_CZCE = 1;  // 郑州商品交易所
const int HS_EI_DCE = 2;   // 大连商品交易所
const int HS_EI_SHFE = 3;  // 上海期货交易所
const int HS_EI_CFFEX = 4; // 中国金融期货交易所
const int HS_EI_INE = 5;   // 上海国际能源交易中心股份有限公司
const int HS_EI_GFEX = 6;  // 广州期货交易所

// 买卖方向
const int HS_DC_Buy = 0;  // 买
const int HS_DC_Sell = 1; // 卖

// 开平标志：单腿
const int HS_OF_Open = 0;        // 开仓
const int HS_OF_Close = 1;       // 平仓
const int HS_OF_CloseToday = 2;  // 平今仓

// 开平标志：套利双腿（0–2 复用上方单腿常量）
// const int HS_OF_Open = 0;             // 第一腿开仓、第二腿开仓
// const int HS_OF_Close = 1;            // 第一腿平仓、第二腿平仓
// const int HS_OF_CloseToday = 2;       // 第一腿平今、第二腿平今
const int HS_OF_ArbiCloseCloseToday = 3; // 第一腿平仓、第二腿平今
const int HS_OF_ArbiCloseTodayClose = 4; // 第一腿平今、第二腿平仓
const int HS_OF_ArbiOpenCloseToday = 5;  // 第一腿开仓、第二腿平今
const int HS_OF_ArbiOpenClose = 6;       // 第一腿开仓、第二腿平仓
const int HS_OF_ArbiCloseOpen = 7;       // 第一腿平仓、第二腿开仓
const int HS_OF_ArbiCloseTodayOpen = 8;  // 第一腿平今、第二腿开仓

// 报单指令
const int HS_CT_Limit = 1;     // 限价
const int HS_CT_LimitFOK = 2;  // 限价即时全部成交否则撤销
const int HS_CT_LimitFAK = 3;  // 限价任意数量即时成交剩余撤销
const int HS_CT_Market = 6;    // 市价
const int HS_CT_MarketFOK = 7; // 市价即时全部成交否则撤销
const int HS_CT_MarketFAK = 8; // 市价任意数量即时成交剩余撤销

// 报单状态
const char HS_OS_Accepted = '1';                 // 待报，柜台接受
const char HS_OS_Reported = '2';                 // 已报
const char HS_OS_ToBeCanceled = '3';             // 已报待撤，柜台接受
const char HS_OS_PartsTradedToBeCancel = '4';    // 部成待撤，柜台接受
const char HS_OS_CanceledWithPartsTraded = '5';  // 部撤
const char HS_OS_Canceled = '6';                 // 已撤
const char HS_OS_PartsTraded = '7';              // 部成
const char HS_OS_Traded = '8';                   // 已成
const char HS_OS_Abandoned = '9';                // 废单

// 投机、套保、套利类型
const char HS_HT_Speculation = '0'; // 投机(交易)
const char HS_HT_Hedge = '1';       // 套保
const char HS_HT_Arbitrage = '2';   // 套利

// 申报标志
const char HS_TF_No = '0';  // 禁止申报
const char HS_TF_Yes = '1'; // 可以申报

// 产品类型
const char HS_PTYPE_Futures = '1';     // 期货
const char HS_PTYPE_OptFutu = '2';     // 期货期权
const char HS_PTYPE_Combination = '3'; // 组合
const char HS_PTYPE_TAS = '8';         // TAS合约

// 组合类型
const char HS_COMBT_PT = '0';  // 普通
const char HS_COMBT_KQ = '1';  // 跨期
const char HS_COMBT_KPZ = '2'; // 跨品种

// 交易所状态
const char HS_EXS_DisConnect = '0';      // 连接断开
const char HS_EXS_BeforeOpening = '1';   // 开盘前
const char HS_EXS_AuctionOrder = '2';    // 集合竞价申报
const char HS_EXS_AuctionBalance = '3';  // 集合竞价平衡
const char HS_EXS_AuctionMatch = '4';    // 集合竞价撮合
const char HS_EXS_Trade = '5';           // 连续交易
const char HS_EXS_TradePause = '6';      // 暂停交易
const char HS_EXS_TradeClose = '7';      // 交易闭市
const char HS_EXS_Unknown = 'X';         // 未知状态

// 期权类型
const char HS_OT_CallOptions = 'C'; // 看涨（认购）
const char HS_OT_PutOptions = 'P'; // 看跌（认沽）

// 运行期事件
const int HS_ET_TradeDisConnect = 1; // 交易连接断开
const int HS_ET_NeedRestart = 2; // 会话失效（跨日或柜台重启），SDK 停止重连，须重建实例

#endif
