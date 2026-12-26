#include <stdio.h>
#include <string.h>
#include <iomanip>
#include <fstream>
#include <string>
#include <chrono>
#include <mutex>
#include <vector>
#include <time.h>
#include "dce_md_feed.h"

#include <exanic/exanic.h>
#include <exanic/fifo_rx.h>
#include <exanic/util.h>
#include <signal.h>

static int RunDceDecoder(int argc, char *argv[]);

int main(int argc, char *argv[])
{
    return RunDceDecoder(argc, argv);
}


/* 批量文件流：先在内存累计，达到阈值或超过最大延迟后再大块写盘。
 * 原来的 std::endl 会每行 flush，导致解码回调里逐包写文件，拖慢消费线程。 */
class CBatchFileBuf : public std::streambuf
{
public:
    CBatchFileBuf(size_t flushThreshold, int32_t flushIntervalMs)
        : m_threshold(flushThreshold), m_intervalMs(flushIntervalMs)
    {
        m_buffer.reserve(flushThreshold);
    }

    bool Open(const char* lpFileName)
    {
        m_ofs.open(lpFileName, std::ios::out | std::ios::trunc);
        m_lastFlush = std::chrono::steady_clock::now();
        return m_ofs.is_open();
    }

    void Close()
    {
        Flush();
        if (m_ofs.is_open())
        {
            m_ofs.close();
        }
    }

protected:
    int_type overflow(int_type ch) override
    {
        if (traits_type::eq_int_type(ch, traits_type::eof()))
        {
            return traits_type::not_eof(ch);
        }
        m_buffer.push_back(traits_type::to_char_type(ch));
        FlushIfFull();
        return ch;
    }

    std::streamsize xsputn(const char* lpData, std::streamsize n) override
    {
        m_buffer.append(lpData, static_cast<size_t>(n));
        FlushIfFull();
        return n;
    }

    int sync() override
    {
        FlushIfNeeded();
        return 0;
    }

private:
    void FlushIfFull()
    {
        if (m_buffer.size() >= m_threshold)
        {
            Flush();
        }
    }

    void FlushIfNeeded()
    {
        if (m_buffer.empty())
        {
            return;
        }
        if (m_buffer.size() >= m_threshold)
        {
            Flush();
            return;
        }
        if ((std::chrono::steady_clock::now() - m_lastFlush) >= std::chrono::milliseconds(m_intervalMs))
        {
            Flush();
        }
    }

    void Flush()
    {
        if (!m_buffer.empty() && m_ofs.is_open())
        {
            m_ofs.write(m_buffer.data(), static_cast<std::streamsize>(m_buffer.size()));
            m_buffer.clear();
        }
        m_lastFlush = std::chrono::steady_clock::now();
    }

private:
    std::ofstream m_ofs;
    std::string   m_buffer;
    size_t        m_threshold;
    int32_t       m_intervalMs;
    std::chrono::steady_clock::time_point m_lastFlush;
};

class CWriteLog
{
public:
    CWriteLog()
    {
        _CreateShowFile();
    }

    ~CWriteLog()
    {
        m_fileLevel2Buf.Close();
    }

    void Flush()
    {
        m_fileLevel2Buf.Close();
    }

