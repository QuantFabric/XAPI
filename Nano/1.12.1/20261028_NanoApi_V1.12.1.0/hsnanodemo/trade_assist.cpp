#include "trade.h"

//下单间隔时间(ns)
static const int64_t g_OrderTimeStamp = 10 * 1000;
static const uint32_t g_MaxSeatNum = 20;
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////

///////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//全链路统计相关参数
static uint32_t g_CurRecvCount = 0;
static const  uint32_t g_OrderInsertCount = 100;
static const  uint32_t g_MaxTimeStampCount = g_OrderInsertCount * g_MaxSeatNum;
//时间戳记录
struct TimeStamp
{
    int64_t      TimeStampBegin = 0; //调用ReqOrderInsert的时间戳
    int64_t      TimeStampEnd = 0;  //报单收到交易所回报的时间戳
    HSOrderSysID OrderSysID;        //主场单号
    HSSeatIndex  SeatIndex;         //席位索引    
    HSAccountID  AccountID;         ///账号
    HSSessionID  SessionID;         //会话
    HSRef        OrderRef;          //委托引用
};

//这里统计每笔报单的全链路延迟
static TimeStamp g_TimeStamp[g_MaxTimeStampCount] = {};
//这里统计每个席位的全链路统计数据
static int64_t g_TimeStampSeatIndex[g_MaxSeatNum] = {};
//落地csv文件
static const char* g_TimeStampFile = "hsfast_timestamp.csv";
static const char* APP_NAME = "hsfastdemo";
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////

