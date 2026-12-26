#include "trade.h"

bool CMyNanoTradeSpi::_IsErrorRspInfo(CHSRspInfoField *pRspInfo)
{
	bool ret = ((pRspInfo) && (pRspInfo->ErrorID != 0));
	if (ret)
	{
        printf("ErrorID:%d, ErrorMsg:%s\n", pRspInfo->ErrorID, pRspInfo->ErrorMsg);
	}
	return ret;
}

void  CMyNanoTradeSpi::OnFrontConnected()
{
	// 当连接建立成功后，在这里启动子线程运行
	printf("OnFrontConnected Enter\r\n");
    CHSReqAuthenticateField stHSReqAuthenticate = {};
    
    strncpy(stHSReqAuthenticate.AccountID, m_DemoConfigParam.AccountID, sizeof(stHSReqAuthenticate.AccountID) - 1);
    strncpy(stHSReqAuthenticate.AppID, m_DemoConfigParam.AppID, sizeof(stHSReqAuthenticate.AppID) - 1);
    strncpy(stHSReqAuthenticate.Password, m_DemoConfigParam.Password, sizeof(stHSReqAuthenticate.Password) - 1);
    strncpy(stHSReqAuthenticate.AuthCode, m_DemoConfigParam.AuthCode,sizeof(stHSReqAuthenticate.AuthCode) - 1);

    //连接成功后，开始调用认证，认证成功后会收到OnRspAuthenticate
    int iRet = m_lpUserApi->ReqAuthenticate(&stHSReqAuthenticate, 100);
    if(iRet != SDK_OK) 
    {
        printf("ReqAuthenticate Error:iRet:%d, %s\n", iRet, m_lpUserApi->GetApiErrorMsg(iRet));
    }
    printf("ReqAuthenticate Send\n");

	return;
}

void  CMyNanoTradeSpi::OnFrontDisconnected(int nReason)
{
    cout<<"OnFrontDisconnected Enter"<<endl;
	cout<<m_lpUserApi->GetApiErrorMsg(nReason)<<endl;
	return;
}

void CMyNanoTradeSpi::OnRspAuthenticate(CHSRspAuthenticateField *pRspAuthenticate, CHSRspInfoField *pRspInfo, int nRequestID, bool bIsLast)
{
    //判断是否错误应答
    if (_IsErrorRspInfo(pRspInfo))
    {
        return;
    }
    //判断是否是最后一个包
    if(!pRspAuthenticate && bIsLast == true )
    {
        cout<<"OnRspAuthenticate Error!"<<endl;
    } 
    else 
    {
         cout<<"************************OnRspAuthenticate Enter!*************************"<<endl;
        //打印认证应答消息
        CMyNanoShowHelpInfo::ShowRspAuthenticateInfo(*pRspAuthenticate);

        //收到认证争取应答，开始发送登录请求，登录成功后收到OnRspUserLogin
        CHSReqUserLoginField stHSReqUserLogin = {};
        strncpy(stHSReqUserLogin.AccountID, m_DemoConfigParam.AccountID, sizeof(stHSReqUserLogin.AccountID) - 1);
        strncpy(stHSReqUserLogin.Password, m_DemoConfigParam.Password,sizeof(stHSReqUserLogin.Password) - 1);
        //投资者端应用类别,这里必须传7
        stHSReqUserLogin.UserApplicationType = '7';
        int iRet = m_lpUserApi->ReqUserLogin(&stHSReqUserLogin, m_iRequestId++);
        if(iRet != SDK_OK) 
        {
            printf("ReqUserLogin Error:iRet:%d, %s\n", iRet, m_lpUserApi->GetApiErrorMsg(iRet));
        }
        printf("ReqUserLogin Send\n");
    }
}