    void OnFld_snap_best_quot_t(const NanoDceL2ContractBestPriceMdType& refNanoDceL2ContractBestPriceMd)
    {
        m_fileLevel2Stream << "OnNanoDceL2ContractBestPriceMd" << ",";
        m_fileLevel2Stream << "contract_name=" <<         refNanoDceL2ContractBestPriceMd.contract_name << ",";
        m_fileLevel2Stream << "contract_no=" <<         refNanoDceL2ContractBestPriceMd.contract_no << ",";
        m_fileLevel2Stream << "trade_date=" <<          refNanoDceL2ContractBestPriceMd.trade_date << ",";
        m_fileLevel2Stream << "gen_time=" <<            refNanoDceL2ContractBestPriceMd.gen_time << ",";
        m_fileLevel2Stream << "last_price=" <<          refNanoDceL2ContractBestPriceMd.last_price << ",";
        m_fileLevel2Stream << "high_price=" <<          refNanoDceL2ContractBestPriceMd.high_price << ",";
        m_fileLevel2Stream << "low_price=" <<           refNanoDceL2ContractBestPriceMd.low_price << ",";
        m_fileLevel2Stream << "last_match_qty=" <<      refNanoDceL2ContractBestPriceMd.last_match_qty << ",";
        m_fileLevel2Stream << "match_tot_qty=" <<       refNanoDceL2ContractBestPriceMd.match_tot_qty << ",";
        // 保存当前格式状态，修改格式输出turnover，然后恢复
        std::ios_base::fmtflags oldFlags = m_fileLevel2Stream.flags();
        std::streamsize oldPrecision = m_fileLevel2Stream.precision();
        m_fileLevel2Stream << "turnover=" << std::setprecision(10) << refNanoDceL2ContractBestPriceMd.turnover << ",";
        m_fileLevel2Stream.flags(oldFlags);
        m_fileLevel2Stream.precision(oldPrecision);
        m_fileLevel2Stream << "open_interest=" <<       refNanoDceL2ContractBestPriceMd.open_interest << ",";
        m_fileLevel2Stream << "interest_chg=" <<        refNanoDceL2ContractBestPriceMd.interest_chg << ",";
        m_fileLevel2Stream << "rise_limit=" <<          refNanoDceL2ContractBestPriceMd.rise_limit << ",";
        m_fileLevel2Stream << "fall_limit=" <<          refNanoDceL2ContractBestPriceMd.fall_limit << ",";
        m_fileLevel2Stream << "bid_price=" <<           refNanoDceL2ContractBestPriceMd.bid_price << ",";
        m_fileLevel2Stream << "bid_qty=" <<             refNanoDceL2ContractBestPriceMd.bid_qty << ",";
        m_fileLevel2Stream << "bid_imply_qty=" <<       refNanoDceL2ContractBestPriceMd.bid_imply_qty << ",";
        m_fileLevel2Stream << "ask_price=" <<           refNanoDceL2ContractBestPriceMd.ask_price << ",";
        m_fileLevel2Stream << "ask_qty=" <<             refNanoDceL2ContractBestPriceMd.ask_qty << ",";
        m_fileLevel2Stream << "ask_imply_qty=" <<       refNanoDceL2ContractBestPriceMd.ask_imply_qty << ",";
        m_fileLevel2Stream << "avg_price=" <<           refNanoDceL2ContractBestPriceMd.avg_price << std::endl;
    };

    void OnFld_snap_arbi_best_quot_t(const NanoDceL2ArbBestPriceMdType& refNanoDceL2ArbBestPriceMd)
    {
        m_fileLevel2Stream << "OnNanoDceL2ArbBestPriceMd" << ",";
        m_fileLevel2Stream << "contract_name=" <<         refNanoDceL2ArbBestPriceMd.contract_name << ",";
        m_fileLevel2Stream << "contract_no=" <<         refNanoDceL2ArbBestPriceMd.contract_no << ",";
        m_fileLevel2Stream << "trade_date=" <<          refNanoDceL2ArbBestPriceMd.trade_date << ",";
        m_fileLevel2Stream << "gen_time=" <<            refNanoDceL2ArbBestPriceMd.gen_time << ",";
        m_fileLevel2Stream << "last_price=" <<  	    refNanoDceL2ArbBestPriceMd.last_price << ",";
        m_fileLevel2Stream << "last_match_qty=" <<      refNanoDceL2ArbBestPriceMd.last_match_qty << ",";
        m_fileLevel2Stream << "rise_limit=" <<  	    refNanoDceL2ArbBestPriceMd.rise_limit << ",";
        m_fileLevel2Stream << "fall_limit=" <<  	    refNanoDceL2ArbBestPriceMd.fall_limit << ",";
        m_fileLevel2Stream << "bid_price=" << 		    refNanoDceL2ArbBestPriceMd.bid_price << ",";
        m_fileLevel2Stream << "bid_qty=" << 			refNanoDceL2ArbBestPriceMd.bid_qty << ",";
        m_fileLevel2Stream << "ask_price=" << 		    refNanoDceL2ArbBestPriceMd.ask_price << ",";
        m_fileLevel2Stream << "ask_qty=" << 			refNanoDceL2ArbBestPriceMd.ask_qty << std::endl;
    };

