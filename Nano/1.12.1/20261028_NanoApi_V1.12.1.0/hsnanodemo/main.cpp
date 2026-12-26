#include <iostream>
#include <map>
#include <chrono>
#include "trade.h"
int main()
{
    int iRet = 0;

    cout<<"The version of the transaction interface:"<<GetTradeApiVersion()<<endl;
    //读取demo相关参数（登录参数，下单参数）
    CConfigFile configFile;
    iRet = configFile.Load("hsfastdemo.conf");
    if (0 != iRet)
    {
        std::cout<<"Load hsfastdemo.conf Error"<<endl;
        exit(iRet);    
    }

    //创建API对象，传入日志路径
    CHSExtendTradeApi* lpTradeApi = dynamic_cast<CHSExtendTradeApi*>(NewTradeApi("./log/"));
    //如果使用配置文件，可按下面方式调用
    // char APIConfigFileName[256]{};
    // strncpy(APIConfigFileName, configFile.GetString("hsfastdemo", "ConfigFile", "HsApiConfig.ini"), sizeof(APIConfigFileName) -1);
    // CHSExtendTradeApi* lpTradeApi = dynamic_cast<CHSExtendTradeApi*>(NewTradeApi("./log/", APIConfigFileName));
    if (nullptr == lpTradeApi)
    {
        printf("NewTradeApi Error\n");
        exit(-1);    
    }

    //创建SPI对象并注册到API
    CMyNanoTradeSpi* lpTradeSpi = new(std::nothrow) CMyNanoTradeSpi(lpTradeApi);
    if (nullptr == lpTradeSpi)
    {
        printf("NEW CMyNanoTradeSpi Error\n");
        exit(-1);        
    }
    lpTradeSpi->InitDemoConfigParam(configFile);
    
    //注册spi
    lpTradeApi->RegisterSpi(lpTradeSpi);
    
    //注册极速交易系统的fens地址
    //连接极速系统时地址前缀为sfens://
    //这里必须判断RegisterFensServer的返回值
    iRet = lpTradeApi->RegisterFensServer(lpTradeSpi->GetDemoConfigParam().IPAddress, lpTradeSpi->GetDemoConfigParam().AccountID);
    if(iRet != 0) 
    {
        printf("RegisterFensServer Error:%s\n", lpTradeApi->GetApiErrorMsg(iRet));
        exit(-2);
    }

    //////////////////////////////////////////////////////////////////////////////////////
    /////////// 以下函数（BindSessionID/SetParams/SetEFVIParams/SetFPGAParams）////////////
    /////////// 可选择直接调用函数，也可选择在API配置文件中设置，设置后无需调用函数 ////////////
    //////////////////////////////////////////////////////////////////////////////////////

    //绑定用户指定的会话，会话1-12：主推按照会话主推，会话13-16：主推按照账号主推
    iRet = lpTradeApi->BindSessionID(lpTradeSpi->GetDemoConfigParam().SessionID);
    if(iRet != 0) 
    {
        printf("BindSessionID Error:%s\n", lpTradeApi->GetApiErrorMsg(iRet));
        exit(-3);
    }

    //设置额外参数，在Init接口前调用；默认非忙等模式，指定CPU编号
    lpTradeApi->SetParams(false, lpTradeSpi->GetDemoConfigParam().CpuID);

    //设置EFVI连接参数用于后续EFVI裸协议报单，在Init接口前调用（后续只使用普通UDP裸协议时无需调用本接口）
    lpTradeApi->SetEFVIParams(lpTradeSpi->GetDemoConfigParam().szDevName, 
                              lpTradeSpi->GetDemoConfigParam().EFVILocalIPAddress, 
                              static_cast<uint16_t>(lpTradeSpi->GetDemoConfigParam().EFVILocalPort));

    //FPGA回报加速设置
    lpTradeApi->SetFPGAParams(false, false);
    
    //////////////////////////////////////////////////////////////////////////////////////
    ///////////                        初始化，连接                            ////////////
    //////////////////////////////////////////////////////////////////////////////////////

    //传入HSStruct.h中的API_STRUCT_CHECK_VERSION用于头文件版本校验
    CHSInitConfigField initCfg = {};
    initCfg.APICheckVersion = API_STRUCT_CHECK_VERSION;

    //初始化会发起连接，连接成功会收到OnFrontConnected回调，否则请检查连接地址和网络
    //这里必须判断Init的返回值
    iRet = lpTradeApi->Init(&initCfg);
    if (iRet != 0) 
    {
        printf("Init Error:%s\n", lpTradeApi->GetApiErrorMsg(iRet));
        lpTradeApi->ReleaseApi();
        exit(-4);
    }

    //判断登录成功标志，判断10次没有登录成功，程序直接退出
    int32_t iJudgeLogininCount = 0;
    while(1)
    {
        iJudgeLogininCount++;
        if (iJudgeLogininCount >= 10)
        {
            printf("Login Error, Please Check FensAddress AccountID Password AppID AuthCode is correct\n");
            lpTradeApi->ReleaseApi();
            exit(-5);
        }
        if (true == lpTradeSpi->GetLoginSuccessFlag())
        {
            lpTradeSpi->DealBusiness();
        }

        //等待500ms
        MySleep(500*1000*1000);
    }

    //阻塞主线程
    lpTradeApi->Join();

    return 0;
}
