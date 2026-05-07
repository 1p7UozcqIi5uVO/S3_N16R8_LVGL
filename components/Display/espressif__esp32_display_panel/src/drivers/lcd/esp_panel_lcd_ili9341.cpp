/*
 * SPDX-FileCopyrightText: 2023-2025 Espressif Systems (Shanghai) CO LTD
 *
 * SPDX-License-Identifier: Apache-2.0
 */

#include "esp_panel_lcd_conf_internal.h"
#if ESP_PANEL_DRIVERS_LCD_ENABLE_ILI9341

#include "utils/esp_panel_utils_log.h"
#include "port/esp_lcd_ili9341.h"
#include "esp_panel_lcd_ili9341.hpp"

namespace esp_panel::drivers {

// *INDENT-OFF*
/**
 * @brief ILI9341 显示屏的总线规格映射表
 *
 * 定义 ILI9341 控制器支持的总线类型和功能特性。
 * 此映射表用于在初始化时验证配置是否兼容。
 *
 * 支持的总线类型:
 * - SPI: 串行外设接口(ILI9341 最常用的接口方式)
 *
 * 支持的颜色格式:
 * - RGB565 (16位): 每像素16位,红绿蓝各5/6/5位,最常用格式
 * - RGB666 (18位): 每像素18位,红绿蓝各6位,色彩更丰富
 *
 * 支持的功能特性:
 * - 颜色反转(FUNC_INVERT_COLOR): 黑白颜色互换
 * - X轴镜像(FUNC_MIRROR_X): 水平翻转显示内容
 * - Y轴镜像(FUNC_MIRROR_Y): 垂直翻转显示内容
 * - 交换XY(FUNC_SWAP_XY): 交换X和Y轴坐标(用于横竖屏切换)
 * - 间隙设置(FUNC_GAP): 设置显示区域间隙
 * - 显示开关(FUNC_DISPLAY_ON_OFF): 控制屏幕开关
 */
const LCD::BasicBusSpecificationMap LCD_ILI9341::_bus_specifications = {
    {
        ESP_PANEL_BUS_TYPE_SPI, BasicBusSpecification{
            .color_bits = (1U << BasicBusSpecification::COLOR_BITS_RGB565_16) |
                          (1U << BasicBusSpecification::COLOR_BITS_RGB666_18),
            .functions = (1U << BasicBusSpecification::FUNC_INVERT_COLOR) |
                         (1U << BasicBusSpecification::FUNC_MIRROR_X) |
                         (1U << BasicBusSpecification::FUNC_MIRROR_Y) |
                         (1U << BasicBusSpecification::FUNC_SWAP_XY) |
                         (1U << BasicBusSpecification::FUNC_GAP) |
                         (1U << BasicBusSpecification::FUNC_DISPLAY_ON_OFF),
        },
    },
};
// *INDENT-ON*

/**
 * @brief 析构函数 - 销毁 ILI9341 显示屏对象
 *
 * 在对象销毁时自动调用,负责清理资源。
 * 会调用 del() 方法释放底层驱动资源。
 *
 * 注意: 析构函数会自动清理,但如果需要在析构前手动释放资源,
 * 可以提前调用 del() 方法。
 */
LCD_ILI9341::~LCD_ILI9341()
{
    ESP_UTILS_LOG_TRACE_ENTER_WITH_THIS();

    ESP_UTILS_CHECK_FALSE_EXIT(del(), "Delete failed");

    ESP_UTILS_LOG_TRACE_EXIT_WITH_THIS();
}

/**
 * @brief 初始化 ILI9341 显示屏
 *
 * 执行显示屏的初始化操作,包括验证总线配置、创建底层驱动面板等。
 * 此方法只应在对象创建后调用一次。
 *
 * 初始化流程:
 * 1. 检查是否已初始化(防止重复初始化)
 * 2. 处理设备初始化配置(验证总线规格)
 * 3. 调用底层 C 驱动创建刷新面板
 * 4. 更新设备状态为 INIT
 *
 * @return true 初始化成功
 * @return false 初始化失败
 *
 * @note 调用此方法前,必须先配置好总线(SPI)和设备参数
 * @note 成功初始化后,还需调用 begin() 方法才能开始使用显示屏
 */
bool LCD_ILI9341::init()
{
    ESP_UTILS_LOG_TRACE_ENTER_WITH_THIS();

    // 检查是否已初始化,避免重复初始化
    ESP_UTILS_CHECK_FALSE_RETURN(!isOverState(State::INIT), false, "Already initialized");

    // 在初始化时处理设备配置
    // 验证总线类型和功能是否与 ILI9341 兼容
    ESP_UTILS_CHECK_FALSE_RETURN(processDeviceOnInit(_bus_specifications), false, "Process device on init failed");

    // 创建刷新面板(底层驱动结构)
    // 调用 C 驱动的 esp_lcd_new_panel_ili9341() 函数
    // 参数: 总线控制面板句柄、设备完整配置、输出面板句柄
    ESP_UTILS_CHECK_ERROR_RETURN(
        esp_lcd_new_panel_ili9341(
            getBus()->getControlPanelHandle(), getConfig().getDeviceFullConfig(), &refresh_panel
        ), false, "Create refresh panel failed"
    );
    ESP_UTILS_LOGD("Create refresh panel(@%p)", refresh_panel);

    // 更新设备状态为已初始化
    setState(State::INIT);

    ESP_UTILS_LOG_TRACE_EXIT_WITH_THIS();

    return true;
}

} // namespace esp_panel::drivers

#endif // ESP_PANEL_DRIVERS_LCD_ENABLE_ILI9341