void  CMyNanoTradeSpi:: DealBusiness()
{
		 _ShowHelpInfo();
		while(1)
		{
           
			int32_t cmd = 0;
			cin.clear();
			cin.sync();
			cin>>cmd;
            switch(cmd) 
            {
                case 100:
                {
                    _ShowHelpInfo();
                    break;
                }

                case 1:
                {
                    printf("###############################ReqOrderInsert Send Begin###############################\r\n");
                    //当前收到回报的个数清0
                    g_CurRecvCount = 0;
                    for(uint32_t iLoop = 0; iLoop < g_OrderInsertCount; iLoop++)
                    {
                        //按照后台席位个数来轮询，每个席位报单一笔
                        for(uint32_t jSeatNumLoop = 0; jSeatNumLoop < m_DemoConfigParam.SeatNum; jSeatNumLoop++)
                        {
                            //初始化报单结构体
                            _InitOrderInsertStruct();

                            //记录下单时间戳,下单之前记录
                            uint32_t iHaveOrderCountLoop = static_cast<uint32_t>(m_cur_order_ref - m_begin_order_ref - 1);
                            if ((iHaveOrderCountLoop >= 0) && (iHaveOrderCountLoop < g_MaxTimeStampCount))
                            {
                                g_TimeStamp[iHaveOrderCountLoop].TimeStampBegin = std::chrono::steady_clock::now().time_since_epoch().count();
                            } 

                            //调用报单函数
                            int32_t iRet = m_lpUserApi->ReqOrderInsert(&m_stHSReqOrderInsert,this->m_iRequestId++);
                            if (iRet != SDK_OK)
                            {
                                printf("ReqOrderInsert Error:%s\n",m_lpUserApi->GetApiErrorMsg(iRet));
                            }

                            //下单间隔时间
                            MySleep(g_OrderTimeStamp);
                        }

                        //每次报单完成后，进行一个EfviPollWait
                        m_lpUserApi->EfviPollWait();
                        
                        //每次下单n笔后，等待500ms,按照行情500ms一个tick
                        MySleep(500*1000*1000);
                    }
                    printf("###############################ReqOrderInsert Send End###############################\r\n");
                    break;
                }
                case 2:
                {
                    printf("###############################ReqOrderInsert Send Begin###############################\r\n");
                    //初始化报单结构体
                    _InitOrderInsertStruct();

                    //调用报单函数
                    int32_t iRet = m_lpUserApi->ReqOrderInsert(&m_stHSReqOrderInsert,this->m_iRequestId++);
                    if (iRet != SDK_OK)
                    {
                        printf("ReqOrderInsert Error:%s\n",m_lpUserApi->GetApiErrorMsg(iRet));
                    }
                    printf("###############################ReqOrderInsert Send End###############################\r\n");
                    break;
                }
                case 3:
                {
                    CHSReqOrderActionField stHSReqOrderAction = {};
                    char szTemp[260] = {};
                    printf("Please input ExchangeID (If you want to pass empty, just press [Enter]):");
                    cin.clear();
                    cin.ignore();
                    cin.get(szTemp,260,'\n');
                    if (szTemp[0] == 10)
                        strncpy(stHSReqOrderAction.ExchangeID,"", sizeof(stHSReqOrderAction.ExchangeID) - 1);
                    else
                        strncpy(stHSReqOrderAction.ExchangeID,szTemp,sizeof(stHSReqOrderAction.ExchangeID) - 1);
                    printf("Please input OrderSysID (If you want to pass empty, just press [Enter]):");
                    cin.clear();
                    cin.ignore();
                    cin.get(szTemp,260,'\n');
                    if (szTemp[0] == 10)
                        strncpy(stHSReqOrderAction.OrderSysID,"", sizeof(stHSReqOrderAction.OrderSysID) - 1);
                    else
                        strncpy(stHSReqOrderAction.OrderSysID,szTemp,sizeof(stHSReqOrderAction.OrderSysID) - 1);

                    int iRet = m_lpUserApi->ReqOrderAction(&stHSReqOrderAction,this->m_iRequestId++);
                    if (iRet != SDK_OK)
                    {
                        printf("ReqOrderAction Error:%s\n",m_lpUserApi->GetApiErrorMsg(iRet));
                    }
                    break;
                }
                case 4:
                {
                    CHSReqOrderActionField stHSReqOrderAction = {};
                    char szTemp[260] = {};
                    printf("Please input ExchangeID (If you want to pass empty, just press [Enter]):");
                    cin.clear();
                    cin.ignore();
                    cin.get(szTemp,260,'\n');
                    if (szTemp[0] == 10)
                        strncpy(stHSReqOrderAction.ExchangeID,"", sizeof(stHSReqOrderAction.ExchangeID) - 1);
                    else
                        strncpy(stHSReqOrderAction.ExchangeID,szTemp,sizeof(stHSReqOrderAction.ExchangeID) - 1);
                    
                    printf("Please input SessionID (If you want to pass empty, just press [Enter]):");
                    cin.clear();
                    cin.ignore();
                    cin.get(szTemp,260,'\n');
                    stHSReqOrderAction.SessionID = atoi(szTemp);
                   
                    printf("Please input OrderRef (If you want to pass empty, just press [Enter]):");
                    cin.clear();
                    cin.ignore();
                    cin.get(szTemp,260,'\n');
                    if (szTemp[0] == 10)
                        strncpy(stHSReqOrderAction.OrderRef,"", sizeof(stHSReqOrderAction.OrderRef) - 1);
                    else
                        strncpy(stHSReqOrderAction.OrderRef,szTemp,sizeof(stHSReqOrderAction.OrderRef) - 1);

                    int iRet = m_lpUserApi->ReqOrderAction(&stHSReqOrderAction,this->m_iRequestId++);
                    if (iRet != SDK_OK)
                    {
                        printf("ReqOrderAction Error:%s\n",m_lpUserApi->GetApiErrorMsg(iRet));
                    }
                    break;
                }
                case 5:
                {
                    CHSReqQryPositionField stHSReqQryPosition = {};
                    //ExchangeID赋值为\0时，表示查询所有交易所的，指定交易所查询，赋值F1或F2或F3或F4或F5或F6
                    //InstrumentID赋值为\0时，表示查询所有所有合约，指定合约查询，赋值指定合约
                    //指定合约查询时，ExchangeID必须赋值,不支持ExchangeID赋值为\0，InstrumentID赋值指定合约查询
                    strncpy(stHSReqQryPosition.ExchangeID, m_DemoConfigParam.ExchangeID, sizeof(stHSReqQryPosition.ExchangeID) - 1);
                    strncpy(stHSReqQryPosition.InstrumentID,m_DemoConfigParam.InstrumentID,sizeof(stHSReqQryPosition.InstrumentID) - 1);

                    int iRet = m_lpUserApi->ReqQryPosition(&stHSReqQryPosition,this->m_iRequestId++);
                    if (iRet != SDK_OK)
                    {
                        printf("ReqQryPosition Error:%s\n",m_lpUserApi->GetApiErrorMsg(iRet));
                    }
                    break;
                }
                case 6:
                {
                    CHSReqQryTradingAccountField stHSReqQryTradingAccount  = {};
                    int iRet = m_lpUserApi->ReqQryTradingAccount(&stHSReqQryTradingAccount,this->m_iRequestId++);
                    if (iRet != SDK_OK)
                    {
                        printf("ReqQryTradingAccount Error:%s\n",m_lpUserApi->GetApiErrorMsg(iRet));
                        cout<<endl;
                    }

                    break;
                }
                case 7:
                {
                    CHSReqQryOrderField stHSReqQryOrder  = {};
                    char szTemp[260] = {};
                    printf("Please input OrderSysID (If you want to pass empty, just press [Enter]):");
                    cin.clear();
                    cin.ignore();
                    cin.get(szTemp,260,'\n');
                    if (szTemp[0] == 10)
                        strncpy(stHSReqQryOrder.OrderSysID,"", sizeof(stHSReqQryOrder.OrderSysID) - 1);
                    else
                        strncpy(stHSReqQryOrder.OrderSysID,szTemp,sizeof(stHSReqQryOrder.OrderSysID) - 1);

                    int iRet = m_lpUserApi->ReqQryOrder(&stHSReqQryOrder,this->m_iRequestId++);
                    if (iRet != SDK_OK)
                    {
                        printf("ReqQryOrder Error:%s\n",m_lpUserApi->GetApiErrorMsg(iRet));
                    }
                    break;
                }
                case 8:
                {
                    CHSReqQryTradeField stHSReqQryTrade = {};
                    //ExchangeID赋值为\0时，表示查询所有交易所的，指定交易所查询，赋值F1或F2或F3或F4或F5或F6
                    //InstrumentID赋值为\0时，表示查询所有所有合约，指定合约查询，赋值指定合约
                    //指定合约查询时，ExchangeID必须赋值,不支持ExchangeID赋值为\0，InstrumentID赋值指定合约查询
                    strncpy(stHSReqQryTrade.ExchangeID,m_DemoConfigParam.ExchangeID, sizeof(stHSReqQryTrade.ExchangeID) - 1);
                    strncpy(stHSReqQryTrade.InstrumentID,m_DemoConfigParam.InstrumentID,sizeof(stHSReqQryTrade.InstrumentID) -1);

                    int iRet = m_lpUserApi->ReqQryTrade(&stHSReqQryTrade,this->m_iRequestId++);
                    if (iRet != SDK_OK)
                    {
                        printf("ReqQryTrade Error:%s\n",m_lpUserApi->GetApiErrorMsg(iRet));
                    }
                    break;
                }
                case 9:
                {
                    CHSReqQryInstrumentField stHSReqQryInstrument = {};
                    //ExchangeID赋值为\0时，表示查询所有交易所的，指定交易所查询，赋值F1或F2或F3或F4或F5或F6
                    //InstrumentID赋值为\0时，表示查询所有所有合约，指定合约查询，赋值指定合约
                    //指定合约查询时，ExchangeID必须赋值,不支持ExchangeID赋值为\0，InstrumentID赋值指定合约查询
                    strncpy(stHSReqQryInstrument.ExchangeID, m_DemoConfigParam.ExchangeID, sizeof(stHSReqQryInstrument.ExchangeID) - 1);
                    strncpy(stHSReqQryInstrument.InstrumentID, m_DemoConfigParam.InstrumentID, sizeof(stHSReqQryInstrument.InstrumentID) - 1);
                    int iRet = m_lpUserApi->ReqQryInstrument(&stHSReqQryInstrument,this->m_iRequestId++);
                    if (iRet != SDK_OK)
                    {
                        printf("ReqQryInstrument Error:%s\n",m_lpUserApi->GetApiErrorMsg(iRet));
                    }
                    break;
                }
                case 10:
                {
                    CHSReqQrySeatIDField req  = {};
                    int iRet = m_lpUserApi->ReqQrySeatID(&req, this->m_iRequestId++);
                    if (iRet != SDK_OK)
                    {
                        printf("ReqQrySeatID Error:%s\n",m_lpUserApi->GetApiErrorMsg(iRet));
                    }
                    break;
                }
                case 11:
                {
                    CHSReqQryDepthMarketDataField stHSReqQryDepthMarketData = {};
                    //ExchangeID赋值为\0时，表示查询所有交易所的，指定交易所查询，赋值F1或F2或F3或F4或F5或F6
                    //InstrumentID赋值为\0时，表示查询所有所有合约，指定合约查询，赋值指定合约
                    //指定合约查询时，ExchangeID必须赋值,不支持ExchangeID赋值为\0，InstrumentID赋值指定合约查询
                    strncpy(stHSReqQryDepthMarketData.ExchangeID, m_DemoConfigParam.ExchangeID, sizeof(stHSReqQryDepthMarketData.ExchangeID) - 1);
                    strncpy(stHSReqQryDepthMarketData.InstrumentID, m_DemoConfigParam.InstrumentID, sizeof(stHSReqQryDepthMarketData.InstrumentID) - 1);
                    int iRet = m_lpUserApi->ReqQryDepthMarketData(&stHSReqQryDepthMarketData,this->m_iRequestId++);
                    if (iRet != SDK_OK)
                    {
                        printf("ReqQryDepthMarketData Error:%s\n",m_lpUserApi->GetApiErrorMsg(iRet));
                    }
                    break;
                }

                case 12:
                {
                   printf("###############################ReqAdvanceOrderInsert Send Begin###############################\r\n");
                    //初始化报单结构体
                    _InitOrderInsertStruct();

                    //调用报单函数
                    int32_t iRet = m_lpUserApi->ReqAdvanceOrderInsert(&m_stHSReqOrderInsert,this->m_iRequestId++);
                    if (iRet != SDK_OK)
                    {
                        printf("ReqAdvanceOrderInsert Error:%s\n",m_lpUserApi->GetApiErrorMsg(iRet));
                    }
                    printf("###############################ReqAdvanceOrderInsert Send End###############################\r\n");
                    break;
                }
                case 13:
                {
                    printf("###############################EfviOrderInsert Send Begin###############################\r\n");
                    int32_t iRet = EfviOrderInsert();
                    if (iRet != SDK_OK)
                    {
                        printf("EfviOrderInsert Error:%s\n",m_lpUserApi->GetApiErrorMsg(iRet));
                    }
                    printf("###############################EfviOrderInsert Send End###############################\r\n");
                    break;
                }
                case 14:
                {
                    printf("###############################EfviOrderAction Send Begin###############################\n");
                    char szOrderSysID[260] = {};
                    printf("Please input OrderSysID (If you want to pass empty, just press [Enter]):");
                    cin.clear();
                    cin.ignore();
                    cin.get(szOrderSysID,260,'\n');
                    int32_t iRet = EfviOrderAction(szOrderSysID);
                    if (iRet != SDK_OK)
                    {
                        printf("EfviOrderAction Error:%s\n",m_lpUserApi->GetApiErrorMsg(iRet));
                    }
                    printf("###############################EfviOrderAction Send End###############################\r\n");
                    break;
                }
                case 15:
                {
                    printf("###############################EfviOrderActionEx Send Begin###############################\r\n");
                    char szOrderSysID[260] = {};
                    char szSession[8] = {};
                    char szOrderRef[16] = {};
                    printf("Please input OrderSysID (If you want to pass empty, just press [Enter]):");
                    cin.clear();
                    cin.ignore();
                    cin.get(szOrderSysID, 260, '\n');

                    printf("Please input SessionID (If you want to pass empty, just press [Enter]):");
                    cin.clear();
                    cin.ignore();
                    cin.get(szSession, 8, '\n');

                    printf("Please input OrderRef (If you want to pass empty, just press [Enter]):");
                    cin.clear();
                    cin.ignore();
                    cin.get(szOrderRef, 16, '\n');

                    int32_t iRet = EfviOrderActionEx(szOrderSysID, atoi(szSession), atoll(szOrderRef));
                    if (iRet != SDK_OK)
                    {
                        printf("EfviOrderActionEx Error:%s\n",m_lpUserApi->GetApiErrorMsg(iRet));
                    }
                    printf("###############################EfviOrderActionEx Send End###############################\r\n");
                    break;
                }
                case 16:
                {
                    printf("###############################ReqAuthenticate Send Begin###############################\r\n");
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
                    printf("###############################ReqAuthenticate Send End###############################\r\n");
                    break;
                }

                case 17:
                {
                    printf("###############################EfviOrderPreHeat Send Begin###############################\r\n");

                    CNakedProtocolReqOrderInsertField orderInsertReq = {};

                    orderInsertReq.Ver = FUTU_EFVI_REQUET::PACK_VER;
                    orderInsertReq.IsSell = 0;   //买、卖
                    orderInsertReq.OffsetFlag = FUTU_EFVI_REQUET::EnumOffsetFlag::OF_Open;   //开仓、平仓、平今
                    orderInsertReq.IsMarket = 0; //市价、限价
                    //orderInsertReq.IsFok = true;   //FOK
                    //orderInsertReq.IsFak = true;   //FAK
                    orderInsertReq.SeatIndex = 0;
                    orderInsertReq.OrderVolume = m_DemoConfigParam.OrderVolume;
                    orderInsertReq.OrderPrice = m_DemoConfigParam.OrderPrice;
                    orderInsertReq.OrderRef = ++m_cur_order_ref;

                    if (m_DemoConfigParam.ExchangeID[1] == '1')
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
                    orderInsertReq.FuncType = FUTU_EFVI_REQUET::EnumFuncType::FT_PreHeatOrder;
                    orderInsertReq.Token = m_efviConnectInfo.Token;
                    strncpy(orderInsertReq.InstrumentID, m_DemoConfigParam.InstrumentID, sizeof(orderInsertReq.InstrumentID) - 1);

                    int32_t iRet = m_lpUserApi->ReqPreHeatOrderInsert(&orderInsertReq);
                    if (iRet != SDK_OK)
                    {
                        printf("ReqPreHeatOrderInsert Error:%s\n", m_lpUserApi->GetApiErrorMsg(iRet));
                    }
                    printf("###############################EfviOrderPreHeat Send End###############################\r\n");
                    break;
                }
                case 18:
                {
                    printf("###############################SetOrderPreHeat Send Begin###############################\r\n");
                    FUTU_EFVI_REQUET::EnumExchType ExchangeID;
                    char szInstrumentID[23] = { 0 };
                    if (m_DemoConfigParam.ExchangeID[1] == '1')
                    {
                        ExchangeID = FUTU_EFVI_REQUET::EnumExchType::ET_Czce;
                    }
                    else if (m_DemoConfigParam.ExchangeID[1] == '2')
                    {
                        ExchangeID = FUTU_EFVI_REQUET::EnumExchType::ET_Dce;
                    }
                    else if (m_DemoConfigParam.ExchangeID[1] == '3')
                    {
                        ExchangeID = FUTU_EFVI_REQUET::EnumExchType::ET_Shfe;
                    }
                    else if (m_DemoConfigParam.ExchangeID[1] == '4')
                    {
                        ExchangeID = FUTU_EFVI_REQUET::EnumExchType::ET_Cffex;
                    }
                    else if (m_DemoConfigParam.ExchangeID[1] == '5')
                    {
                        ExchangeID = FUTU_EFVI_REQUET::EnumExchType::ET_Ine;
                    }
                    else
                    {
                        ExchangeID = FUTU_EFVI_REQUET::EnumExchType::ET_Gfe;
                    }

                    strncpy(szInstrumentID, m_DemoConfigParam.InstrumentID, sizeof(szInstrumentID) - 1);

                    int32_t iRet = m_lpUserApi->SetOrderPreHeat(ExchangeID, szInstrumentID);
                    if (iRet != SDK_OK)
                    {
                        printf("SetOrderPreHeat Error:%s\n", m_lpUserApi->GetApiErrorMsg(iRet));
                    }
                    printf("###############################SetOrderPreHeat Send End###############################\r\n");
                    break;
                }
                case 19:
                {
                    printf("###############################EfviOptionOrderPreHeat Send Begin###############################\r\n");

                    CNakedProtocolReqOptionOrderField orderInsertReq = {};

                    orderInsertReq.Ver = FUTU_EFVI_REQUET::PACK_VER;
                    orderInsertReq.IsSell = 0;   //买、卖
                    orderInsertReq.OffsetFlag = FUTU_EFVI_REQUET::EnumOffsetFlag::OF_Open;   //开仓、平仓、平今
                    orderInsertReq.IsMarket = 0; //市价、限价
                    //orderInsertReq.IsFok = true;   //FOK
                    //orderInsertReq.IsFak = true;   //FAK
                    orderInsertReq.SeatIndex = 0;
                    orderInsertReq.OrderVolume = m_DemoConfigParam.OrderVolume;
                    orderInsertReq.OrderPrice = m_DemoConfigParam.OrderPrice;
                    orderInsertReq.OrderRef = ++m_cur_order_ref;

                    if (m_DemoConfigParam.ExchangeID[1] == '1')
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
                    orderInsertReq.FuncType = FUTU_EFVI_REQUET::EnumFuncType::FT_OptPreHeatOrder;
                    orderInsertReq.Token = m_efviConnectInfo.Token;
                    strncpy(orderInsertReq.InstrumentID, m_DemoConfigParam.InstrumentID, sizeof(orderInsertReq.InstrumentID) - 1);

                    int32_t iRet = m_lpUserApi->ReqPreHeatOptionOrderInsert(&orderInsertReq);
                    if (iRet != SDK_OK)
                    {
                        printf("ReqPreHeatOrderInsert Error:%s\n", m_lpUserApi->GetApiErrorMsg(iRet));
                    }
                    printf("###############################EfviOptionOrderPreHeat Send End###############################\r\n");
                    break;
                }

                case 20:
                {
                    printf("###############################EfviOptionOrderInsert Send Begin###############################\r\n");
                    int32_t iRet = EfviOptionOrderInsert();
                    if (iRet != SDK_OK)
                    {
                        printf("EfviOptionOrderInsert Error:%s\n",m_lpUserApi->GetApiErrorMsg(iRet));
                    }
                    printf("###############################EfviOptionOrderInsert Send End###############################\r\n");
                    break;
                }

                case 21:
                {
                    printf("###############################ReqQryOrderVolume Send Begin###############################\r\n");
                    CHSReqQryOrderVolumeField stHSReqQryOrderVolume{};
                    strncpy(stHSReqQryOrderVolume.ExchangeID,m_DemoConfigParam.ExchangeID, sizeof(stHSReqQryOrderVolume.ExchangeID) - 1);
                    strncpy(stHSReqQryOrderVolume.InstrumentID,m_DemoConfigParam.InstrumentID,sizeof(stHSReqQryOrderVolume.InstrumentID) -1);
                    int32_t iRet = m_lpUserApi->ReqQryOrderVolume(&stHSReqQryOrderVolume, this->m_iRequestId++);
                    if (iRet != SDK_OK)
                    {
                        printf("ReqQryOrderVolume Error:%s\n",m_lpUserApi->GetApiErrorMsg(iRet));
                    }
                    printf("###############################ReqQryOrderVolume Send End###############################\r\n");
                    break;
                }

                case 22:
                {
                    printf("###############################ReqQuoteInsert Send Begin###############################\r\n");
                    CHSReqQuoteInsertField req{};
                    strncpy(req.ExchangeID, m_DemoConfigParam.ExchangeID, sizeof(req.ExchangeID) - 1);
                    strncpy(req.InstrumentID, m_DemoConfigParam.InstrumentID, sizeof(req.InstrumentID) - 1);
                    req.BidOffsetFlag = m_DemoConfigParam.OffsetFlag;
                    req.BidHedgeType = m_DemoConfigParam.HedgeType;
                    req.BidOrderPrice = m_DemoConfigParam.OrderPrice;
                    req.BidOrderVolume = m_DemoConfigParam.OrderVolume;
                    req.AskOffsetFlag = m_DemoConfigParam.OffsetFlag;
                    req.AskHedgeType = m_DemoConfigParam.HedgeType;
                    req.AskOrderPrice = m_DemoConfigParam.OrderPrice + 10;
                    req.AskOrderVolume = m_DemoConfigParam.OrderVolume;
                    req.OrderCommand = m_DemoConfigParam.OrderCommand;
                    req.SeatIndex = m_DemoConfigParam.SeatIndex;
                    m_cur_order_ref++;
                    size_t iStrLen = 0;
                    (void)ParseIntRightEx(m_cur_order_ref, req.QuoteRef, iStrLen);
                    int iRet = m_lpUserApi->ReqQuoteInsert(&req, this->m_iRequestId++);
                    if (iRet != SDK_OK)
                    {
                        printf("ReqQuoteInsert Error:%s\n",m_lpUserApi->GetApiErrorMsg(iRet));
                    }               
                    printf("###############################ReqQuoteInsert Send End###############################\r\n");
                    break;
                }

                case 23:
                {
                    printf("###############################ReqQuoteAction Send Begin###############################\r\n");
                    CHSReqQuoteActionField req{};
                    char szTemp[260] = {};
                    printf("Please input ExchangeID (If you want to pass empty, just press [Enter]):");
                    cin.clear();
                    cin.ignore();
                    cin.get(szTemp,260,'\n');
                    if (szTemp[0] == 10)
                        strncpy(req.ExchangeID,"", sizeof(req.ExchangeID) - 1);
                    else
                        strncpy(req.ExchangeID,szTemp,sizeof(req.ExchangeID) - 1);
                    printf("Please input QuoteSysID (If you want to pass empty, just press [Enter]):");
                    cin.clear();
                    cin.ignore();
                    cin.get(szTemp,260,'\n');
                    if (szTemp[0] == 10)
                        strncpy(req.QuoteSysID,"", sizeof(req.QuoteSysID) - 1);
                    else
                        strncpy(req.QuoteSysID,szTemp,sizeof(req.QuoteSysID) - 1);

                    int iRet = m_lpUserApi->ReqQuoteAction(&req,this->m_iRequestId++);
                    if (iRet != SDK_OK)
                    {
                        printf("ReqQuoteAction Error:%s\n",m_lpUserApi->GetApiErrorMsg(iRet));
                    }
                    printf("###############################ReqQuoteAction Send End###############################\r\n");
                    break;
                }

                default:
                {
                    break;
                }  
               
            }
        }
        return;
}
void CMyNanoTradeSpi::_DealTimeStamp(const CHSOrderField& refOrderField)
{
     //已报状态下，记录下时间戳
    if (this->m_DemoConfigParam.OrderTimeStampOrderStatus == refOrderField.OrderStatus)
    {
        //当前收到的回报计数+1
        g_CurRecvCount++;
        int32_t icur_order_ref = atoi(refOrderField.OrderRef);

        //记录收到交易所回报的时间戳
        uint32_t iCurOrderCountLoop = static_cast<uint32_t>(icur_order_ref - m_begin_order_ref - 1);
        if ((iCurOrderCountLoop >= 0) && (iCurOrderCountLoop < g_MaxTimeStampCount))
        {
            g_TimeStamp[iCurOrderCountLoop].TimeStampEnd = std::chrono::steady_clock::now().time_since_epoch().count();
            g_TimeStamp[iCurOrderCountLoop].SeatIndex    = refOrderField.SeatIndex;
            g_TimeStamp[iCurOrderCountLoop].SessionID    = refOrderField.SessionID;
            memcpy(g_TimeStamp[iCurOrderCountLoop].OrderSysID, refOrderField.OrderSysID, sizeof(g_TimeStamp[iCurOrderCountLoop].OrderSysID));
            memcpy(g_TimeStamp[iCurOrderCountLoop].AccountID, refOrderField.AccountID, sizeof(g_TimeStamp[iCurOrderCountLoop].AccountID));
            memcpy(g_TimeStamp[iCurOrderCountLoop].OrderRef, refOrderField.OrderRef, sizeof(g_TimeStamp[iCurOrderCountLoop].OrderRef));
        }
        else
        {
            std::cout<<"OnRtnOrder Error:"<<refOrderField.OrderRef<<endl;
        }

        //如果收到最后一笔，这里开始写全链路统计时延
        if(m_DemoConfigParam.SeatNum * g_OrderInsertCount == g_CurRecvCount) 
        {
            _WriteTimeStamp();
        }
    }
}

