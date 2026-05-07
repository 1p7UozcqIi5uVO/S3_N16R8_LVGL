/*
 * SPDX-FileCopyrightText: 2023-2025 Espressif Systems (Shanghai) CO LTD
 *
 * SPDX-License-Identifier: Apache-2.0
 */

#pragma once

#include "esp_panel_lcd_conf_internal.h"
#include "esp_panel_lcd.hpp"

namespace esp_panel::drivers {

/**
 * @brief ILI9341 显示控制器驱动类
 *
 * 本类封装了 ILI9341 LCD 控制器的驱动功能,继承自 LCD 基类。
 * ILI9341 是一款广泛使用的 240x320 像素 TFT LCD 控制器,
 * 支持 SPI 接口,支持 16 位(RGB565)和 18 位(RGB666)颜色深度。
 *
 * 主要特性:
 * - 分辨率: 240x320 像素(QVGA)
 * - 接口: SPI (Serial Peripheral Interface)
 * - 颜色深度: 支持 RGB565(16位)和 RGB666(18位)
 * - 显示方向: 支持横屏/竖屏切换,支持镜像翻转
 * - 刷新率: 最高约 60Hz(取决于 SPI 速度)
 *
 * 使用流程:
 * 1. 创建 LCD_ILI9341 对象(配置总线、分辨率、颜色位深等)
 * 2. 调用 init() 初始化设备
 * 3. 调用 begin() 启动显示
 * 4. 使用基类提供的方法绘制内容(drawBitmap, fillRect等)
 * 5. 使用完毕后调用 del() 释放资源
 */
class LCD_ILI9341: public LCD {
public:
    /**
     * @brief ILI9341 LCD 控制器的默认基本属性
     *
     * 定义 ILI9341 的设备名称,用于设备识别和调试。
     */
    static constexpr BasicAttributes BASIC_ATTRIBUTES_DEFAULT = {
        .name = "ILI9341",
    };

    /**
     * @brief 使用独立参数构造 LCD 设备
     *
     * 通过分别指定每个参数来创建 ILI9341 LCD 设备实例。
     * 此构造函数适用于需要精细控制每个参数的场景。
     *
     * @param[in] bus 总线接口,用于与 LCD 设备通信(如 SPI 总线)
     * @param[in] width 面板宽度(水平方向,单位:像素),ILI9341 通常为 240
     * @param[in] height 面板高度(垂直方向,单位:像素),ILI9341 通常为 320
     * @param[in] color_bits 颜色深度,单位:位/像素(16 表示 RGB565,18 表示 RGB666)
     * @param[in] rst_io 复位 GPIO 引脚编号(-1 表示不使用)
     *
     * @note 此构造函数对大多数配置参数使用默认值,可以使用 config*() 系列函数自定义
     * @note 不同厂家的初始化命令可能不同,请咨询 LCD 供应商并使用 `configVendorCommands()` 配置
     *
     * 使用示例:
     * @code
     * auto spi_bus = new BusSPI(bus_config);
     * auto lcd = new LCD_ILI9341(spi_bus, 240, 320, 16, -1);
     * lcd->init();
     * lcd->begin();
     * @endcode
     */
    LCD_ILI9341(Bus *bus, int width, int height, int color_bits, int rst_io):
        LCD(BASIC_ATTRIBUTES_DEFAULT, bus, width, height, color_bits, rst_io)
    {
    }

    /**
     * @brief 使用完整配置结构构造 LCD 设备
     *
     * 通过配置结构体创建 ILI9341 LCD 设备实例。
     * 此构造函数适用于需要使用复杂配置参数的场景。
     *
     * @param[in] bus 总线接口,用于与 LCD 设备通信(如 SPI 总线)
     * @param[in] config 完整的 LCD 配置结构,包含所有可配置参数
     *
     * @note 不同厂家的初始化命令可能不同,请咨询 LCD 供应商
     *
     * 使用示例:
     * @code
     * LCD::Config lcd_config;
     * lcd_config.reset_gpio_num = -1;
     * auto spi_bus = new BusSPI(bus_config);
     * auto lcd = new LCD_ILI9341(spi_bus, lcd_config);
     * lcd->init();
     * lcd->begin();
     * @endcode
     */
    LCD_ILI9341(Bus *bus, const Config &config):
        LCD(BASIC_ATTRIBUTES_DEFAULT, bus, config)
    {
    }

