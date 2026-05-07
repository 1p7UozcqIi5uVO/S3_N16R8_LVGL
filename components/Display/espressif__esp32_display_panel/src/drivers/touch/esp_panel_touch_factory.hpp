/*
 * SPDX-FileCopyrightText: 2024-2025 Espressif Systems (Shanghai) CO LTD
 *
 * SPDX-License-Identifier: Apache-2.0
 */
#pragma once

#include <unordered_map>
#include <memory>
#include <string>
#include "esp_panel_touch_conf_internal.h"
#include "esp_panel_touch.hpp"
#include "esp_panel_touch_axs15231b.hpp"
#include "esp_panel_touch_chsc6540.hpp"
#include "esp_panel_touch_cst816s.hpp"
#include "esp_panel_touch_cst820.hpp"
#include "esp_panel_touch_ft5x06.hpp"
#include "esp_panel_touch_gt911.hpp"
#include "esp_panel_touch_gt1151.hpp"
#include "esp_panel_touch_spd2010.hpp"
#include "esp_panel_touch_st1633.hpp"
#include "esp_panel_touch_st7123.hpp"
#include "esp_panel_touch_stmpe610.hpp"
#include "esp_panel_touch_tt21100.hpp"
#include "esp_panel_touch_xpt2046.hpp"

namespace esp_panel::drivers {

/**
 * @brief 触摸屏设备工厂类
 *
 * 本类实现工厂模式,用于根据设备名称创建不同类型的触摸屏设备。
 * 通过统一的接口创建触摸设备,无需直接实例化具体的触摸控制器类。
 *
 * 支持的触摸控制器类型:
 * - AXS15231B: 旭耀(AXS)系列的触摸控制器
 * - CHSC6540: 芯海(CHSC)系列的电容触摸控制器
 * - CST816S: 汇顶(CST)系列的电容触摸控制器,支持小尺寸屏幕
 * - CST820: 汇顶(CST)系列的电容触摸控制器
 * - FT5x06: 汇顶(FocalTech)系列的电容触摸控制器,包括FT5206/FT5306/FT5406等
 * - GT911: 汇顶(Goodix)系列的电容触摸控制器,支持多点触控
 * - GT1151: 汇顶(Goodix)系列的电容触摸控制器
 * - SPD2010: 灵动(SPD)系列的电容触摸控制器
 * - ST1633: 矽创(Sitronix)系列的电阻触摸控制器
 * - ST7123: 矽创(Sitronix)系列的电容触摸控制器
 * - STMPE610: 意法半导体(ST)系列的电阻触摸控制器
 * - TT21100: 新思(Synaptics)系列的电容触摸控制器
 * - XPT2046: 汇顶(XPT)系列的电阻触摸控制器,常用于ILI9341配套
 */
class TouchFactory {
public:
    /**
     * @brief 设备创建函数指针类型
     *
     * 定义用于创建触摸设备实例的函数指针类型。每个具体的触摸控制器类
     * 都需要实现符合此签名的静态创建函数。
     *
     * @param[in] bus_config 总线配置(SPI/I2C等总线的初始化参数)
     * @param[in] touch_config 触摸设备配置(分辨率、中断引脚等)
     * @return 指向创建的触摸设备实例的智能指针(shared_ptr),创建失败返回nullptr
     */
    using FunctionCreateDevice = std::shared_ptr<Touch> (*)(
                                     const BusFactory::Config &bus_config, const Touch::Config &touch_config
                                 );

    /**
     * @brief 创建触摸屏设备实例
     *
     * 根据设备名称创建对应的触摸屏设备实例。此方法使用工厂模式,
     * 通过查找注册表中的创建函数来实例化具体的触摸控制器类。
     *
     * 使用示例:
     * @code
     * auto touch = TouchFactory::create("GT911", bus_config, touch_config);
     * if (touch) {
     *     touch->init();
     *     touch->begin();
     * }
     * @endcode
     *
     * @param[in] name 设备名称标识符(如"GT911"、"XPT2046"等,不区分大小写)
     * @param[in] bus_config 总线配置(SPI/I2C等总线的初始化参数)
     * @param[in] touch_config 触摸设备配置(分辨率、中断引脚、复位引脚等)
     * @return 指向创建的触摸设备实例的智能指针(shared_ptr),创建失败返回nullptr
     * @note 调用此函数前,总线指针必须有效且已初始化
     */
    static std::shared_ptr<Touch> create(
        utils::string name, const BusFactory::Config &bus_config, const Touch::Config &touch_config
    );

private:
    /**
     * @brief 设备名称与创建函数的映射表
     *
     * 静态映射表,存储触摸设备名称与其对应创建函数之间的映射关系。
     * 每个支持的触摸控制器都必须在此映射表中注册。
     *
     * 映射表结构:
     * - 键: 触摸设备名称字符串(如"GT911"、"XPT2046"等)
     * - 值: 指向对应触摸控制器类静态创建函数的函数指针
     *
     * 工厂模式实现:
     * 当调用create()方法时,会在此映射表中查找设备名称,
     * 然后调用对应的创建函数来实例化设备对象。
     */
    static const utils::unordered_map<utils::string, FunctionCreateDevice> _name_function_map;
};

} // namespace esp_panel::drivers
