#pragma once

#include <stdint.h>
#include <exanic/exanic.h>
#include "dce_md_struct.h"

#ifndef DCE_MD_API
#    define DCE_MD_API __attribute__((visibility("default")))
#endif

/* 行情回调，由调用方注册；未注册的回调会被跳过 */
typedef struct DceMdCallbacks
{
    void (*on_contract_best)(const NanoDceL2ContractBestPriceMdType* lpMd);
    void (*on_arb_best)(const NanoDceL2ArbBestPriceMdType* lpMd);
    void (*on_seg_quota)(const NanoDceL2SegQuotaMdType* lpMd);
    void (*on_order_statistics)(const NanoDceL2OrderStatisticsMdType* lpMd);
    void (*on_deep_order_volume)(const NanoDceL2DeepOrderVolumeMdType* lpMd);
    void (*on_deep_quote)(const NanoDceL2DeepQuoteMdType* lpMd);
} DceMdCallbacks;

#ifdef __cplusplus
extern "C" {
#endif

/* 注册行情回调，必须在 dce_md_feed_init 之前调用 */
DCE_MD_API int32_t dce_md_feed_register_callbacks(const DceMdCallbacks* lpCallbacks);

/* 初始化行情处理：内部获取 exanic handle/rx buffer、读取配置、启动解码线程
 * lpDevice: exanic 设备名，例如 "exanic0" */
DCE_MD_API int32_t dce_md_feed_init(const char* lpDevice);

/* 接收并处理一帧数据；返回帧长度，0 表示暂无数据，<0 表示接收错误 */
DCE_MD_API int32_t dce_md_feed_recv(uint8_t* lpBuffer, uint32_t size);

/* 停止并排空内部处理线程 */
DCE_MD_API void dce_md_feed_fini(void);

#ifdef __cplusplus
}
#endif