    void OnFld_snap_segment_price_qty_t(const NanoDceL2SegQuotaMdType& refNanoDceL2SegQuotaMd)
    {
        m_fileLevel2Stream << "OnNanoDceL2SegQuotaMd" << ",";
        m_fileLevel2Stream << "contract_name=" <<         refNanoDceL2SegQuotaMd.contract_name << ",";
        m_fileLevel2Stream << "contract_no=" <<         refNanoDceL2SegQuotaMd.contract_no << ",";
        m_fileLevel2Stream << "trade_date=" <<          refNanoDceL2SegQuotaMd.trade_date << ",";
        m_fileLevel2Stream << "gen_time=" <<            refNanoDceL2SegQuotaMd.gen_time << ",";
        m_fileLevel2Stream << "price_1=" <<             refNanoDceL2SegQuotaMd.price_1 << ",";
        m_fileLevel2Stream << "price_1bo_qty=" << 	    refNanoDceL2SegQuotaMd.price_1bo_qty << ",";
        m_fileLevel2Stream << "price_1be_qty=" << 	    refNanoDceL2SegQuotaMd.price_1be_qty << ",";
        m_fileLevel2Stream << "price_1so_qty=" << 	    refNanoDceL2SegQuotaMd.price_1so_qty << ",";
        m_fileLevel2Stream << "price_1se_qty=" << 	    refNanoDceL2SegQuotaMd.price_1se_qty << ",";
        m_fileLevel2Stream << "price_2=" <<  			refNanoDceL2SegQuotaMd.price_2 << ",";
        m_fileLevel2Stream << "price_2bo_qty=" << 	    refNanoDceL2SegQuotaMd.price_2bo_qty << ",";
        m_fileLevel2Stream << "price_2be_qty=" << 	    refNanoDceL2SegQuotaMd.price_2be_qty << ",";
        m_fileLevel2Stream << "price_2so_qty=" << 	    refNanoDceL2SegQuotaMd.price_2so_qty << ",";
        m_fileLevel2Stream << "price_2se_qty=" << 	    refNanoDceL2SegQuotaMd.price_2se_qty << ",";
        m_fileLevel2Stream << "price_3=" <<  			refNanoDceL2SegQuotaMd.price_3 << ",";
        m_fileLevel2Stream << "price_3bo_qty=" << 	    refNanoDceL2SegQuotaMd.price_3bo_qty << ",";
        m_fileLevel2Stream << "price_3be_qty=" << 	    refNanoDceL2SegQuotaMd.price_3be_qty << ",";
        m_fileLevel2Stream << "price_3so_qty=" << 	    refNanoDceL2SegQuotaMd.price_3so_qty << ",";
        m_fileLevel2Stream << "price_3se_qty=" << 	    refNanoDceL2SegQuotaMd.price_3se_qty << ",";
        m_fileLevel2Stream << "price_4=" <<  			refNanoDceL2SegQuotaMd.price_4 << ",";
        m_fileLevel2Stream << "price_4bo_qty=" << 	    refNanoDceL2SegQuotaMd.price_4bo_qty << ",";
        m_fileLevel2Stream << "price_4be_qty=" << 	    refNanoDceL2SegQuotaMd.price_4be_qty << ",";
        m_fileLevel2Stream << "price_4so_qty=" << 	    refNanoDceL2SegQuotaMd.price_4so_qty << ",";
        m_fileLevel2Stream << "price_4se_qty=" << 	    refNanoDceL2SegQuotaMd.price_4se_qty << ",";
        m_fileLevel2Stream << "price_5=" <<  			refNanoDceL2SegQuotaMd.price_5 << ",";
        m_fileLevel2Stream << "price_5bo_qty=" << 	    refNanoDceL2SegQuotaMd.price_5bo_qty << ",";
        m_fileLevel2Stream << "price_5be_qty=" << 	    refNanoDceL2SegQuotaMd.price_5be_qty << ",";
        m_fileLevel2Stream << "price_5so_qty=" << 	    refNanoDceL2SegQuotaMd.price_5so_qty << ",";
        m_fileLevel2Stream << "price_5se_qty=" << 	    refNanoDceL2SegQuotaMd.price_5se_qty << std::endl;
    };

