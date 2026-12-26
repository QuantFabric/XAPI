#include "trade.h"

int32_t CMyNanoTradeSpi::EfviOrderInsert()
{
    CNakedProtocolReqOrderInsertField orderInsertReq = {};

    orderInsertReq.Ver = FUTU_EFVI_REQUET::PACK_VER;
    orderInsertReq.IsSell = 0;
    orderInsertReq.OffsetFlag = FUTU_EFVI_REQUET::EnumOffsetFlag::OF_Open;
    orderInsertReq.IsMarket = 0;
    //orderInsertReq.IsFok = true;   //FOK
    //orderInsertReq.IsFak = true;   //FAK
    orderInsertReq.SeatIndex = 0;
    orderInsertReq.OrderVolume = m_DemoConfigParam.OrderVolume;
    orderInsertReq.OrderPrice = m_DemoConfigParam.OrderPrice;
    orderInsertReq.OrderRef = ++m_cur_order_ref;
    if(m_DemoConfigParam.ExchangeID[1] == '1')
    {
        orderInsertReq.ExchangeID = FUTU_EFVI_REQUET::EnumExchType::ET_Czce;
    }
    else if (m_DemoConfigParam.ExchangeID[1] == '2')
    {
        orderInsertReq.ExchangeID = FUTU_EFVI_REQUET::EnumExchType::ET_Dce;    
    }
    else if (m_DemoConfigParam.ExchangeID[1] == '3')
    {
        orderInsertReq.ExchangeID = FUTU_EFVI_REQUET::EnumExchType::ET_Shfe;        
    }
    else if (m_DemoConfigParam.ExchangeID[1] == '4')
    {
        orderInsertReq.ExchangeID = FUTU_EFVI_REQUET::EnumExchType::ET_Cffex;        
    }
    else if (m_DemoConfigParam.ExchangeID[1] == '5')
    {
        orderInsertReq.ExchangeID = FUTU_EFVI_REQUET::EnumExchType::ET_Ine;        
    }
    else
    {
        orderInsertReq.ExchangeID = FUTU_EFVI_REQUET::EnumExchType::ET_Gfe;        
    }
   
    orderInsertReq.FuncType = FUTU_EFVI_REQUET::EnumFuncType::FT_Order;
    orderInsertReq.Token = m_efviConnectInfo.Token;
    strncpy(orderInsertReq.InstrumentID, m_DemoConfigParam.InstrumentID, sizeof(orderInsertReq.InstrumentID) - 1);

    return m_lpUserApi->ReqNakedProtocolOrderInsert(&orderInsertReq);

}

int32_t CMyNanoTradeSpi::EfviOptionOrderInsert()
{
    CNakedProtocolReqOptionOrderField orderInsertReq = {};

    orderInsertReq.Ver = FUTU_EFVI_REQUET::PACK_VER;
    orderInsertReq.IsSell = 0;
    orderInsertReq.OffsetFlag = FUTU_EFVI_REQUET::EnumOffsetFlag::OF_Open;
    orderInsertReq.IsMarket = 0;
    //orderInsertReq.IsFok = true;   //FOK
    //orderInsertReq.IsFak = true;   //FAK
    orderInsertReq.SeatIndex = 0;
    orderInsertReq.OrderVolume = m_DemoConfigParam.OrderVolume;
    orderInsertReq.OrderPrice = m_DemoConfigParam.OrderPrice;
    orderInsertReq.OrderRef = ++m_cur_order_ref;
    if(m_DemoConfigParam.ExchangeID[1] == '1')
    {
        orderInsertReq.ExchangeID = FUTU_EFVI_REQUET::EnumExchType::ET_Czce;
    }
    else if (m_DemoConfigParam.ExchangeID[1] == '2')
    {
        orderInsertReq.ExchangeID = FUTU_EFVI_REQUET::EnumExchType::ET_Dce;    
    }
    else if (m_DemoConfigParam.ExchangeID[1] == '3')
    {
        orderInsertReq.ExchangeID = FUTU_EFVI_REQUET::EnumExchType::ET_Shfe;        
    }
    else if (m_DemoConfigParam.ExchangeID[1] == '4')
    {
        orderInsertReq.ExchangeID = FUTU_EFVI_REQUET::EnumExchType::ET_Cffex;        
    }
    else if (m_DemoConfigParam.ExchangeID[1] == '5')
    {
        orderInsertReq.ExchangeID = FUTU_EFVI_REQUET::EnumExchType::ET_Ine;        
    }
    else
    {
        orderInsertReq.ExchangeID = FUTU_EFVI_REQUET::EnumExchType::ET_Gfe;        
    }
   
    orderInsertReq.FuncType = FUTU_EFVI_REQUET::EnumFuncType::FT_OptOrder;
    orderInsertReq.Token = m_efviConnectInfo.Token;
    strncpy(orderInsertReq.InstrumentID, m_DemoConfigParam.InstrumentID, sizeof(orderInsertReq.InstrumentID) - 1);

    return m_lpUserApi->ReqNakedProtocolOptionOrderInsert(&orderInsertReq);

}

