#pragma once //防止头文件重复包含定义

#include "HSDataType.h"
#include "HSStruct.h"
#include "HSExtendTradeApi.h"
#include "HSExtendStruct.h"
#include "public.h"
#include "config_file.h"
#include "showheldp.h"
#include <iomanip>
#include <fstream>
#include <string>
#include <iconv.h>


//配置参数，通过文件读取
struct HsDemoConfigParamField
{
public:
	HsDemoConfigParamField()
	{
		memset(this, 0,sizeof(HsDemoConfigParamField));
		CpuID = -1;
	}
	//IP地址
	HSIPAddress					  IPAddress;
	/// 账号
    HSAccountID                   AccountID;
    /// 密码
    HSPassword                    Password;
    /// 客户端id
    HSAppID                       AppID;
    ///认证码
    HSAuthCode                    AuthCode;
	//会话
	uint8_t  				  	  SessionID; 
	///交易所代码
    HSExchangeID                  ExchangeID;
    /// 合约代码
    HSInstrumentID                InstrumentID;
    /// 买卖方向
    HSDirection                   Direction;
    /// 开平标志
    HSOffsetFlag                  OffsetFlag;
    /// 投机/套保/备兑类型
    HSHedgeType                   HedgeType;
    /// 报单价格
    HSPrice                       OrderPrice;
    /// 报单数量
    HSVolume                      OrderVolume;
    /// 报单指令
    HSOrderCommand                OrderCommand;
    /// 席位索引
    HSSeatIndex                   SeatIndex;  
	//是否打开全链路统计
	bool 						  OrderTimeStamp;
	//统计全链路时延的委托状态
	HSOrderStatus				  OrderTimeStampOrderStatus;
	//席位个数
	uint32_t 					  SeatNum;	
	//CPUID，回报线程绑核
	int32_t 					  CpuID;	  

	//EFVI本地IP地址
	HSIPAddress					  EFVILocalIPAddress;
	//EFVI本地端口
	int32_t 					  EFVILocalPort;
	//网卡设备名称
	char                          szDevName[32];
	//API配置文件
	char                          szConfigFile[256];
private:
	HsDemoConfigParamField(const HsDemoConfigParamField&) = delete;      
};

// 自定义类CTradeSpi，通过继承（实现）CHSTradeSpi，来自定义各种事件（包括连接成功、
// 连接断开、发送完成、收到数据等）发生时的回调方法



class CMyNanoTradeSpi final : public CHSExtendTradeSpi
{
public:
	CMyNanoTradeSpi(CHSExtendTradeApi* lpObj)
	{
		m_lpUserApi = lpObj;
	}

	///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
	//连接和登录流程
	//OnFrontConnected--->ReqAuthenticate--->OnRspAuthenticate--->ReqUserLogin---->OnRspUserLogin
	//收到正确的登录应答后，可以进行下单的操作
	/// Description: 当客户端与交易后台开始建立通信连接，连接成功后此方法被回调。
	void OnFrontConnected() override;
	/// Description:当客户端与交易后台通信连接异常时，该方法被调用。
	/// Others     :通过GetApiErrorMsg(nResult)获取详细错误信息。
	void OnFrontDisconnected(int nResult) override;
	/// Description:客户认证
	void OnRspAuthenticate(CHSRspAuthenticateField *pRspAuthenticate, CHSRspInfoField *pRspInfo, int nRequestID, bool bIsLast) override;
	//客户登录
	void OnRspUserLogin(CHSRspUserLoginField *pRspUserLogin, CHSRspInfoField *pRspInfo, int nRequestID, bool bIsLast) override;
	///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////


	///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
	//以下4个回调接口下单过程中必须实现
	//OnRtnOrder：委托回报，撤单回报，废单回报（废单原先请查看ErrorMsg）   
	//OnRtnTrade:成交回报   
	//OnRspErrorOrderInsert:下单柜台的错误的应答
	//OnRspOrderAction：撤单正确和错误应答
	//报单录入
	void OnRspErrorOrderInsert(CHSRspOrderInsertField *pRspOrderInsert, CHSRspInfoField *pRspInfo, int nRequestID, bool bIsLast) override;
	//撤单
	void OnRspOrderAction(CHSRspOrderActionField *pRspOrderAction, CHSRspInfoField *pRspInfo, int nRequestID, bool bIsLast) override;
	/// Description: 主推-成交回报
	void OnRtnTrade(CHSTradeField *pRtnTrade) override;
	/// Description: 主推-报单回报
	void OnRtnOrder(CHSOrderField *pRtnOrder) override;
	/// Description:报价录入
	/// Others     :报价错误此方法被回调，pRspQuoteInsert保存了请求时出错的结构体数据。
	void OnRspErrorQuoteInsert(CHSRspQuoteInsertField *pRspQuoteInsert, CHSRspInfoField *pRspInfo, int nRequestID, bool bIsLast) override;
	/// Description:报价撤单
	void OnRspQuoteAction(CHSRspQuoteActionField *pRspQuoteAction, CHSRspInfoField *pRspInfo, int nRequestID, bool bIsLast) override;
	/// Description: 主推-报价回报
	void OnRtnQuote(CHSQuoteField *pRtnQuote) override;
	/// Description: 主推-询价通知
	void OnRtnForQuote(CHSForQuoteField *pRtnForQuote) override;
	///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

