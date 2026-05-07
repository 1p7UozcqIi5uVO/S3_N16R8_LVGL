/*
 * SPDX-FileCopyrightText: 2024 Espressif Systems (Shanghai) CO LTD
 *
 * SPDX-License-Identifier: Apache-2.0
 */
/**
 * @file esp_display_panel.hpp
 * @brief ESP Display Panel 库的主头文件
 *
 * 此头文件是 ESP Display Panel 库的统一入口点，包含了所有核心功能的头文件。
 * 开发者只需包含此文件即可访问整个显示面板库的所有功能。
 *
 * 主要功能模块：
 * - 总线接口（SPI、I2C、RGB、MIPI-DSI等）
 * - LCD 显示驱动（ILI9341、ST7789等多种控制器）
 * - 触摸驱动（电阻式、电容式触摸）
 * - 背光控制（PWM、GPIO）
 * - IO 扩展器控制
 * - 开发板级配置
 */
#pragma once

/* ========== 基础类型和配置 ========== */

/**
 * @brief 包含库中使用的所有基本类型定义
 *
 * 内容包括：
 * - 通用枚举类型（总线类型、驱动类型等）
 * - 错误码定义
 * - 基础数据结构
 * - 常量定义
 */
#include "esp_panel_types.h"

/**
 * @brief 包含库的版本信息
 *
 * 内容包括：
 * - 主版本号（Major）
 * - 次版本号（Minor）
 * - 修订号（Patch）
 * - 版本字符串
 * - 版本比较宏
 */
#include "esp_panel_versions.h"

/**
 * @brief 包含库的内部配置
 *
 * 内容包括：
 * - 编译时开关（启用/禁用特定驱动）
 * - 默认配置值
 * - 平台相关配置
 * - 性能调优选项
 */
#include "esp_panel_conf_internal.h"

/* ========== 工具类 ========== */

/**
 * @brief 包含 C++ 工具类和辅助函数
 *
 * 内容包括：
 * - 字符串工具类（自定义 string 实现）
 * - 向量工具类（自定义 vector 实现）
 * - 映射工具类（自定义 map 实现）
 * - 智能指针包装器
 * - 日志宏和辅助函数
 * - 调试和测试工具
 *
 * 这些工具主要用于替代标准库，减少依赖和代码体积
 */
#include "utils/esp_panel_utils_cxx.hpp"

/* ========== 驱动程序 ========== */

/**
 * @brief 包含总线接口工厂类
 *
 * 内容包括：
 * - Bus 基类：所有总线接口的抽象基类
 * - BusSPI：SPI 总线接口（支持 4 线和 3 线 SPI）
 * - BusI2C：I2C 总线接口
 * - BusRGB：RGB 并行接口
 * - BusQSPI：QSPI 总线接口
 * - BusMIPI_DSI：MIPI-DSI 显示接口
 * - BusFactory：工厂类，用于创建和配置总线
 *
 * 用途：提供与显示面板和触摸设备通信的底层接口
 */
#include "drivers/bus/esp_panel_bus_factory.hpp"

/**
 * @brief 包含 LCD 显示驱动工厂类
 *
 * 内容包括：
 * - LCD 基类：所有 LCD 驱动的抽象基类
 * - LCD_ILI9341：ILI9341 LCD 控制器驱动
 * - LCD_ST7789：ST7789 LCD 控制器驱动
 * - LCD_GC9A01：GC9A01 LCD 控制器驱动
 * - 等几十种其他 LCD 控制器驱动
 * - LCDFactory：工厂类，用于创建特定 LCD 驱动
 *
 * 用途：控制各种 LCD 显示面板，包括初始化、绘制、坐标变换等
 */
#include "drivers/lcd/esp_panel_lcd_factory.hpp"

/**
 * @brief 包含触摸驱动工厂类
 *
 * 内容包括：
 * - Touch 基类：所有触摸驱动的抽象基类
 * - TouchGT911：GT911 电容触摸驱动
 * - TouchFT5206：FT5206 电容触摸驱动
 * - TouchXPT2046：XPT2046 电阻触摸驱动
 * - 等其他触摸控制器驱动
 * - TouchFactory：工厂类，用于创建特定触摸驱动
 *
 * 用途：读取触摸事件，支持单点/多点触控，提供触摸坐标
 */
#include "drivers/touch/esp_panel_touch_factory.hpp"

/**
 * @brief 包含背光驱动工厂类
 *
 * 内容包括：
 * - Backlight 基类：所有背光驱动的抽象基类
 * - BacklightPWM：基于 PWM 的背光控制（支持 LEDC）
 * - BacklightGPIO：基于 GPIO 的简单背光开关
 * - BacklightDCDC：基于 DC-DC 的背光控制
 * - BacklightFactory：工厂类，用于创建背光驱动
 *
 * 用途：控制 LCD 面板的背光亮度（0-100%）或开关
 */
#include "drivers/backlight/esp_panel_backlight_factory.hpp"

/**
 * @brief 包含 IO 扩展器驱动工厂类
 *
 * 内容包括：
 * - IO_Expander 基类：所有 IO 扩展器的抽象基类
 * - IO_Expander_PCA9555：PCA9555 IO 扩展器驱动
 * - IO_Expander_PCA9557：PCA9557 IO 扩展器驱动
 * - 等其他 IO 扩展器芯片驱动
 * - IO_ExpanderFactory：工厂类，用于创建 IO 扩展器
 *
 * 用途：通过 I2C 扩展 GPIO 数量，用于控制 LCD 复位、触摸中断等信号
 */
#include "drivers/io_expander/esp_panel_io_expander_factory.hpp"

/* ========== 开发板配置 ========== */

/**
 * @brief 包含开发板级配置类
 *
 * 内容包括：
 * - ESP_PanelBoard 类：统一管理整个开发板上的显示面板系统
 * - 自动配置：根据开发板型号自动配置 LCD、触摸、背光等
 * - 设备管理：管理 LCD、触摸、背光、总线等设备实例
 * - 初始化流程：按正确顺序初始化所有设备
 *
 * 用途：
 * - 提供简化的 API，快速启动显示面板系统
 * - 自动处理设备间的依赖关系
 * - 支持多种 ESP 开发板的预配置
 *
 * 使用示例：
 * @code
 * ESP_PanelBoard board;
 * board.init();
 * board.begin();
 * @endcode
 */
#include "board/esp_panel_board.hpp"