//客户登录
void  CMyNanoTradeSpi::OnRspUserLogin(CHSRspUserLoginField *pRspUserLogin, CHSRspInfoField *pRspInfo, int nRequestID, bool bIsLast)
{
    //判断是否错误应答
    if (_IsErrorRspInfo(pRspInfo))
    {
        return;
    }
    //判断是否是最后一个包
    if(!pRspUserLogin && bIsLast == true )
    {
        cout<<"OnRspUserLogin Error!"<<endl;
    } 
    else
    {        
        //置位登录成功标志
        m_bIsLoginSuccess = true;

        cout<<"************************OnRspUserLogin Enter!*************************"<<endl;
        //获取最大委托引用
        m_cur_order_ref = atoi(pRspUserLogin->MaxOrderRef);
        m_begin_order_ref = m_cur_order_ref;

        //裸协议增加相关代码
        auto& connInfo = m_lpUserApi->GetConnectInfo();
        memcpy(&m_efviConnectInfo, &connInfo, sizeof(m_efviConnectInfo));
        std::cout << "Efvi Token" << ":" << m_efviConnectInfo.Token << std::endl;
        std::cout << "Efvi IPAddress" << ":" << m_efviConnectInfo.IPAddress  << std::endl;
        std::cout << "Efvi Port" << ":" << m_efviConnectInfo.Port << std::endl;

        //如果使用裸协议接入，初始化UDP
	    (void)this->UdpInit();

        //打印登录应答信息
        CMyNanoShowHelpInfo::ShowRspUserLogin(*pRspUserLogin);
        //登录成功后，这里查询下席位信息
        CHSReqQrySeatIDField req  = {};
        int iRet = m_lpUserApi->ReqQrySeatID(&req, this->m_iRequestId++);
        if (iRet != SDK_OK)
        {
            printf("ReqQrySeatID Error:%d, %s\n", iRet, m_lpUserApi->GetApiErrorMsg(iRet));
        }
        printf("ReqQrySeatID Send\n");
    }
}
//报单录入
void  CMyNanoTradeSpi::OnRspErrorOrderInsert(CHSRspOrderInsertField *pRspOrderInsert, CHSRspInfoField *pRspInfo, int nRequestID, bool bIsLast)
{
    //判断是否错误应答
    if (_IsErrorRspInfo(pRspInfo))
    {
        return;
    }
    //判断是否是最后一个包
    if(!pRspOrderInsert && bIsLast == true )
    {
        cout<<"OnRspErrorOrderInsert Last!"<<endl;
    }
    else
    {
        //打印登录应答消息
        CMyNanoShowHelpInfo::ShowRspErrorOrderInsert(*pRspOrderInsert);
    }
}
//撤单
void  CMyNanoTradeSpi::OnRspOrderAction(CHSRspOrderActionField *pRspOrderAction, CHSRspInfoField *pRspInfo, int nRequestID, bool bIsLast)
{
    //判断是否错误应答
    if (_IsErrorRspInfo(pRspInfo))
    {
        cout<<"************************OnRspOrderAction Error Enter!*************************"<<endl;
        printf("\t%30s = %35d\r\n","SessionID:",pRspOrderAction->SessionID);
        printf("\t%30s = %35s\r\n","OrderRef:",pRspOrderAction->OrderRef);
        return;
    }
    //判断是否是最后一个包
    if(!pRspOrderAction && bIsLast == true )
    {
       cout<<"OnRspOrderAction Last!"<<endl;
    }
    else
    {
        CMyNanoShowHelpInfo::ShowRspOrderAction(*pRspOrderAction);
    }
}
//持仓汇总查询
void  CMyNanoTradeSpi::OnRspQryPosition(CHSRspQryPositionField *pRspQryPosition, CHSRspInfoField *pRspInfo, int nRequestID, bool bIsLast)
{
    //判断是否错误应答
    if (_IsErrorRspInfo(pRspInfo))
    {
        return;
    }
    //判断是否是最后一个包
    if(! pRspQryPosition && bIsLast == true )
    {
        cout<<"OnRspQryPosition Last!"<<endl;
    }
    else
    { 
        CMyNanoShowHelpInfo::ShowRspQryPosition(*pRspQryPosition);
    }
}
//资金账户查询
void  CMyNanoTradeSpi::OnRspQryTradingAccount(CHSRspQryTradingAccountField *pRspQryTradingAccount, CHSRspInfoField *pRspInfo, int nRequestID, bool bIsLast)
{
    //判断是否错误应答
    if (_IsErrorRspInfo(pRspInfo))
    {
        return;
    }
    //判断是否是最后一个包
    if(! pRspQryTradingAccount && bIsLast == true )
    {
        cout<<"OnRspQryTradingAccount Last!"<<endl;
    }
    else
    {
        CMyNanoShowHelpInfo::ShowRspQryTradingAccount(*pRspQryTradingAccount);
    }
}
//报单查询
void  CMyNanoTradeSpi::OnRspQryOrder(CHSOrderField *pRspQryOrder, CHSRspInfoField *pRspInfo, int nRequestID, bool bIsLast)
{
    //判断是否错误应答
    if (_IsErrorRspInfo(pRspInfo))
    {
        return;
    }
    //判断是否是最后一个包
    if(! pRspQryOrder && bIsLast == true )
    {
        cout<<"OnRspQryOrder Last!"<<endl;
    }
    else
    {
        CMyNanoShowHelpInfo::ShowRspQryOrder(*pRspQryOrder);
    }
}
//成交查询
void  CMyNanoTradeSpi::OnRspQryTrade(CHSTradeField *pRspQryTrade, CHSRspInfoField *pRspInfo, int nRequestID, bool bIsLast)
{
    //判断是否错误应答
    if (_IsErrorRspInfo(pRspInfo))
    {
        return;
    }
    //判断是否是最后一个包
    if(! pRspQryTrade && bIsLast == true )
    {
         cout<<"OnRspQryTrade Last!"<<endl;
    }
    else
    {
        CMyNanoShowHelpInfo::ShowRspQryTrade(*pRspQryTrade);
    }
}
//合约信息查询
void  CMyNanoTradeSpi::OnRspQryInstrument(CHSRspQryInstrumentField *pRspQryInstrument, CHSRspInfoField *pRspInfo, int nRequestID, bool bIsLast)
{
    //判断是否错误应答
    if (_IsErrorRspInfo(pRspInfo))
    {
        return;
    }
    //判断是否是最后一个包
    if(!pRspQryInstrument && bIsLast == true )
    {
        cout<<"OnRspQryInstrument Last!"<<endl;
    }
    else
    {
        CMyNanoShowHelpInfo::ShowRspQryInstrument(*pRspQryInstrument);
    }
}
//席位查询
void CMyNanoTradeSpi::OnRspQrySeatID(CHSRspQrySeatIDField *pRspQrySeatID, CHSRspInfoField* pRspInfo, int nRequestID, bool bIsLast)
{
    //判断是否错误应答
    if (_IsErrorRspInfo(pRspInfo))
    {
        return;
    }
    //判断是否是最后一个包
    if(!pRspQrySeatID && bIsLast)
    {
        cout<<"OnRspQrySeatID Last!"<<endl;
    }
    else
    {
        CMyNanoShowHelpInfo::ShowRspQrySeatID(*pRspQrySeatID);
    }
}

