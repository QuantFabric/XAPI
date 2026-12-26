#pragma once
#include "HSExtendStruct.h"
#include "HSTradeApi.h"

class CHSExtendTradeApi : public CHSTradeApi
{
public:
    /// Description:获取EFVI裸协议报单相关数据, 若获取到的Token字段为0表示不支持裸协议接入
    virtual const CHSConnectInfo& GetConnectInfo() = 0;

    /// Description:设置额外参数，在Init接口前调用
    /// bIsBusyMode: tcp连接模式。默认非忙等模式
    /// nCpuID: tcp连接线程绑核编号。默认不指定CPU编号
    virtual void SetParams(bool bIsBusyMode = false, int nCpuID = -1) = 0;

    /// Description:设置全局参数，在Init接口前调用。设置后，对后续的API实例都生效
    /// bSharedThreadsAmongInstances: 多实例API共享tcp连接线程。默认不共享，每个API实例有独立tcp连接线程。共享后多实例API共用同一连接线程
    virtual void SetGlobalParams(bool bSharedThreadsAmongInstances = false) = 0;

    /// Description:设置FPGA参数，在Init接口前调用
    /// bFpgaReturn : FPGA回报加速开关。设置true表示开启FPGA回报加速
    /// nStreamLogCpuID : FPGA流日志开关。默认不开启流日志
    virtual void SetFPGAParams(bool bFpgaReturn, bool bStreamLog = false) = 0;

    /// Description:设置EFVI连接参数用于后续EFVI裸协议报单，在Init接口前调用（后续只使用普通UDP裸协议时无需调用本接口）
    /// pEthName: 网卡名（solafare万兆网卡）
    /// pLocalIp: 本地IP
    /// nLocalport: 本地端口，EFVI的起始端口（多线程裸协议报单时会占用多个端口，客户需保证传入端口没有被占用）
    virtual int SetEFVIParams(const char* pEthName, const char* pLocalIp, uint16_t nLocalport) = 0;

    /// Description:触发一次EFVI发送等待操作
    virtual void EfviPollWait() = 0;

    /// Description:预埋报单录入
    virtual int ReqAdvanceOrderInsert(CHSReqOrderInsertField* pReqOrderInsert, int nRequestID) = 0;

    /// Description:合约报单数量查询
    virtual int ReqQryOrderVolume(CHSReqQryOrderVolumeField *pReqQryOrderVolume, int nRequestID) = 0;

    /// Description:裸协议报单录入
    virtual int ReqNakedProtocolOrderInsert(CNakedProtocolReqOrderInsertField *pReqOrderInsert) = 0;

    /// Description:裸协议撤单
    virtual int ReqNakedProtocolOrderAction(CNakedProtocolReqOrderActionField *pReqOrderAction) = 0;

    /// Description:回报加速撤单
    virtual int ReqFpgaOrderAction(CNakedProtocolReqOrderActionFieldEx *pReqOrderAction) = 0;
	
    /// Description: 报单预热
    virtual int ReqPreHeatOrderInsert(CNakedProtocolReqOrderInsertField* lpNakeProtoReqOrderInsert) = 0;

    /// Description: 期权报单预热
    virtual int ReqPreHeatOptionOrderInsert(CNakedProtocolReqOptionOrderField* lpNakeProtoReqOptionOrderInsert) = 0;

    /// Description: API内部定时预热
    /// ExchangeType: 交易所类型
    /// InstrumentID: 合约
    virtual int SetOrderPreHeat(FUTU_EFVI_REQUET::EnumExchType ExchangeType, char* pInstrumentID) = 0;

    /// Description:裸协议期权报单录入
    virtual int ReqNakedProtocolOptionOrderInsert(CNakedProtocolReqOptionOrderField *pReqOrderInsert) = 0;
};

class CHSExtendTradeSpi : public CHSTradeSpi
{
public:
    /// Description:预埋报单录入
    /// Others     :预埋报单错误此方法被回调，pRspOrderInsert保存了请求时出错的结构体数据。
    virtual void OnRspErrorAdvanceOrderInsert(CHSRspOrderInsertField* pRspOrderInsert, CHSRspInfoField* pRspInfo, int nRequestID, bool bIsLast) {};

    /// Description: 合约报单数量查询
    virtual void OnRspQryOrderVolume(CHSRspQryOrderVolumeField *pRspQryOrderVolume, CHSRspInfoField *pRspInfo, int nRequestID, bool bIsLast){};

    /// Description: 席位选优信息推送
    /// pRtnOptimalSeat: 单个交易所的席位选优信息数组，其中包含 count 条数的席位选优信息
    /// count: 指示 pRtnOptimalSeat 数组中包含的席位选优信息条数
    virtual void OnRtnOptimalSeats(CHSOptimalSeatsField *pRtnOptimalSeat, int count) {};

    /// Description: 回报来源通知，使用大连FPGA回报加速时需要处理此通知。在登录成功后，此通知被回调。
    ///              当大连回报来源是nano柜台时，需使用裸协议撤单ReqNakedProtocolOrderAction接口进行撤单
    ///              当大连回报来源是大连回报加速服务端时，需使用回报加速撤单ReqFpgaOrderAction接口进行撤单
    /// pRtnNotifyReturnSource: 大连回报来源
    virtual void OnNotifyReturnSource(CHSNotifyReturnSource *pRtnNotifyReturnSource) {};
};