void CMyNanoTradeSpi::_WriteTimeStamp()
{
    cout<<"***********************_WriteTimeStamp Begin*********************"<<endl;
    char TimeStampTmp[64] = {0};
    size_t iStrLen = 0;
    (void)ParseIntRightEx(std::chrono::steady_clock::now().time_since_epoch().count()/1000*1000, TimeStampTmp, iStrLen);     
    std::string TimeStampName;
    TimeStampName.append(TimeStampTmp).append("_").append(g_TimeStampFile);

    FILE *lpTimeStamp = fopen(TimeStampName.data(), "wb");
    if (nullptr == lpTimeStamp)
    {
        printf("Open TimeStampFile Error:%s\r\n",TimeStampName.data());
        return;
    }

    if (g_CurRecvCount > g_MaxTimeStampCount)
    {
        cout<<"***********************_WriteTimeStamp Error*********************"<<endl;
        return;
    }

    //表头
    fprintf(lpTimeStamp, "AccountID,OrderSysID,SeatIndex,SessionID,OrderRef,TimeStampBegin(ns),TimeStampEnd(ns),TimeStamp(ns)\n");
    for(uint32_t iLoop = 0; iLoop < g_CurRecvCount; iLoop++)
    {
        fprintf(lpTimeStamp, "%s,%s,%d,%d,%s,%ld,%ld,%ld\n", 
                g_TimeStamp[iLoop].AccountID, 
                g_TimeStamp[iLoop].OrderSysID,  
                g_TimeStamp[iLoop].SeatIndex, 
                g_TimeStamp[iLoop].SessionID,
                g_TimeStamp[iLoop].OrderRef,
                g_TimeStamp[iLoop].TimeStampBegin,
                g_TimeStamp[iLoop].TimeStampEnd,
                g_TimeStamp[iLoop].TimeStampEnd - g_TimeStamp[iLoop].TimeStampBegin);
        
        //这里统一下每个席位的数据
        if (g_TimeStamp[iLoop].SeatIndex <= g_MaxSeatNum)
        {
             g_TimeStampSeatIndex[g_TimeStamp[iLoop].SeatIndex - 1] += g_TimeStamp[iLoop].TimeStampEnd - g_TimeStamp[iLoop].TimeStampBegin;
        }
        else
        {
            cout<<"***********************SeatIndex TimeStamp Error*********************"<<endl;    
        }
       
    }
    fclose(lpTimeStamp);
    lpTimeStamp = nullptr;
    cout<<"***********************_WriteTimeStamp End*********************"<<endl;

    cout<<"***********************SeatIndex TimeStamp Begin*********************"<<endl;
    for(uint32_t iLoop = 0; iLoop < g_MaxSeatNum; iLoop++)
    {
        if (0 == g_CurRecvCount)
        {
            cout<<"***********************SeatIndex TimeStamp Error*********************"<<endl;  
            break;
        }

        if(0 != g_TimeStampSeatIndex[iLoop])
        {
            cout<<"SeatIndex:"<<iLoop + 1 <<" "<<"TimeStamp:"<<g_TimeStampSeatIndex[iLoop]/g_CurRecvCount<<endl;
        }
    }
    cout<<"***********************SeatIndex TimeStamp End*********************"<<endl;
}

