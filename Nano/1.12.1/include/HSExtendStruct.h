#pragma once
#include "HSStruct.h"

#pragma pack(push,8)

struct CHSConnectInfo
{
    /// 连接Token
    uint64          Token;
    /// 连接IP
    HSIPAddress     IPAddress;
    /// 连接端口
    int32           Port;
    /// 连接标识
    uint16          Identifier;
};

namespace FUTU_EFVI_REQUET
{
    enum class EnumOffsetFlag : uint8_t
    {
        OF_Open = 0,                    //开仓
        OF_Close = 1,                   //平仓
        OF_CloseToday = 2,              //平今仓
    };

    enum class EnumFuncType : uint8_t
    {
        FT_Order = 1,                   //期货委托下单
        FT_CancelOrder = 2,             //委托撤单
        FT_CancelOrderEx = 3,           //回报加速撤单
        FT_PreHeatOrder = 4,            //期货委托下单预热
        FT_OptOrder = 5,                //期权委托下单
        FT_OptPreHeatOrder = 6,         //期权委托下单预热
    };

    enum class EnumExchType : uint8_t
    {
        ET_Czce = 1,                    //郑商所
        ET_Dce = 2,                     //大商所
        ET_Shfe = 3,                    //上期所
        ET_Cffex = 4,                   //中金所
        ET_Ine = 5,                     //上期能源
        ET_Gfe = 6,                     //广期所
    };

    constexpr uint8_t PACK_VER = 1;     //版本
    constexpr uint8_t PACK_VER_V2 = 2;  //V2版本：裸协议撤单接口和回报加速撤单接口新增支持指定席位撤单
}

///裸协议报单录入请求
struct CNakedProtocolReqOrderInsertField
{
    uint8_t             Ver;                            //版本
    FUTU_EFVI_REQUET::EnumFuncType        FuncType;     //订单类型
    union
    {
        uint8_t         OrderFlag;
        struct
        {
            bool                IsFak : 1;              //FAK订单
            bool                IsFok : 1;              //FOK订单
            bool                IsMarket : 1;           // 0 - Limited, 1 -- marketed
            bool                IsSell : 1;             // 0 - Buy, 1 - Sell
            FUTU_EFVI_REQUET::EnumOffsetFlag      OffsetFlag : 2;  // 0 - Open, 1 - Close, 2 - CloseToday;
            bool				IsGIS : 1;              //大连GIS订单, 0 - Not GIS, 1 - GIS
            bool                SeatMode : 1;           //指定席位报单遭遇席位申报失败时，0 - 默认模式，返回报错；1 - 兼容模式，切换席位继续报单        
        };
    };
    uint8_t             SeatIndex;                      //席位索引
    int32_t             OrderVolume;                    //报单数量
    int64_t             OrderRef;                       //报单引用
    char                InstrumentID[7];                //合约代码
    FUTU_EFVI_REQUET::EnumExchType        ExchangeID;   //交易所代码
    double              OrderPrice;                     //报单价格
    uint64_t            Token;                          //报单token
};

///裸协议撤单录入结构体
struct CNakedProtocolReqOrderActionField
{
    uint8_t                             Ver;            //版本
    FUTU_EFVI_REQUET::EnumFuncType      FuncType;       //订单类型
    char                                OrderSysID[32]; //报单编码
    FUTU_EFVI_REQUET::EnumExchType      ExchangeID;     //交易所代码
    uint8_t                             SeatIndex;      //席位索引
    union 
    {
        uint8_t     ActionFlag;
        struct 
        {
            uint8_t     ActionMode : 2; //0 - 自适应指定席位撤单, 1 - 强制按指定席位撤单
        };
    };
    char                                Reserve[3];
    uint64_t                            Token;          //报单token
};

///回报加速撤单录入结构体
struct CNakedProtocolReqOrderActionFieldEx
{
    uint8_t                             Ver;                //版本
    FUTU_EFVI_REQUET::EnumFuncType      FuncType;           //订单类型
    char                                OrderSysID[32];     //报单编码
    FUTU_EFVI_REQUET::EnumExchType      ExchangeID;         //交易所代码
    uint8_t                             SessionID;          //会话号
    uint8_t                             SeatIndex;          //席位索引
    union 
    {
        uint8_t     ActionFlag;
        struct 
        {
            uint8_t     ActionMode : 2; //0 - 自适应指定席位撤单, 1 - 强制按指定席位撤单
        };
    };
    char                                Reserve[2];         
    int64_t                             OrderRef;           //委托引用 
    uint64_t                            Token;              //报单token
};

///合约报单数量查询
struct CHSReqQryOrderVolumeField
{
    /// 交易所代码
    HSExchangeID                  ExchangeID;
    /// 合约代码
    HSInstrumentID                InstrumentID;
};

///合约报单数量查询应答
struct CHSRspQryOrderVolumeField
{
    /// 账号
    HSAccountID                   AccountID;
    /// 交易所代码
    HSExchangeID                  ExchangeID;
    /// 合约代码
    HSInstrumentID                InstrumentID;
    /// 信息量
    HSVolume                      OrderVolume;
    /// 合约限制报单数
    HSVolume                      LimitedOrderVolume;
    /// 报单次数
    HSVolume                      InsertVolume;
    /// GFD撤单次数
    HSVolume                      GFDCancelVolume;
    /// IOC撤单次数
    HSVolume                      IOCCancelVolume;
    /// 有成交的订单数量
    HSVolume                      TradeVolume;
};

///主推席位选优信息
struct CHSOptimalSeatsField
{
    /// 交易所代码
    HSExchangeID                  ExchangeID;
    /// 席位索引
    HSSeatIndex                   SeatIndex;
};

///回报来源通知
struct CHSNotifyReturnSource
{
    /// 大连回报来源
    uint8_t                       DceReturnSource; // 0 - nano柜台, 1 - 大连回报加速服务
};

///裸协议期权报单录入请求
struct CNakedProtocolReqOptionOrderField
{
    uint8_t             Ver;                            //版本
    FUTU_EFVI_REQUET::EnumFuncType        FuncType;     //订单类型
    union
    {
        uint8_t         OrderFlag;
        struct
        {
            bool                IsFak : 1;              //FAK订单
            bool                IsFok : 1;              //FOK订单
            bool                IsMarket : 1;           // 0 - Limited, 1 -- marketed
            bool                IsSell : 1;             // 0 - Buy, 1 - Sell
            FUTU_EFVI_REQUET::EnumOffsetFlag      OffsetFlag : 2;  // 0 - Open, 1 - Close, 2 - CloseToday;
            bool				IsGIS : 1;              //大连GIS订单, 0 - Not GIS, 1 - GIS
            bool                SeatMode : 1;           //指定席位报单遭遇席位申报失败时，0 - 默认模式，返回报错；1 - 兼容模式，切换席位继续报单                
        };
    };
    uint8_t             SeatIndex;                      //席位索引
    int32_t             OrderVolume;                    //报单数量
    int64_t             OrderRef;                       //报单引用
    char                InstrumentID[23];               //合约代码
    FUTU_EFVI_REQUET::EnumExchType        ExchangeID;   //交易所代码
    double              OrderPrice;                     //报单价格
    uint64_t            Token;                          //报单token
};
#pragma pack(pop)