    /**
     * @brief 使用总线配置和设备配置构造 LCD 设备
     *
     * 通过分别指定总线配置和 LCD 配置来创建设备实例。
     * 此构造函数会自动创建新的总线实例,无需手动创建总线对象。
     *
     * @param[in] bus_config 总线配置,包含总线类型(SPI/I2C等)、引脚定义、时钟频率等
     * @param[in] lcd_config LCD 配置,包含分辨率、颜色深度、复位引脚等
     *
     * @note 此构造函数会使用提供的总线配置自动创建新的总线实例
     * @note 不同厂家的初始化命令可能不同,请咨询 LCD 供应商
     *
     * 使用示例:
     * @code
     * BusFactory::Config bus_config;
     * bus_config.spi.clk_src = SPI_CLK_SRC_DEFAULT;
     * bus_config.spi.host = SPI2_HOST;
     * // ... 其他总线配置
     *
     * LCD::Config lcd_config;
     * lcd_config.reset_gpio_num = -1;
     * // ... 其他 LCD 配置
     *
     * auto lcd = new LCD_ILI9341(bus_config, lcd_config);
     * lcd->init();
     * lcd->begin();
     * @endcode
     */
    LCD_ILI9341(const BusFactory::Config &bus_config, const Config &lcd_config):
        LCD(BASIC_ATTRIBUTES_DEFAULT, bus_config, lcd_config)
    {
    }

    /**
     * @brief 销毁 LCD 设备并释放资源
     *
     * 析构函数会在对象销毁时自动调用,释放所有分配的资源,
     * 包括底层驱动的面板句柄和总线资源。
     *
     * @note 如果需要在析构前手动释放资源,可以调用 del() 方法
     * @note 析构函数是线程安全的
     */
    ~LCD_ILI9341() override;

    /**
     * @brief 初始化 LCD 设备
     *
     * 执行 ILI9341 控制器的初始化操作,包括验证总线配置、
     * 创建底层驱动面板、设置显示参数等。
     *
     * @return `true` 初始化成功
     * @return `false` 初始化失败
     *
     * @note 此函数必须在总线接口初始化后才能调用
     * @note 此函数内部会调用 `esp_lcd_new_panel_ili9341()` 创建面板句柄
     * @note 初始化成功后,还需调用 begin() 方法才能开始使用显示屏
     * @note 此函数应该只调用一次,重复调用会返回 false
     *
     * 使用流程:
     * @code
     * auto lcd = new LCD_ILI9341(bus, 240, 320, 16, -1);
     * if (!lcd->init()) {
     *     ESP_LOGE("LCD", "Init failed");
     *     return;
     * }
     * if (!lcd->begin()) {
     *     ESP_LOGE("LCD", "Begin failed");
     *     return;
     * }
     * // 现在可以使用 LCD 进行绘制操作了
     * @endcode
     */
    bool init() override;

    /**
     * @brief 向后兼容的别名构造函数
     *
     * 此构造函数保留用于向后兼容旧版本代码。
     * 不建议在新代码中使用,请使用其他构造函数。
     *
     * @param[in] bus 总线接口
     * @param[in] color_bits 颜色深度(默认 0 表示未指定)
     * @param[in] rst_io 复位引脚(默认 -1 表示不使用)
     *
     * @deprecated 请使用其他构造函数代替
     */
    [[deprecated("Use other constructor instead")]]
    LCD_ILI9341(Bus *bus, uint8_t color_bits = 0, int rst_io = -1): LCD_ILI9341(bus, 0, 0, color_bits, rst_io)
    {
    }

private:
    /**
     * @brief 总线规格映射表(静态成员)
     *
     * 定义 ILI9341 支持的总线类型和功能特性。
     * 此映射表用于在初始化时验证用户配置的兼容性。
     *
     * 映射表内容(在 .cpp 文件中定义):
     * - SPI 总线: 支持 RGB565/RGB666 颜色格式,
     *   支持颜色反转、X/Y轴镜像、XY交换、显示开关等功能
     */
    static const BasicBusSpecificationMap _bus_specifications;
};

} // namespace esp_panel::drivers

/**
 * @brief 向后兼容的类型别名
 *
 * 此类型别名保留用于向后兼容旧版本代码。
 * 在旧版本中,类名为 ESP_PanelLcd_ILI9341,现在统一为 esp_panel::drivers::LCD_ILI9341。
 *
 * @deprecated 请使用 `esp_panel::drivers::LCD_ILI9341` 代替
 *
 * 旧代码示例:
 * @code
 * ESP_PanelLcd_ILI9341 *lcd = new ESP_PanelLcd_ILI9341(...);  // 不推荐
 * @endcode
 *
 * 新代码示例:
 * @code
 * auto lcd = new esp_panel::drivers::LCD_ILI9341(...);  // 推荐
 * // 或
 * using namespace esp_panel::drivers;
 * auto lcd = new LCD_ILI9341(...);
 * @endcode
 */
using ESP_PanelLcd_ILI9341 [[deprecated("Use `esp_panel::drivers::LCD_ILI9341` instead")]] =
    esp_panel::drivers::LCD_ILI9341;