    void OnFld_snap_order_statics_t(const NanoDceL2OrderStatisticsMdType& refNanoDceL2OrderStatisticsMd)
    {
        m_fileLevel2Stream << "OnNanoDceL2OrderStatisticsMd" << ",";
        m_fileLevel2Stream << "contract_name=" <<         refNanoDceL2OrderStatisticsMd.contract_name << ",";
        m_fileLevel2Stream << "contract_no=" <<         refNanoDceL2OrderStatisticsMd.contract_no << ",";
        m_fileLevel2Stream << "trade_date=" <<          refNanoDceL2OrderStatisticsMd.trade_date << ",";
        m_fileLevel2Stream << "gen_time=" <<            refNanoDceL2OrderStatisticsMd.gen_time << ",";
        m_fileLevel2Stream << "total_buy_qty=" <<       refNanoDceL2OrderStatisticsMd.total_buy_qty << ",";
        m_fileLevel2Stream << "total_sell_qty=" <<      refNanoDceL2OrderStatisticsMd.total_sell_qty << ",";
        std::ios_base::fmtflags oldFlags = m_fileLevel2Stream.flags();
        std::streamsize oldPrecision = m_fileLevel2Stream.precision();
        m_fileLevel2Stream << "weighted_avg_buy_px=" << std::setprecision(8) << refNanoDceL2OrderStatisticsMd.weighted_avg_buy_px << ",";
        m_fileLevel2Stream << "weighted_avg_sell_px=" << std::setprecision(8) << refNanoDceL2OrderStatisticsMd.weighted_avg_sell_px << std::endl;
        m_fileLevel2Stream.flags(oldFlags);
        m_fileLevel2Stream.precision(oldPrecision);
    };

