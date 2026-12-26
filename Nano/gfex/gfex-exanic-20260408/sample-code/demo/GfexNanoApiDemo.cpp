#include "NanoGfexMdApi.h"
#include <cstdio>
#include <cstdlib>
#include <time.h>
#include <thread>
#include <fstream>
#include <iostream>
#include <iomanip>

class CNanoGfexMdSpiImpl : public CNanoGfexMdSpi
{
public:
    CNanoGfexMdSpiImpl();
    ~CNanoGfexMdSpiImpl();
public:
    //五档行情回调接口
    virtual void OnNanoGfexL2Md(const NanoGfexL2MdType& refNanoGfexL2Md);

private:
    int32_t _CreateShowFile();

private:
    std::ofstream           m_fileLevel2Stream;       //五档落地文件流对象
};

int NanoGfexFunc()
{
    char filename[32] = "config.ini";

    //定义api
    CNanoGfexMdApi& refMdToAppApi = CNanoGfexMdApi::CreateNanoGfexMdApi();

    //定义spi
    CNanoGfexMdSpiImpl mdSpi = {};

    //api的初始化
    int iRet = 0;
    iRet = refMdToAppApi.NanoRecvStart(mdSpi, filename);
    if (iRet != 0)
    {
        printf("IMdToAppApi NanoStart is fail, [%d]. \n", iRet);
        return iRet;
    }

    CNanoGfexMdApi::DestroyNanoGfexMdApi(refMdToAppApi);
    return 0;
}

int32_t main(int32_t argc, char** argv)
{
    std::thread thread = std::thread(NanoGfexFunc);
    thread.join();

    return 0;
}

CNanoGfexMdSpiImpl::CNanoGfexMdSpiImpl()
{
    _CreateShowFile();
}

CNanoGfexMdSpiImpl::~CNanoGfexMdSpiImpl()
{
    if (m_fileLevel2Stream.is_open())
    {
        m_fileLevel2Stream.flush();
        m_fileLevel2Stream.close();
    }
}

int32_t CNanoGfexMdSpiImpl::_CreateShowFile()
{
    char file_name[256] = {};
    time_t time_now = {};
    time(&time_now);
    struct tm *tm_now = localtime(&time_now);

    //五档落地文件
    {
        sprintf(file_name, "nano_x10_level2_%04d%02d%02d_%02d%02d%02d.csv", tm_now->tm_year + 1900, tm_now->tm_mon + 1, tm_now->tm_mday, tm_now->tm_hour, tm_now->tm_min, tm_now->tm_sec);
        m_fileLevel2Stream.open(file_name);
        m_fileLevel2Stream.precision(6);
        m_fileLevel2Stream.setf(std::ios::uppercase|std::ios::scientific);
    }

    return 0;
}