void CMyNanoTradeSpi::_InitOrderInsertStruct()
{
    strncpy(m_stHSReqOrderInsert.ExchangeID, m_DemoConfigParam.ExchangeID, sizeof(m_stHSReqOrderInsert.ExchangeID) - 1);
    strncpy(m_stHSReqOrderInsert.InstrumentID, m_DemoConfigParam.InstrumentID, sizeof(m_stHSReqOrderInsert.InstrumentID) - 1);

    //登录应答返回MaxOrderRef，后续按照每次+1的方式下单
    m_cur_order_ref++;
    size_t iStrLen = 0;
    //这里支持委托引用范围：0-99999999，后台必须按照连续递增的规则
    (void)ParseIntRightEx(m_cur_order_ref, m_stHSReqOrderInsert.OrderRef, iStrLen);                            
    m_stHSReqOrderInsert.Direction = m_DemoConfigParam.Direction;
    m_stHSReqOrderInsert.OffsetFlag = m_DemoConfigParam.OffsetFlag;
    m_stHSReqOrderInsert.HedgeType = m_DemoConfigParam.HedgeType;
    m_stHSReqOrderInsert.OrderPrice = m_DemoConfigParam.OrderPrice;
    m_stHSReqOrderInsert.OrderVolume = m_DemoConfigParam.OrderVolume;
    m_stHSReqOrderInsert.OrderCommand = m_DemoConfigParam.OrderCommand;
    m_stHSReqOrderInsert.MinVolume = 0;
    //SeatIndex:0 后台选优申报   其他：指定席位申报
    //席位索引用ReqQrySeatID查询，从OnRspQrySeatID中获取，这里SeatIndex和OnRtnTrade，OnRtnOrder的SeatIndex对应
    m_stHSReqOrderInsert.SeatIndex = m_DemoConfigParam.SeatIndex;

    return;
}