    void OnFld_snap_best_orders_t(const NanoDceL2DeepOrderVolumeMdType& refDeepOrderVolumeMd)
    {
        m_fileLevel2Stream << "OnNanoDceL2DeepOrderVolumeMd" << ",";
        m_fileLevel2Stream << "contract_name=" <<    refDeepOrderVolumeMd.contract_name << ",";
        m_fileLevel2Stream << "contract_no=" <<    refDeepOrderVolumeMd.contract_no << ",";
        m_fileLevel2Stream << "trade_date=" <<     refDeepOrderVolumeMd.trade_date << ",";
        m_fileLevel2Stream << "gen_time=" <<       refDeepOrderVolumeMd.gen_time << ",";
        m_fileLevel2Stream << "bid=" <<            refDeepOrderVolumeMd.bid << ",";
        m_fileLevel2Stream << "ask=" <<            refDeepOrderVolumeMd.ask << ",";
        m_fileLevel2Stream << "bid_qty_1=" <<      refDeepOrderVolumeMd.bid_qty_1 << ",";
        m_fileLevel2Stream << "bid_qty_2=" <<      refDeepOrderVolumeMd.bid_qty_2 << ",";
        m_fileLevel2Stream << "bid_qty_3=" <<      refDeepOrderVolumeMd.bid_qty_3 << ",";
        m_fileLevel2Stream << "bid_qty_4=" <<      refDeepOrderVolumeMd.bid_qty_4 << ",";
        m_fileLevel2Stream << "bid_qty_5=" <<      refDeepOrderVolumeMd.bid_qty_5 << ",";
        m_fileLevel2Stream << "bid_qty_6=" <<      refDeepOrderVolumeMd.bid_qty_6 << ",";
        m_fileLevel2Stream << "bid_qty_7=" <<      refDeepOrderVolumeMd.bid_qty_7 << ",";
        m_fileLevel2Stream << "bid_qty_8=" <<      refDeepOrderVolumeMd.bid_qty_8 << ",";
        m_fileLevel2Stream << "bid_qty_9=" <<      refDeepOrderVolumeMd.bid_qty_9 << ",";
        m_fileLevel2Stream << "bid_qty_10=" <<     refDeepOrderVolumeMd.bid_qty_10 << ",";
        m_fileLevel2Stream << "ask_qty_1=" <<      refDeepOrderVolumeMd.ask_qty_1 << ",";
        m_fileLevel2Stream << "ask_qty_2=" <<      refDeepOrderVolumeMd.ask_qty_2 << ",";
        m_fileLevel2Stream << "ask_qty_3=" <<      refDeepOrderVolumeMd.ask_qty_3 << ",";
        m_fileLevel2Stream << "ask_qty_4=" <<      refDeepOrderVolumeMd.ask_qty_4 << ",";
        m_fileLevel2Stream << "ask_qty_5=" <<      refDeepOrderVolumeMd.ask_qty_5 << ",";
        m_fileLevel2Stream << "ask_qty_6=" <<      refDeepOrderVolumeMd.ask_qty_6 << ",";
        m_fileLevel2Stream << "ask_qty_7=" <<      refDeepOrderVolumeMd.ask_qty_7 << ",";
        m_fileLevel2Stream << "ask_qty_8=" <<      refDeepOrderVolumeMd.ask_qty_8 << ",";
        m_fileLevel2Stream << "ask_qty_9=" <<      refDeepOrderVolumeMd.ask_qty_9 << ",";
        m_fileLevel2Stream << "ask_qty_10="<<      refDeepOrderVolumeMd.ask_qty_10 << std::endl;
    };