int32_t CMyNanoTradeSpi::EfviOrderAction(const char* lpOrderSysID)
{
    CNakedProtocolReqOrderActionField orderActionReq = {};

    orderActionReq.Ver = FUTU_EFVI_REQUET::PACK_VER;
     if(m_DemoConfigParam.ExchangeID[1] == '1')
    {
        orderActionReq.ExchangeID = FUTU_EFVI_REQUET::EnumExchType::ET_Czce;
    }
    else if (m_DemoConfigParam.ExchangeID[1] == '2')
    {
        orderActionReq.ExchangeID = FUTU_EFVI_REQUET::EnumExchType::ET_Dce;    
    }
    else if (m_DemoConfigParam.ExchangeID[1] == '3')
    {
        orderActionReq.ExchangeID = FUTU_EFVI_REQUET::EnumExchType::ET_Shfe;        
    }
    else if (m_DemoConfigParam.ExchangeID[1] == '4')
    {
        orderActionReq.ExchangeID = FUTU_EFVI_REQUET::EnumExchType::ET_Cffex;        
    }
    else if (m_DemoConfigParam.ExchangeID[1] == '5')
    {
        orderActionReq.ExchangeID = FUTU_EFVI_REQUET::EnumExchType::ET_Ine;        
    }
    else
    {
        orderActionReq.ExchangeID = FUTU_EFVI_REQUET::EnumExchType::ET_Gfe;        
    }
    
    orderActionReq.FuncType = FUTU_EFVI_REQUET::EnumFuncType::FT_CancelOrder;
    orderActionReq.Token = m_efviConnectInfo.Token;
    strncpy(orderActionReq.OrderSysID, lpOrderSysID, sizeof(orderActionReq.OrderSysID) - 1);

    return m_lpUserApi->ReqNakedProtocolOrderAction(&orderActionReq);
}
int32_t CMyNanoTradeSpi::EfviOrderActionEx(const char* lpOrderSysID, uint8_t unSessionID, int64_t nOrderRef)
{
    CNakedProtocolReqOrderActionFieldEx orderActionReq = {};

    orderActionReq.Ver = FUTU_EFVI_REQUET::PACK_VER;
    if (m_DemoConfigParam.ExchangeID[1] == '1')
    {
        orderActionReq.ExchangeID = FUTU_EFVI_REQUET::EnumExchType::ET_Czce;
    }
    else if (m_DemoConfigParam.ExchangeID[1] == '2')
    {
        orderActionReq.ExchangeID = FUTU_EFVI_REQUET::EnumExchType::ET_Dce;
    }
    else if (m_DemoConfigParam.ExchangeID[1] == '3')
    {
        orderActionReq.ExchangeID = FUTU_EFVI_REQUET::EnumExchType::ET_Shfe;
    }
    else if (m_DemoConfigParam.ExchangeID[1] == '4')
    {
        orderActionReq.ExchangeID = FUTU_EFVI_REQUET::EnumExchType::ET_Cffex;
    }
    else if (m_DemoConfigParam.ExchangeID[1] == '5')
    {
        orderActionReq.ExchangeID = FUTU_EFVI_REQUET::EnumExchType::ET_Ine;
    }
    else
    {
        orderActionReq.ExchangeID = FUTU_EFVI_REQUET::EnumExchType::ET_Gfe;
    }

    orderActionReq.FuncType = FUTU_EFVI_REQUET::EnumFuncType::FT_CancelOrderEx;

    orderActionReq.Token = this->m_efviConnectInfo.Token;
    strncpy(orderActionReq.OrderSysID, lpOrderSysID, sizeof(orderActionReq.OrderSysID) - 1);
    orderActionReq.SessionID = unSessionID;
    orderActionReq.OrderRef = nOrderRef;
    return m_lpUserApi->ReqFpgaOrderAction(&orderActionReq);
}
int32_t CMyNanoTradeSpi::UdpInit()
{
    if (-1 == m_socketUdp)
    {
        m_socketUdp = socket(AF_INET, SOCK_DGRAM, 0);
        if (-1 == m_socketUdp)
        {
            cout << "udp socket error:" << errno << endl;
            return -1;
        }

        m_sockaddr.sin_family = AF_INET;
        m_sockaddr.sin_addr.s_addr = inet_addr(m_efviConnectInfo.IPAddress);
        m_sockaddr.sin_port = htons((unsigned short)m_efviConnectInfo.Port);
        if (m_sockaddr.sin_addr.s_addr == INADDR_ANY)
        {
            cout << "error ip addr:" << m_efviConnectInfo.IPAddress << endl;
            return -1;
        }
    }
    
    return 0;

}
int32_t CMyNanoTradeSpi::UdpSend(const void *buf, size_t len)
{
    size_t res = sendto(m_socketUdp, buf, len, 0, reinterpret_cast<sockaddr*>(&m_sockaddr), sizeof(m_sockaddr));
    if (res > 0)
    {
        std::cout << "udp send size:" << len << std::endl;
    }
    else
    {
        std::cout << "udp send error:" << errno << std::endl;
        return -1;
    }

    return 0;
}