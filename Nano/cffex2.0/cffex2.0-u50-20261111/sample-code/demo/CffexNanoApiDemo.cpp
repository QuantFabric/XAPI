#include "NanoCffexMdApi.h"
#include <cstdio>
#include <cstdlib>
#include <time.h>
#include <thread>
#include <fstream>
#include <arpa/inet.h>
#include <iomanip> 
#include <cmath>
#include <cstring>
#include <vector>
#include <exception>
#include <new>

class CNanoCffexMdSpiImpl : public CNanoCffexMdSpi
{
public:
    CNanoCffexMdSpiImpl(int32_t instanceIndex);
    ~CNanoCffexMdSpiImpl();
public:
    virtual void OnNanoCffexMd(const NanoCffexMdType& refSNanoCffexMd);
private:
    int32_t _CreateShowFile();
private:
    std::ofstream           m_fileStream;       //行情落地文件流对象
    int32_t                 m_instanceIndex = 0;
};


void NanoCffexFunc(int32_t instanceIndex)
{
    printf("NanoCffexFunc:  %d......start\n", instanceIndex);
    CNanoCffexMdSpiImpl mdSpi(instanceIndex);

    CNanoCffexMdApi* lpNanoCffexMdApi = nullptr;
    try
    {
        lpNanoCffexMdApi = &CNanoCffexMdApi::CreateNanoCffexMdApi();
    }
    catch (const std::bad_alloc&)
    {
        printf("NanoCffexFunc: %d CreateNanoCffexMdApi failed, out of memory\n", instanceIndex);
        return;
    }
    CNanoCffexMdApi& refNanoCffexMdApi = *lpNanoCffexMdApi;
    struct ApiDestroyGuard
    {
        CNanoCffexMdApi& refApi;
        ~ApiDestroyGuard()
        {
            CNanoCffexMdApi::DestroyNanoCffexMdApi(refApi);
        }
    } apiDestroyGuard{refNanoCffexMdApi};

    char szBuf[32] = {};
    sprintf(szBuf, "config_%d.ini", instanceIndex);

    try
    {
        //阻塞示例
        #if 0
        {
            printf("NanoCffexFunc: %d 阻塞模式\n", instanceIndex);
            refNanoCffexMdApi.NanoRecvStart(mdSpi, szBuf);
        }
        #endif

        //非阻塞示例
        #if 1
        {
            printf("NanoCffexFunc: %d 非阻塞模式\n", instanceIndex);
            if (0 != refNanoCffexMdApi.NanoStart(mdSpi, szBuf))
            {
                printf("NanoCffexFunc: %d NanoStart failed\n", instanceIndex);
                return;
            }
            
            int32_t nRet = -1;
            while (-1 != (nRet = refNanoCffexMdApi.NanoRecv()))
            {
                if (0 == nRet)
                {
                    //printf("NanoCffexFunc: none dma data\n");
                }
                else if (1 == nRet)
                {
                    //printf("NanoCffexFunc: have dma data\n");
                }
            }
        
        }
        #endif
    }
    catch (const std::exception& e)
    {
        printf("NanoCffexFunc: %d exception: %s\n", instanceIndex, e.what());
    }
    catch (...)
    {
        printf("NanoCffexFunc: %d unknown exception\n", instanceIndex);
    }

    printf("NanoCffexFunc: %d......end\n", instanceIndex);
}

int32_t main(int32_t argc, char** argv)
{
    if (argc < 2)
    {
        printf("Usage: %s config.ini\n", argv[0]);
        return -1;
    }

    int32_t InstanceCount = atoi(argv[1]);
    if ((InstanceCount < 1) || (InstanceCount > 16))
    {
        //Count ∈ [1~16]
        printf("Usage: %s Count ∈ [1~16]\n", argv[0]);
        return -1;
    }

    std::vector<std::thread> threads;
    threads.reserve(static_cast<size_t>(InstanceCount));

    try
    {
        for (int32_t index = 0; index < InstanceCount; ++index)
        {
            threads.emplace_back(NanoCffexFunc, index);
        }
    }
    catch (const std::exception& e)
    {
        for (auto& t : threads)
        {
            if (t.joinable())
            {
                t.join();
            }
        }
        printf("create thread failed, %s (started %zu/%d)\n", e.what(), threads.size(), InstanceCount);
        return -2;
    }

    for (auto& t : threads)
    {
        t.join();
    }

    return 0;
}


const char* get_update_time(const int64_t src_time)
{
    // C++11 线程局部变量，每个线程独占一份拷贝
    thread_local char sz_time[9] = {0};

    if (src_time >= 0 && src_time <= 0x1517F) {
        snprintf(sz_time, sizeof(sz_time), "%02d:%02d:%02d",
                 src_time / 3600,
                 (src_time % 3600) / 60,
                 src_time % 60);
        return sz_time;
    } else {
        sz_time[0] = '\0';
        return sz_time;
    }
}

CNanoCffexMdSpiImpl::CNanoCffexMdSpiImpl(int32_t instanceIndex)
    : m_instanceIndex(instanceIndex)
{
    _CreateShowFile();
    //_CreateShowFile_test();
}