    void OnFld_snap_mbl_t(const NanoDceL2DeepQuoteMdType& refNanoDceL2DeepMd)
    {
        m_fileLevel2Stream << "OnNanoDceL2DeepQuoteMd" << ",";
        m_fileLevel2Stream << "contract_name=" <<    refNanoDceL2DeepMd.contract_name << ",";
        m_fileLevel2Stream << "contract_no=" <<    refNanoDceL2DeepMd.contract_no << ",";
        m_fileLevel2Stream << "trade_date=" <<     refNanoDceL2DeepMd.trade_date << ",";
        m_fileLevel2Stream << "gen_time=" <<       refNanoDceL2DeepMd.gen_time << ",";
        m_fileLevel2Stream << "bid_1=" <<          refNanoDceL2DeepMd.bid_1 << ",";
        m_fileLevel2Stream << "bid_1_qty=" <<      refNanoDceL2DeepMd.bid_1_qty << ",";
        m_fileLevel2Stream << "bid_1_imp_qty=" <<  refNanoDceL2DeepMd.bid_1_imp_qty << ",";
        m_fileLevel2Stream << "bid_2=" <<          refNanoDceL2DeepMd.bid_2 << ",";
        m_fileLevel2Stream << "bid_2_qty=" <<      refNanoDceL2DeepMd.bid_2_qty << ",";
        m_fileLevel2Stream << "bid_2_imp_qty=" <<  refNanoDceL2DeepMd.bid_2_imp_qty << ",";
        m_fileLevel2Stream << "bid_3=" <<          refNanoDceL2DeepMd.bid_3 << ",";
        m_fileLevel2Stream << "bid_3_qty=" <<      refNanoDceL2DeepMd.bid_3_qty << ",";
        m_fileLevel2Stream << "bid_3_imp_qty=" <<  refNanoDceL2DeepMd.bid_3_imp_qty << ",";
        m_fileLevel2Stream << "bid_4=" <<          refNanoDceL2DeepMd.bid_4 << ",";
        m_fileLevel2Stream << "bid_4_qty=" <<      refNanoDceL2DeepMd.bid_4_qty << ",";
        m_fileLevel2Stream << "bid_4_imp_qty=" <<  refNanoDceL2DeepMd.bid_4_imp_qty << ",";
        m_fileLevel2Stream << "bid_5=" <<          refNanoDceL2DeepMd.bid_5 << ",";
        m_fileLevel2Stream << "bid_5_qty=" <<      refNanoDceL2DeepMd.bid_5_qty << ",";
        m_fileLevel2Stream << "bid_5_imp_qty=" <<  refNanoDceL2DeepMd.bid_5_imp_qty << ",";
        m_fileLevel2Stream << "ask_1=" <<          refNanoDceL2DeepMd.ask_1 << ",";
        m_fileLevel2Stream << "ask_1_qty=" <<      refNanoDceL2DeepMd.ask_1_qty << ",";
        m_fileLevel2Stream << "ask_1_imp_qty=" <<  refNanoDceL2DeepMd.ask_1_imp_qty << ",";
        m_fileLevel2Stream << "ask_2=" <<          refNanoDceL2DeepMd.ask_2 << ",";
        m_fileLevel2Stream << "ask_2_qty=" <<      refNanoDceL2DeepMd.ask_2_qty << ",";
        m_fileLevel2Stream << "ask_2_imp_qty=" <<  refNanoDceL2DeepMd.ask_2_imp_qty << ",";
        m_fileLevel2Stream << "ask_3=" <<          refNanoDceL2DeepMd.ask_3 << ",";
        m_fileLevel2Stream << "ask_3_qty=" <<      refNanoDceL2DeepMd.ask_3_qty << ",";
        m_fileLevel2Stream << "ask_3_imp_qty=" <<  refNanoDceL2DeepMd.ask_3_imp_qty << ",";
        m_fileLevel2Stream << "ask_4=" <<          refNanoDceL2DeepMd.ask_4 << ",";
        m_fileLevel2Stream << "ask_4_qty=" <<      refNanoDceL2DeepMd.ask_4_qty << ",";
        m_fileLevel2Stream << "ask_4_imp_qty=" <<  refNanoDceL2DeepMd.ask_4_imp_qty << ",";
        m_fileLevel2Stream << "ask_5=" <<          refNanoDceL2DeepMd.ask_5 << ",";
        m_fileLevel2Stream << "ask_5_qty=" <<      refNanoDceL2DeepMd.ask_5_qty << ",";
        m_fileLevel2Stream << "ask_5_imp_qty=" <<  refNanoDceL2DeepMd.ask_5_imp_qty << std::endl;
    };

private:
    int32_t _CreateShowFile()
    {
        char file_name[256] = {};
        time_t time_now = {};
        time(&time_now);
        struct tm tm_buf = {};
        struct tm *tm_now = localtime_r(&time_now, &tm_buf);
        if (nullptr == tm_now)
        {
            return -1;
        }

        snprintf(file_name, sizeof(file_name), "nano_exanic_level2_%04d%02d%02d_%02d%02d%02d.csv",
            tm_now->tm_year + 1900, tm_now->tm_mon + 1, tm_now->tm_mday,
            tm_now->tm_hour, tm_now->tm_min, tm_now->tm_sec);

        if (!m_fileLevel2Buf.Open(file_name))
        {
            fprintf(stderr, "open %s failed.\n", file_name);
            return -1;
        }

        m_fileLevel2Stream.precision(6);
        m_fileLevel2Stream.setf(std::ios::uppercase|std::ios::scientific);
        return 0;
    }

private:
    CBatchFileBuf           m_fileLevel2Buf{1024 * 1024, 1000};
    std::ostream            m_fileLevel2Stream{&m_fileLevel2Buf};   //五档落地文件流对象
};