	///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
	//以下1个预埋单调用必须实现
	virtual void OnRspErrorAdvanceOrderInsert(CHSRspOrderInsertField* pRspOrderInsert, CHSRspInfoField* pRspInfo, int nRequestID, bool bIsLast) override;

	///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
	/// Description: 主推-交易所状态
    void OnRtnExchangeStatus(CHSExchangeStatusField *pRtnExchangeStatus) override;

	///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
	//持仓汇总查询
	void OnRspQryPosition(CHSRspQryPositionField *pRspQryPosition, CHSRspInfoField *pRspInfo, int nRequestID, bool bIsLast) override;
	//资金账户查询
	void OnRspQryTradingAccount(CHSRspQryTradingAccountField *pRspQryTradingAccount, CHSRspInfoField *pRspInfo, int nRequestID, bool bIsLast) override;
	//报单查询
	void OnRspQryOrder(CHSOrderField *pRspQryOrder, CHSRspInfoField *pRspInfo, int nRequestID, bool bIsLast) override;
	//成交查询
	void OnRspQryTrade(CHSTradeField *pRspQryTrade, CHSRspInfoField *pRspInfo, int nRequestID, bool bIsLast) override;
	//合约信息查询
	void OnRspQryInstrument(CHSRspQryInstrumentField *pRspQryInstrument, CHSRspInfoField *pRspInfo, int nRequestID, bool bIsLast) override;
    //席位查询
    void OnRspQrySeatID(CHSRspQrySeatIDField *pRspQrySeatID, CHSRspInfoField* pRspInfo, int nRequestID, bool bIsLast) override;	
	//行情查询
	void OnRspQryDepthMarketData(CHSDepthMarketDataField *pRspQryDepthMarketData, CHSRspInfoField *pRspInfo, int nRequestID, bool bIsLast) override;
	//报单数量查询
	void OnRspQryOrderVolume(CHSRspQryOrderVolumeField *pRspQryOrderVolume, CHSRspInfoField *pRspInfo, int nRequestID, bool bIsLast) override;
	///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
	
public:
	//初始化配置参数
	void InitDemoConfigParam(CConfigFile& configFile);
	//获取配置参数
	const HsDemoConfigParamField& GetDemoConfigParam()
	{
		return this->m_DemoConfigParam;
	}
	//获取登录成功标志
	bool GetLoginSuccessFlag()
	{
		return this->m_bIsLoginSuccess;
	}
	//处理业务线程
	void DealBusiness();

public:
	//以下是裸协议相关定义
	int32_t EfviOrderInsert();//下单函数
	int32_t EfviOptionOrderInsert();//下单函数
    int32_t EfviOrderAction(const char* lpOrderSysID);//撤单函数
    int32_t EfviOrderActionEx(const char* lpOrderSysID, uint8_t unSessionID, int64_t nOrderRef); //回报加速撤单函数
    int32_t UdpInit();
    int32_t UdpSend(const void *buf, size_t len);
protected:
	//判断是否是错误信息
	bool _IsErrorRspInfo(CHSRspInfoField *pRspInfo);
	//处理时延统计
	void _DealTimeStamp(const CHSOrderField& refOrderField);
	//全链路监控时间时间写文件
	void _WriteTimeStamp();
	//初始化报单结构体
	void _InitOrderInsertStruct();
	//打印帮助信息
	void _ShowHelpInfo();


private:
	CHSExtendTradeApi* m_lpUserApi = nullptr;
	std::atomic<bool>  m_bIsLoginSuccess{false};//是否登录成功
	int m_iRequestId = 0;//请求ID
	CHSReqOrderInsertField m_stHSReqOrderInsert;//报单结构体
	int m_cur_order_ref = 0;//当前的委托引用
	int m_begin_order_ref = 0;//后台返回的最大委托引用
	HsDemoConfigParamField m_DemoConfigParam = {};//相关配置参数

	///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
	//以下是裸协议相关定义
	CHSConnectInfo                  m_efviConnectInfo;          //连接信息(地址、端口、token、连接标识等)
    int32_t                         m_socketUdp = -1;           //socket(此处使用原生upd socket为例)
    sockaddr_in                     m_sockaddr = {};            //sockaddr_in(t(此处使用原生upd sockaddr_in为例))
	CNanoShowFile					m_nanoReturn = {"nanoReturn"};
	CNanoShowFile					m_fpgaReturn = {"fpgaReturn"};
	
};