void CMyNanoTradeSpi::InitDemoConfigParam(CConfigFile& configFile)
{

    //置位登录成功标志
    m_bIsLoginSuccess = false;

    //登录相关参数
    strncpy(m_DemoConfigParam.IPAddress, configFile.GetString(APP_NAME, "FensAddress", "sfens://127.0.0.1:8000"), sizeof(m_DemoConfigParam.IPAddress) -1 );
    strncpy(m_DemoConfigParam.AccountID, configFile.GetString(APP_NAME, "AccountID", "123456789"), sizeof(m_DemoConfigParam.AccountID) -1);
    strncpy(m_DemoConfigParam.Password, configFile.GetString(APP_NAME, "Password", "123456"), sizeof(m_DemoConfigParam.Password) -1);
    strncpy(m_DemoConfigParam.AppID, configFile.GetString(APP_NAME, "AppID", "hundsun"), sizeof(m_DemoConfigParam.AppID) -1);
    strncpy(m_DemoConfigParam.AuthCode, configFile.GetString(APP_NAME, "AuthCode", "hundsun"), sizeof(m_DemoConfigParam.AuthCode) -1);
    m_DemoConfigParam.SessionID = (uint8_t)(configFile.GetInt(APP_NAME, "SessionID", 8));
    
    //下单相关参数
    strncpy(m_DemoConfigParam.ExchangeID, configFile.GetString(APP_NAME, "ExchangeID", "F3"), sizeof(m_DemoConfigParam.ExchangeID) -1);
    strncpy(m_DemoConfigParam.InstrumentID, configFile.GetString(APP_NAME, "InstrumentID", "rb2210"), sizeof(m_DemoConfigParam.InstrumentID) -1);
    m_DemoConfigParam.Direction = configFile.GetChar(APP_NAME, "Direction", HS_DC_Buy);
    m_DemoConfigParam.OffsetFlag = configFile.GetChar(APP_NAME, "OffsetFlag", HS_OF_Open) ;
    m_DemoConfigParam.HedgeType = configFile.GetChar(APP_NAME, "HedgeType", HS_HT_Speculation);
    m_DemoConfigParam.OrderTimeStampOrderStatus = configFile.GetChar(APP_NAME, "OrderTimeStampOrderStatus", HS_OS_Canceled);
    m_DemoConfigParam.OrderPrice = configFile.GetDouble(APP_NAME, "OrderPrice", 0.00);
    m_DemoConfigParam.OrderVolume = configFile.GetInt(APP_NAME, "OrderVolume", 0);
    m_DemoConfigParam.OrderCommand = configFile.GetInt(APP_NAME, "OrderCommand", HS_CT_Limit);
    m_DemoConfigParam.OrderTimeStamp = (configFile.GetInt(APP_NAME, "OrderTimeStamp", 0) == 0) ? false : true;
    m_DemoConfigParam.SeatIndex = configFile.GetInt(APP_NAME, "SeatIndex", 0);
    m_DemoConfigParam.SeatNum = configFile.GetInt(APP_NAME, "SeatNum", 1);
    m_DemoConfigParam.CpuID = configFile.GetInt(APP_NAME, "CPUID", -1);

    strncpy(m_DemoConfigParam.szDevName, configFile.GetString(APP_NAME, "DevName", "p1p1"), sizeof(m_DemoConfigParam.szDevName) - 1);
    strncpy(m_DemoConfigParam.EFVILocalIPAddress, configFile.GetString(APP_NAME, "LocalIP", "127.0.0.1"), sizeof(m_DemoConfigParam.EFVILocalIPAddress) - 1);
    m_DemoConfigParam.EFVILocalPort = configFile.GetInt(APP_NAME, "LocalPort", 8001);

    if (m_DemoConfigParam.SeatNum > g_MaxSeatNum)
    {
        m_DemoConfigParam.SeatNum =  g_MaxSeatNum;   
    }

    strncpy(m_DemoConfigParam.szConfigFile, configFile.GetString(APP_NAME, "ConfigFile", "HsApiConfig.ini"), sizeof(m_DemoConfigParam.szConfigFile) -1);

    std::cout<<"###################################ConfigParam Begin##########################################"<<std::endl;
    std::cout<<"IPAddress:"<<m_DemoConfigParam.IPAddress<<std::endl;
    std::cout<<"AccountID:"<<m_DemoConfigParam.AccountID<<std::endl;
    std::cout<<"Password:"<<m_DemoConfigParam.Password<<std::endl;
    std::cout<<"AppID:"<<m_DemoConfigParam.AppID<<std::endl;
    std::cout<<"AuthCode:"<<m_DemoConfigParam.AuthCode<<std::endl;
    std::cout<<"SessionID:"<<(int32_t)m_DemoConfigParam.SessionID<<std::endl;

    std::cout<<"ExchangeID:"<<m_DemoConfigParam.ExchangeID<<std::endl;
    std::cout<<"InstrumentID:"<<m_DemoConfigParam.InstrumentID<<std::endl;
    std::cout<<"Direction:"<<m_DemoConfigParam.Direction<<std::endl;
    std::cout<<"OffsetFlag:"<<m_DemoConfigParam.OffsetFlag<<std::endl;
    std::cout<<"HedgeType:"<<m_DemoConfigParam.HedgeType<<std::endl;
    std::cout<<"OrderPrice:"<<m_DemoConfigParam.OrderPrice<<std::endl;
    std::cout<<"OrderVolume:"<<m_DemoConfigParam.OrderVolume<<std::endl;
    std::cout<<"OrderCommand:"<<m_DemoConfigParam.OrderCommand<<std::endl;
    std::cout<<"OrderTimeStamp:"<<m_DemoConfigParam.OrderTimeStamp<<std::endl;
    std::cout<<"OrderTimeStampOrderStatus:"<<m_DemoConfigParam.OrderTimeStampOrderStatus<<std::endl;
    std::cout<<"SeatIndex:"<<m_DemoConfigParam.SeatIndex<<std::endl;
    std::cout<<"SeatNum:"<<m_DemoConfigParam.SeatNum<<std::endl;
    std::cout<<"CpuID:"<<m_DemoConfigParam.CpuID<<std::endl;
    std::cout<<"ConfigFile:"<<m_DemoConfigParam.szConfigFile<<std::endl;
    std::cout<<"##################################ConfigParam End###########################################"<<std::endl;
}

