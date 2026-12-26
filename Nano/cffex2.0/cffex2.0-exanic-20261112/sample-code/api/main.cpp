

#include <stdio.h>
#include <stdint.h>
#include <unistd.h>
#include <iostream>
#include <fstream>
#include <iomanip>
#include <string>
#include <csignal>
#include "cffex_md.h"

std::ofstream           g_fileStream;   
/* 运行标记,为0时停止运行 */
int keep_running = 1;
int32_t _CreateShowFile();
const char* get_update_time(const int64_t src_time);
void parse_data(struct NanoCffexMdType *pNanoCffexMd);
void sig_handler(int sig);

int main(int argc, char *argv[])
{
    if (argc < 2)
    {
        printf("Usage: %s [config_file]\n", argv[0]);
        return -1;
    }
    signal(SIGINT, sig_handler);
	
    if (0 != _CreateShowFile())
    {
        printf("Failed to create show file\n");
        return -1;
    } 

    set_md_callback(parse_data);

    //启动，并阻塞接收数据
    recv_data(argv[1], &keep_running);

    return 0;
}

//hh*3600+mm*60+ss 格式的int64_t数据转成字符串（hh:mm:ss格式）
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
void parse_data(struct NanoCffexMdType *pNanoCffexMd)
{
    g_fileStream << pNanoCffexMd->inst_no                << ",";
    g_fileStream << pNanoCffexMd->trading_day            << ",";
    g_fileStream << pNanoCffexMd->instrument_id          << ",";
    g_fileStream << get_update_time(pNanoCffexMd->UpdateTime)   << ","; //hh*3600+mm*60+ss 格式的int64_t数据转成字符串（hh:mm:ss格式）
    g_fileStream << pNanoCffexMd->update_msec            << ",";
    g_fileStream << pNanoCffexMd->volume                 << ",";
    g_fileStream << pNanoCffexMd->last_price             << ",";
    g_fileStream << std::fixed << std::setprecision(3) <<pNanoCffexMd->turn_over            << ",";
    g_fileStream << pNanoCffexMd->open_interest          << ",";
    g_fileStream << pNanoCffexMd->bid1_volume            << ",";
    g_fileStream << pNanoCffexMd->ask1_volume            << ",";
    g_fileStream << pNanoCffexMd->bid2_volume            << ",";
    g_fileStream << pNanoCffexMd->ask2_volume            << ",";
    g_fileStream << pNanoCffexMd->bid3_volume            << ",";
    g_fileStream << pNanoCffexMd->ask3_volume            << ",";
    g_fileStream << pNanoCffexMd->bid4_volume            << ",";
    g_fileStream << pNanoCffexMd->ask4_volume            << ",";
    g_fileStream << pNanoCffexMd->bid5_volume            << ",";
    g_fileStream << pNanoCffexMd->ask5_volume            << ",";
    g_fileStream << pNanoCffexMd->bid1_price             << ",";
    g_fileStream << pNanoCffexMd->ask1_price             << ",";
    g_fileStream << pNanoCffexMd->bid2_price             << ",";
    g_fileStream << pNanoCffexMd->ask2_price             << ",";
    g_fileStream << pNanoCffexMd->bid3_price             << ",";
    g_fileStream << pNanoCffexMd->ask3_price             << ",";
    g_fileStream << pNanoCffexMd->bid4_price             << ",";
    g_fileStream << pNanoCffexMd->ask4_price             << ",";
    g_fileStream << pNanoCffexMd->bid5_price             << ",";
    g_fileStream << pNanoCffexMd->ask5_price             << ",";
    g_fileStream << pNanoCffexMd->high_price             << ",";
    g_fileStream << pNanoCffexMd->low_price              << ",";
    g_fileStream << pNanoCffexMd->open_price             << ",";
    g_fileStream << pNanoCffexMd->close_price            << ",";
    g_fileStream << pNanoCffexMd->upper_limit_price      << ",";
    g_fileStream << pNanoCffexMd->lower_limit_price      << ",";
    g_fileStream << pNanoCffexMd->settlement_price       << ",";
    g_fileStream << pNanoCffexMd->curr_delta             << ",";
    g_fileStream << pNanoCffexMd->trust_flag             << std::endl;
}


int32_t _CreateShowFile()
{
    char file_name[256] = {};
    time_t time_now = {};
    time(&time_now);
    struct tm *tm_now = localtime(&time_now);

    sprintf(file_name, "nano_exanic_channel_0_%04d%02d%02d_%02d%02d%02d.csv", tm_now->tm_year + 1900, tm_now->tm_mon + 1, tm_now->tm_mday, tm_now->tm_hour, tm_now->tm_min, tm_now->tm_sec);
    g_fileStream.open(file_name);
    g_fileStream << "Inst_no,Trading_day,InstrumentID,UpdateTime,UpdateMillisec,Volume,LastPrice,Turnover,OpenInterest,BidVolume1,AskVolume1,BidVolume2,AskVolume2,BidVolume3,AskVolume3,BidVolume4,AskVolume4,BidVolume5,AskVolume5,BidPrice1,AskPrice1,BidPrice2,AskPrice2,BidPrice3,AskPrice3,BidPrice4,AskPrice4,BidPrice5,AskPrice5,HighestPrice,LowestPrice,OpenPrice,ClosePrice,UpperLimitPrice,LowerLimitPrice,SettlementPrice,CurrDelta,Trust_flag" << std::endl;
    return 0;
}
void sig_handler(int sig)
{
    keep_running = 0;
    printf("received Ctrl + C signal.\n");
}