CWriteLog mdLog;

/* 行情回调落地到 CSV */
static void OnDceContractBest(const NanoDceL2ContractBestPriceMdType* lpMd)
{
    if (nullptr != lpMd)
    {
        mdLog.OnFld_snap_best_quot_t(*lpMd);
    }
}

static void OnDceArbBest(const NanoDceL2ArbBestPriceMdType* lpMd)
{
    if (nullptr != lpMd)
    {
        mdLog.OnFld_snap_arbi_best_quot_t(*lpMd);
    }
}

static void OnDceSegQuota(const NanoDceL2SegQuotaMdType* lpMd)
{
    if (nullptr != lpMd)
    {
        mdLog.OnFld_snap_segment_price_qty_t(*lpMd);
    }
}

static void OnDceOrderStatistics(const NanoDceL2OrderStatisticsMdType* lpMd)
{
    if (nullptr != lpMd)
    {
        mdLog.OnFld_snap_order_statics_t(*lpMd);
    }
}

static void OnDceDeepOrderVolume(const NanoDceL2DeepOrderVolumeMdType* lpMd)
{
    if (nullptr != lpMd)
    {
        mdLog.OnFld_snap_best_orders_t(*lpMd);
    }
}

static void OnDceDeepQuote(const NanoDceL2DeepQuoteMdType* lpMd)
{
    if (nullptr != lpMd)
    {
        mdLog.OnFld_snap_mbl_t(*lpMd);
    }
}

volatile sig_atomic_t keep_running = 1;
void sig_handler(int signal)
{
    (void)signal;
    //仅置退出标志；printf/flush 等非异步信号安全操作放到主循环之后
    keep_running = 0;
}

static int RunDceDecoder(int argc, char *argv[])
{
    if (argc != 2)
    {
        fprintf(stderr, "Usage: %s exanic[0-N]\n", argv[0]);
        return -1;
    }
    //1、设置信号处理
    signal(SIGINT, sig_handler);

    int ret = 0;

    //2、注册行情处理回调
    //不设置对应回调函数则默认丢弃该数据
    DceMdCallbacks callbacks = {};
    callbacks.on_contract_best = OnDceContractBest;
    callbacks.on_arb_best = OnDceArbBest;
    callbacks.on_seg_quota = OnDceSegQuota;
    callbacks.on_order_statistics = OnDceOrderStatistics;
    callbacks.on_deep_order_volume = OnDceDeepOrderVolume;
    callbacks.on_deep_quote = OnDceDeepQuote;

    //初始化行情处理(内部完成密钥配置、读取 config.ini、启动处理线程)
    if (dce_md_feed_register_callbacks(&callbacks) != 0)
    {
        fprintf(stderr, "dce_md_feed_register_callbacks failed.\n");
        ret = -1;
    }
    else if (dce_md_feed_init(argv[1]) != 0)
    {
        fprintf(stderr, "dce_md_feed_init failed.\n");
        ret = -1;
    }
    else
    {
        char buf[2048];
        memset(buf, 0, sizeof(buf));

        while (keep_running)
        {
            const int32_t recvSize = dce_md_feed_recv(
                reinterpret_cast<uint8_t*>(buf), static_cast<uint32_t>(sizeof(buf)));
            if (recvSize < 0)
            {
                fprintf(stderr, "dce_md_feed_recv failed: %s\n", exanic_get_last_error());
                ret = -1;
                break;
            }
        }
    }
    dce_md_feed_fini();

    return ret;
}
