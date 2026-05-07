/*
 * SPDX-FileCopyrightText: 2024-2025 Espressif Systems (Shanghai) CO LTD
 *
 * SPDX-License-Identifier: Apache-2.0
 */

/**
 * @file esp_panel_lcd_factory.hpp
 * @brief LCD 设备工厂类，用于创建各种 LCD 驱动实例
 *
 * 此文件定义了 LCD_Factory 类，通过工厂模式支持多种 LCD 控制器驱动。
 * 包含以下 LCD 控制器驱动：
 * - AXS15231B
 * - EK79007, EK9716B
 * - GC9A01, GC9B71, GC9503
 * - HX8399
 * - ILI9341, ILI9881C
 * - JD9165, JD9365
 * - NV3022B
 * - SH8601
 * - SPD2010
 * - ST7262, ST7701, ST7703, ST7789
 * - ST7796, ST77903, ST77916, ST77922
 */
#pragma once

#include <unordered_map>
#include <memory>
#include <string>
#include "esp_panel_lcd.hpp"
#include "esp_panel_lcd_axs15231b.hpp"
#include "esp_panel_lcd_ek9716b.hpp"
#include "esp_panel_lcd_ek79007.hpp"
#include "esp_panel_lcd_gc9a01.hpp"
#include "esp_panel_lcd_gc9b71.hpp"
#include "esp_panel_lcd_gc9503.hpp"
#include "esp_panel_lcd_hx8399.hpp"
#include "esp_panel_lcd_ili9881c.hpp"
#include "esp_panel_lcd_ili9341.hpp"
#include "esp_panel_lcd_jd9165.hpp"
#include "esp_panel_lcd_jd9365.hpp"
#include "esp_panel_lcd_nv3022b.hpp"
#include "esp_panel_lcd_sh8601.hpp"
#include "esp_panel_lcd_spd2010.hpp"
#include "esp_panel_lcd_st7262.hpp"
#include "esp_panel_lcd_st7701.hpp"
#include "esp_panel_lcd_st7703.hpp"
#include "esp_panel_lcd_st7789.hpp"
#include "esp_panel_lcd_st7796.hpp"
#include "esp_panel_lcd_st77903.hpp"
#include "esp_panel_lcd_st77916.hpp"
#include "esp_panel_lcd_st77922.hpp"

namespace esp_panel::drivers {

/**
 * @brief 用于创建 LCD 设备实例的工厂类
 *
 * 此类通过工厂模式提供了统一的接口来创建各种不同类型的 LCD 驱动实例。
 * 支持通过字符串名称动态创建对应的 LCD 控制器驱动，避免了用户直接依赖具体驱动类。
 *
 * 使用示例：
 * @code
 * BusFactory::Config bus_config = {...};
 * LCD::Config lcd_config = {...};
 * auto lcd = LCD_Factory::create("ILI9341", bus_config, lcd_config);
 * @endcode
 */
class LCD_Factory {
public:
    /**
     * @brief LCD 设备构造函数的函数指针类型
     *
     * 定义了用于创建 LCD 设备实例的函数签名。
     * 所有 LCD 驱动类的构造函数都必须符合此签名。
     *
     * @param[in] bus_config 总线配置
     * @param[in] lcd_config LCD 设备配置
     *
     * @return 创建的 LCD 设备的共享指针
     */
    using FunctionDeviceConstructor = std::shared_ptr<LCD> (*)(
                                          const BusFactory::Config &bus_config, const LCD::Config &lcd_config
                                      );

    /**
     * @brief 创建新的 LCD 设备实例
     *
     * 根据提供的设备名称创建对应的 LCD 驱动实例。
     * 这是工厂模式的核心方法，通过名称查找对应的构造函数并创建实例。
     *
     * @param[in] name 要创建的 LCD 设备名称（如 "ILI9341", "ST7789" 等）
     * @param[in] bus_config 总线配置，包括总线类型、引脚配置等
     * @param[in] lcd_config LCD 配置，包括分辨率、色深、厂商初始化命令等
     *
     * @return 如果成功则返回创建的 LCD 设备的共享指针，失败则返回 nullptr
     *
     * @note 这是一个静态工厂方法，根据提供的名称创建 LCD 设备实例
     * @note 如果名称不存在于注册表中，将返回 nullptr
     */
    static std::shared_ptr<LCD> create(
        utils::string name, const BusFactory::Config &bus_config, const LCD::Config &lcd_config
    );

private:
    /**
     * @brief LCD 设备名称到其构造函数的映射表
     *
     * 此静态映射表将设备名称（如 "ILI9341"）映射到对应的构造函数指针。
     * 工厂类通过查找此表来确定应该调用哪个构造函数。
     *
     * 映射在编译时通过模板自动生成，所有包含的 LCD 驱动都会自动注册到此表中。
     */
    static const utils::unordered_map<utils::string, FunctionDeviceConstructor> _name_function_map;
};

} // namespace esp_panel::drivers
