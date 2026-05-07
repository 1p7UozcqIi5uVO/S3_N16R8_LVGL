/*
 * SPDX-File版权文本: 2022-2024 乐鑫科技（上海）有限公司
 *
 * SPDX-License-Identifier: Apache-2.0
 */
#pragma once

#include <stdint.h>           // 标准整数类型定义
#include "esp_err.h"          // ESP错误码定义
#include "led_strip_types.h"  // LED灯带类型定义
#include "esp_idf_version.h"  // ESP-IDF版本信息
#include "driver/rmt_types.h" // RMT驱动相关类型定义

#ifdef __cplusplus
extern "C"
{
#endif

    /**
     * @brief LED灯带的RMT特定配置
     */
    typedef struct
    {
        rmt_clock_source_t clk_src; /*!< RMT时钟源，用于生成信号 */
        uint32_t resolution_hz;     /*!< RMT时钟分辨率，单位为Hz。如果设置为0，则使用默认分辨率（10MHz） */
        size_t mem_block_symbols;   /*!< 单个RMT通道一次可以存储的符号数量。如果设置为0，则使用默认大小 */
        /*!< 额外的RMT特定驱动标志 */
        struct led_strip_rmt_extra_config
        {
            uint32_t with_dma : 1; /*!< 是否使用DMA传输数据，启用后可提高大数据量传输效率 */
        } flags;                   /*!< 额外驱动标志 */
    } led_strip_rmt_config_t;

    /**
     * @brief 基于RMT TX通道创建LED灯带设备
     *
     * @param led_config LED灯带的通用配置
     * @param rmt_config RMT特定的配置
     * @param ret_strip 返回的LED灯带句柄
     * @return
     *      - ESP_OK: 成功创建LED灯带句柄
     *      - ESP_ERR_INVALID_ARG: 创建失败，参数无效
     *      - ESP_ERR_NO_MEM: 创建失败，内存不足
     *      - ESP_FAIL: 创建失败，其他错误
     *
     * @note
     *      - `led_config` 参数包含LED灯带的基本配置，例如GPIO编号、最大LED数量和颜色分量格式。
     *      - `rmt_config` 参数包含RMT相关的特定配置，例如时钟源、分辨率和是否使用DMA。
     *      - 如果需要支持RGBW灯带，请确保在 `led_config` 中正确设置颜色分量格式。
     */
    esp_err_t led_strip_new_rmt_device(const led_strip_config_t *led_config, const led_strip_rmt_config_t *rmt_config, led_strip_handle_t *ret_strip);

#ifdef __cplusplus
}
#endif