void CMyNanoTradeSpi::_ShowHelpInfo()
{
    cout<<"[1]OrderInsert(TimeStamp)                  "<<endl;
    cout<<"[2]OrderInsert                             "<<endl;
    cout<<"[3]OrderAction(ExchangeID+OrderSysID)      "<<endl;
    cout<<"[4]OrderAction(Session+OrderRef)           "<<endl;
    cout<<"[5]QryPosition                             "<<endl;
    cout<<"[6]QryTradingAccount                       "<<endl;
    cout<<"[7]QryOrder                                "<<endl;
    cout<<"[8]QryTrade                                "<<endl;
    cout<<"[9]QryInstrument                           "<<endl;
    cout<<"[10]QrySeatID                              "<<endl;
    cout<<"[11]QryDepthMarketData                     "<<endl;
    cout<<"[12]ReqAdvanceOrderInsert                  "<<endl;
    cout<<"[13]EfviOrderInsert                        "<<endl;
    cout<<"[14]EfviOrderAction                        "<<endl;
    cout<<"[15]EfviOrderActionEx                      "<<endl;
    cout<<"[16]ReqAuthenticate                        "<<endl;
    cout<<"[17]ReqPreHeatOrderInsert                  "<<endl;
    cout<<"[18]SetOrderPreHeat                        "<<endl;
	cout<<"[19]ReqPreHeatOptionOrderInsert            "<<endl;
    cout<<"[20]EfviOptionOrderInsert                  "<<endl;
    cout<<"[21]QryOrderVolume                         "<<endl;
    cout<<"[22]ReqQuoteInsert                         "<<endl;
    cout<<"[23]ReqQuoteAction                         "<<endl;
    cout<<"[100]Show HelpInfo                         "<<endl;

    return;
}