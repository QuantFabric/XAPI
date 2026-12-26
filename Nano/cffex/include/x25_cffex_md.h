#pragma once
#ifdef __cplusplus
extern "C" {
#endif

#include <stdint.h>

#pragma pack(push, 1)

//2.0接口结构体（Datafeet2.0交易所推送格式，相较于Datafeet1.0结构体主要变化为部分字段由double类型调整为int64_t类型）
struct NanoCffexMdType 
{
    int32_t         inst_no;                  //合约编码
    char            trading_day[9];           //交易日
    char            instrument_id[31];        //合约代码
    
    int64_t         UpdateTime;              //更新时间当日秒数0-86399（比如23:59:59对应86399）
    int32_t         update_msec;             //更新时间毫秒
    int32_t         volume;                  //最新成交量
    int64_t         last_price;              //最新成交价，放大1000倍
    double          turn_over;               //成交总额
    int64_t         open_interest;           //未平仓合约数

    int32_t         bid1_volume;             //买一量
    int32_t         ask1_volume;             //卖一量
    int32_t         bid2_volume;             //买二量
    int32_t         ask2_volume;             //卖二量
    int32_t         bid3_volume;             //买三量
    int32_t         ask3_volume;             //卖三量
    int32_t         bid4_volume;             //买四量
    int32_t         ask4_volume;             //卖四量
    int32_t         bid5_volume;             //买五量
    int32_t         ask5_volume;             //卖五量

    int64_t         bid1_price;              //买一价，放大1000倍
    int64_t         ask1_price;              //卖一价，放大1000倍
    int64_t         bid2_price;              //买二价，放大1000倍
    int64_t         ask2_price;              //卖二价，放大1000倍
    int64_t         bid3_price;              //买三价，放大1000倍
    int64_t         ask3_price;              //卖三价，放大1000倍
    int64_t         bid4_price;              //买四价，放大1000倍
    int64_t         ask4_price;              //卖四价，放大1000倍
    int64_t         bid5_price;              //买五价，放大1000倍
    int64_t         ask5_price;              //卖五价，放大1000倍

    int64_t         high_price;              //最高价，放大1000倍
    int64_t         low_price;               //最低价，放大1000倍
    int64_t         open_price;              //开盘价，放大1000倍
    int64_t         close_price;             //收盘价，放大1000倍
    int64_t         upper_limit_price;       //价格上限，放大1000倍
    int64_t         lower_limit_price;       //价格下限，放大1000倍
    int64_t         settlement_price;        //结算价，放大1000倍
    int64_t         curr_delta;              //今虚实度
    int64_t         trust_flag;              //输出DMA数据是否可信标识(1:可信 0:不可信)
};

#pragma pack(pop)


//设置回调接口，解码后行情通过入参设置的函数指针接口回调
int set_md_callback(void (*p)(struct NanoCffexMdType *));

//初始化FPGA，阻塞接收行情并回调
int recv_data(char *filename, int *keep_running);

#ifdef __cplusplus
}
#endif