CNanoCffexMdSpiImpl::~CNanoCffexMdSpiImpl()
{
    if (m_fileStream.is_open())
    {
        m_fileStream.flush();
        m_fileStream.close();
    }
}

void CNanoCffexMdSpiImpl::OnNanoCffexMd(const NanoCffexMdType& refSNanoCffexMd)
{
    m_fileStream << refSNanoCffexMd.inst_no                << ",";
    m_fileStream << refSNanoCffexMd.trading_day            << ",";
    m_fileStream << refSNanoCffexMd.instrument_id          << ",";
    m_fileStream << get_update_time(refSNanoCffexMd.UpdateTime)<< ",";
    m_fileStream << refSNanoCffexMd.update_msec            << ",";
    m_fileStream << refSNanoCffexMd.volume                 << ",";
    m_fileStream << refSNanoCffexMd.last_price             << ",";
    //m_fileStream << refSNanoCffexMd.turn_over              << ",";
    m_fileStream << std::fixed << std::setprecision(3) <<refSNanoCffexMd.turn_over            << ",";
    m_fileStream << refSNanoCffexMd.open_interest          << ",";
    m_fileStream << refSNanoCffexMd.bid1_volume            << ",";
    m_fileStream << refSNanoCffexMd.ask1_volume            << ",";
    m_fileStream << refSNanoCffexMd.bid2_volume            << ",";
    m_fileStream << refSNanoCffexMd.ask2_volume            << ",";
    m_fileStream << refSNanoCffexMd.bid3_volume            << ",";
    m_fileStream << refSNanoCffexMd.ask3_volume            << ",";
    m_fileStream << refSNanoCffexMd.bid4_volume            << ",";
    m_fileStream << refSNanoCffexMd.ask4_volume            << ",";
    m_fileStream << refSNanoCffexMd.bid5_volume            << ",";
    m_fileStream << refSNanoCffexMd.ask5_volume            << ",";
    m_fileStream << refSNanoCffexMd.bid1_price             << ",";
    m_fileStream << refSNanoCffexMd.ask1_price             << ",";
    m_fileStream << refSNanoCffexMd.bid2_price             << ",";
    m_fileStream << refSNanoCffexMd.ask2_price             << ",";
    m_fileStream << refSNanoCffexMd.bid3_price             << ",";
    m_fileStream << refSNanoCffexMd.ask3_price             << ",";
    m_fileStream << refSNanoCffexMd.bid4_price             << ",";
    m_fileStream << refSNanoCffexMd.ask4_price             << ",";
    m_fileStream << refSNanoCffexMd.bid5_price             << ",";
    m_fileStream << refSNanoCffexMd.ask5_price             << ",";
    m_fileStream << refSNanoCffexMd.high_price             << ",";
    m_fileStream << refSNanoCffexMd.low_price              << ",";
    m_fileStream << refSNanoCffexMd.open_price             << ",";
    m_fileStream << refSNanoCffexMd.close_price            << ",";
    m_fileStream << refSNanoCffexMd.upper_limit_price      << ",";
    m_fileStream << refSNanoCffexMd.lower_limit_price      << ",";
    m_fileStream << refSNanoCffexMd.settlement_price       << ",";
    m_fileStream << refSNanoCffexMd.curr_delta             << ",";
    m_fileStream << refSNanoCffexMd.trust_flag <<std::endl;
}

int32_t CNanoCffexMdSpiImpl::_CreateShowFile()
{
    char file_name[256] = {};
    time_t time_now = {};
    time(&time_now);
    struct tm tm_buf = {};
    struct tm *tm_now = localtime_r(&time_now, &tm_buf);
    if (nullptr == tm_now)
    {
        printf("localtime_r failed in _CreateShowFile\n");
        return -1;
    }

    sprintf(file_name, "nano_u50_channel%d_%04d%02d%02d_%02d%02d%02d.csv", m_instanceIndex, tm_now->tm_year + 1900, tm_now->tm_mon + 1, tm_now->tm_mday, tm_now->tm_hour, tm_now->tm_min, tm_now->tm_sec);
    m_fileStream.open(file_name);
    // m_fileStream.precision(6);
    m_fileStream.setf(std::ios::uppercase|std::ios::scientific);
    m_fileStream << "Inst_no,Trading_day,InstrumentID,UpdateTime,UpdateMillisec,Volume,LastPrice,Turnover,OpenInterest,BidVolume1,AskVolume1,BidVolume2,AskVolume2,BidVolume3,AskVolume3,BidVolume4,AskVolume4,BidVolume5,AskVolume5,BidPrice1,AskPrice1,BidPrice2,AskPrice2,BidPrice3,AskPrice3,BidPrice4,AskPrice4,BidPrice5,AskPrice5,HighestPrice,LowestPrice,OpenPrice,ClosePrice,UpperLimitPrice,LowerLimitPrice,SettlementPrice,CurrDelta,Trust_flag" << std::endl;
    return 0;
}