//行情查询
void  CMyNanoTradeSpi::OnRspQryDepthMarketData(CHSDepthMarketDataField *pRspQryDepthMarketData, CHSRspInfoField *pRspInfo, int nRequestID, bool bIsLast)
{
    //判断是否错误应答
    if (_IsErrorRspInfo(pRspInfo))
    {
        return;
    }
    //判断是否是最后一个包
    if(! pRspQryDepthMarketData && bIsLast == true )
    {
         cout<<"OnRspQryDepthMarketData Last!"<<endl;
    }
    else
    {
        CMyNanoShowHelpInfo::ShowRspQryDepthMarketData(*pRspQryDepthMarketData);
    }
}

//报单数量查询
void CMyNanoTradeSpi::OnRspQryOrderVolume(CHSRspQryOrderVolumeField *pRspQryOrderVolume, CHSRspInfoField *pRspInfo, int nRequestID, bool bIsLast)
{
    //判断是否错误应答
    if (_IsErrorRspInfo(pRspInfo))
    {
        return;
    }
    //判断是否是最后一个包
    if(! pRspQryOrderVolume && bIsLast == true )
    {
         cout<<"OnRspQryOrderVolume Last!"<<endl;
    }
    else
    {
        CMyNanoShowHelpInfo::ShowOrderVolume(*pRspQryOrderVolume);
    }
}