void CNanoGfexMdSpiImpl::OnNanoGfexL2Md(const NanoGfexL2MdType& refNanoGfexL2Md)
{
    m_fileLevel2Stream << "OnNanoGfexL2Md" << ",";
    m_fileLevel2Stream << "contract_name=" <<        refNanoGfexL2Md.contract_name          << ",";
    m_fileLevel2Stream << "last_price="  <<          refNanoGfexL2Md.last_price           << ",";
    m_fileLevel2Stream << "last_match_qty=" <<       refNanoGfexL2Md.last_match_qty       << ",";
    m_fileLevel2Stream << "match_total_qty=" <<      refNanoGfexL2Md.match_total_qty      << ",";
    m_fileLevel2Stream << "turn_over=" <<            refNanoGfexL2Md.turn_over            << ",";
    m_fileLevel2Stream << "open_interest=" <<        refNanoGfexL2Md.open_interest        << ",";
    m_fileLevel2Stream << "open_interest_change=" << refNanoGfexL2Md.open_interest_change << ",";
    m_fileLevel2Stream << "gen_time=" <<             refNanoGfexL2Md.gen_time             << ",";
    m_fileLevel2Stream << "bid1_px=" <<              refNanoGfexL2Md.bid1_px              << ",";
    m_fileLevel2Stream << "bid1_vol=" <<             refNanoGfexL2Md.bid1_vol              << ",";
    m_fileLevel2Stream << "bid2_px=" <<              refNanoGfexL2Md.bid2_px              << ",";
    m_fileLevel2Stream << "bid2_vol=" <<             refNanoGfexL2Md.bid2_vol              << ",";
    m_fileLevel2Stream << "bid3_px=" <<              refNanoGfexL2Md.bid3_px              << ",";
    m_fileLevel2Stream << "bid3_vol=" <<             refNanoGfexL2Md.bid3_vol             << ",";
    m_fileLevel2Stream << "bid4_px=" <<              refNanoGfexL2Md.bid4_px             << ",";
    m_fileLevel2Stream << "bid4_vol=" <<             refNanoGfexL2Md.bid4_vol             << ",";
    m_fileLevel2Stream << "bid5_px=" <<              refNanoGfexL2Md.bid5_px             << ",";
    m_fileLevel2Stream << "bid5_vol=" <<             refNanoGfexL2Md.bid5_vol             << ",";
    m_fileLevel2Stream << "ask1_px=" <<              refNanoGfexL2Md.ask1_px              << ",";
    m_fileLevel2Stream << "ask1_vol=" <<             refNanoGfexL2Md.ask1_vol              << ",";
    m_fileLevel2Stream << "ask2_px=" <<              refNanoGfexL2Md.ask2_px              << ",";
    m_fileLevel2Stream << "ask2_vol=" <<             refNanoGfexL2Md.ask2_vol              << ",";
    m_fileLevel2Stream << "ask3_px=" <<              refNanoGfexL2Md.ask3_px              << ",";
    m_fileLevel2Stream << "ask3_vol=" <<             refNanoGfexL2Md.ask3_vol             << ",";
    m_fileLevel2Stream << "ask4_px=" <<              refNanoGfexL2Md.ask4_px             << ",";
    m_fileLevel2Stream << "ask4_vol=" <<             refNanoGfexL2Md.ask4_vol             << ",";
    m_fileLevel2Stream << "ask5_px=" <<              refNanoGfexL2Md.ask5_px             << ",";
    m_fileLevel2Stream << "ask5_vol=" <<             refNanoGfexL2Md.ask5_vol             << ",";
    m_fileLevel2Stream << "buy_imply_qty_1=" <<      refNanoGfexL2Md.buy_imply_qty_1      << ",";
    m_fileLevel2Stream << "buy_imply_qty_2=" <<      refNanoGfexL2Md.buy_imply_qty_2      << ",";
    m_fileLevel2Stream << "buy_imply_qty_3=" <<      refNanoGfexL2Md.buy_imply_qty_3      << ",";
    m_fileLevel2Stream << "buy_imply_qty_4=" <<      refNanoGfexL2Md.buy_imply_qty_4      << ",";
    m_fileLevel2Stream << "buy_imply_qty_5=" <<      refNanoGfexL2Md.buy_imply_qty_5      << ",";
    m_fileLevel2Stream << "sell_imply_qty_1=" <<     refNanoGfexL2Md.sell_imply_qty_1     << ",";
    m_fileLevel2Stream << "sell_imply_qty_2=" <<     refNanoGfexL2Md.sell_imply_qty_2     << ",";
    m_fileLevel2Stream << "sell_imply_qty_3=" <<     refNanoGfexL2Md.sell_imply_qty_3     << ",";
    m_fileLevel2Stream << "sell_imply_qty_4=" <<     refNanoGfexL2Md.sell_imply_qty_4     << ",";
    m_fileLevel2Stream << "sell_imply_qty_5=" <<     refNanoGfexL2Md.sell_imply_qty_5     << std::endl;
}