/// Description: 主推-成交回报
void CMyNanoTradeSpi::OnRtnTrade(CHSTradeField *pRtnTrade)
{
    if (nullptr != pRtnTrade)
    {
        if (false == this->m_DemoConfigParam.OrderTimeStamp)
        {
            CMyNanoShowHelpInfo::ShowRtnTrade(*pRtnTrade);
        }
        else
        {
            m_nanoReturn.Write(*pRtnTrade);
        }
    }
}

/// Description: 主推-报单回报
void CMyNanoTradeSpi::OnRtnOrder(CHSOrderField *pRtnOrder) 
{
    if (nullptr != pRtnOrder)
    {
        if (false == this->m_DemoConfigParam.OrderTimeStamp)
        {
            CMyNanoShowHelpInfo::ShowRtnOrder(*pRtnOrder);
        }
        else
        {
            m_nanoReturn.Write(*pRtnOrder);
            //处理时延统计
            //_DealTimeStamp(*pRtnOrder);
        }
    }
}

//1个预埋单调用必须实现
void CMyNanoTradeSpi::OnRspErrorAdvanceOrderInsert(CHSRspOrderInsertField* pRspOrderInsert, CHSRspInfoField* pRspInfo, int nRequestID, bool bIsLast)
{
    //判断是否错误应答
    if (_IsErrorRspInfo(pRspInfo))
    {
        return;
    }
    //判断是否是最后一个包
    if(!pRspOrderInsert && bIsLast == true )
    {
        cout<<"OnRspErrorAdvanceOrderInsert Last!"<<endl;
    }
    else
    {
        //打印登录应答消息
        CMyNanoShowHelpInfo::ShowRspErrorOrderInsert(*pRspOrderInsert);
    }

    return;
}

/// Description: 主推-交易所状态
void CMyNanoTradeSpi::OnRtnExchangeStatus(CHSExchangeStatusField *pRtnExchangeStatus)
{
    if (nullptr != pRtnExchangeStatus)
    {
        CMyNanoShowHelpInfo::ShowRtnExchStatus(pRtnExchangeStatus);
    }
}

void CMyNanoTradeSpi::OnRtnQuote(CHSQuoteField *pRtnQuote)
{
    if (nullptr != pRtnQuote)
    {
        CMyNanoShowHelpInfo::ShowRtnQuote(*pRtnQuote);
    }
}

void CMyNanoTradeSpi::OnRtnForQuote(CHSForQuoteField *pRtnForQuote)
{
    if(nullptr != pRtnForQuote)
    {
        CMyNanoShowHelpInfo::ShowRtnForQuote(*pRtnForQuote);
    }
}

/// Description:报价录入
void CMyNanoTradeSpi::OnRspErrorQuoteInsert(CHSRspQuoteInsertField *pRspQuoteInsert, CHSRspInfoField *pRspInfo, int nRequestID, bool bIsLast) 
{
    //判断是否错误应答
    if (_IsErrorRspInfo(pRspInfo))
    {
        CMyNanoShowHelpInfo::ShowRspQuote(*pRspQuoteInsert);
        return;
    }
}

/// Description:报价撤单
void CMyNanoTradeSpi::OnRspQuoteAction(CHSRspQuoteActionField *pRspQuoteAction, CHSRspInfoField *pRspInfo, int nRequestID, bool bIsLast)
{
    //判断是否错误应答
    if (_IsErrorRspInfo(pRspInfo))
    {
        return;
    }
    if (pRspQuoteAction)
    {
        CMyNanoShowHelpInfo::ShowRspQuoteAction(*pRspQuoteAction);
    }
}