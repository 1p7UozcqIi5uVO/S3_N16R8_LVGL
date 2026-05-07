/*
 * SPDX-FileCopyrightText: 2023-2025 Espressif Systems (Shanghai) CO LTD
 *
 * SPDX-License-Identifier: Apache-2.0
 */
/**
 * @file   esp_panel_board_custom_conf.h
 * @brief  自定义 ESP 开发板配置文件
 * @author
 * @link
 *
 * 本文件包含使用 ESP Panel 的自定义开发板所需的所有配置。
 * 用户可以根据硬件设计修改这些配置。
 */

#pragma once

// *INDENT-OFF*

/**
 * @brief 启用自定义开发板配置的标志 (0/1)
 *
 * 设置为 `1` 启用自定义开发板配置,`0` 禁用
 */
#define ESP_PANEL_BOARD_DEFAULT_USE_CUSTOM (0)

#if ESP_PANEL_BOARD_DEFAULT_USE_CUSTOM
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////// 请更新以下宏以配置通用参数 /////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/**
 * @brief 开发板名称 (格式: "制造商:型号")
 */
#define ESP_PANEL_BOARD_NAME "Custom:ILI"

/**
 * @brief 面板分辨率配置(单位:像素)
 */
#define ESP_PANEL_BOARD_WIDTH (240)  // 面板宽度(水平方向,单位:像素)
#define ESP_PANEL_BOARD_HEIGHT (320) // 面板高度(垂直方向,单位:像素)

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////// 请更新以下宏以配置 LCD 面板 //////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/**
 * @brief LCD 面板配置标志 (0/1)
 *
 * 设置为 `1` 启用 LCD 面板支持,`0` 禁用
 */
#define ESP_PANEL_BOARD_USE_LCD (1)

#if ESP_PANEL_BOARD_USE_LCD
/**
 * @brief LCD 控制器选择
 *
 * 支持的控制器:
 * - `AXS15231B`
 * - `EK9716B`, `EK79007`
 * - `GC9A01`, `GC9B71`, `GC9503`
 * - `HX8399`
 * - `ILI9341`, `ILI9881C`
 * - `JD9165`, `JD9365`
 * - `NV3022B`
 * - `SH8601`
 * - `SPD2010`
 * - `ST7262`, `ST7701`, `ST7703`, `ST7789`, `ST7796`, `ST77903`, `ST77916`, `ST77922`
 */
#define ESP_PANEL_BOARD_LCD_CONTROLLER ST7796

/**
 * @brief LCD 总线类型选择
 *
 * 支持的总线类型:
 * - `ESP_PANEL_BUS_TYPE_SPI`
 * - `ESP_PANEL_BUS_TYPE_QSPI`
 * - `ESP_PANEL_BUS_TYPE_RGB` (仅 ESP32-S3)
 * - `ESP_PANEL_BUS_TYPE_MIPI_DSI` (仅 ESP32-P4)
 */
#define ESP_PANEL_BOARD_LCD_BUS_TYPE (ESP_PANEL_BUS_TYPE_SPI)

#if (ESP_PANEL_BOARD_LCD_BUS_TYPE == ESP_PANEL_BUS_TYPE_SPI) || \
    (ESP_PANEL_BOARD_LCD_BUS_TYPE == ESP_PANEL_BUS_TYPE_QSPI)
/**
 * 如果设置为1，总线将跳过初始化相应的主机。用户需要提前初始化主机。
 *
 * 对于由本库创建的驱动程序，即使它们使用相同的主机，主机也只会被初始化一次。
 * 因此，无需将该宏设置为`1`。对于其他驱动程序（如`Wire`），请将该宏设置为`1`，
 * 以确保主机只被初始化一次。
 */
#define ESP_PANEL_BOARD_LCD_BUS_SKIP_INIT_HOST (0) // 0/1. 通常设置为0
#endif

/**
 * @brief LCD总线参数配置
 *
 * 根据所选的总线类型配置参数。其他总线类型的参数将被忽略。
 * 有关详细的参数说明，请参见：
 * https://docs.espressif.com/projects/esp-idf/en/v5.3.1/esp32s3/api-reference/peripherals/lcd/index.html
 * https://docs.espressif.com/projects/esp-iot-solution/en/latest/display/lcd/index.html
 */
#if ESP_PANEL_BOARD_LCD_BUS_TYPE == ESP_PANEL_BUS_TYPE_SPI

/**
 * @brief SPI总线
 */
/* 通用配置 */
#define ESP_PANEL_BOARD_LCD_SPI_HOST_ID (2) // 通常设置为1
#if !ESP_PANEL_BOARD_LCD_BUS_SKIP_INIT_HOST
/* 主机配置 */
#define ESP_PANEL_BOARD_LCD_SPI_IO_SCK (18)  // SPI时钟引脚
#define ESP_PANEL_BOARD_LCD_SPI_IO_MOSI (19) // SPI主出从入引脚
#define ESP_PANEL_BOARD_LCD_SPI_IO_MISO (21) // SPI主入从出引脚，如果不使用则设置为-1
#endif                                       // ESP_PANEL_BOARD_LCD_BUS_SKIP_INIT_HOST
/* 面板配置 */
#define ESP_PANEL_BOARD_LCD_SPI_IO_CS (4)                 // SPI片选引脚，如果不使用则设置为-1
#define ESP_PANEL_BOARD_LCD_SPI_IO_DC (5)                 // 数据/命令选择引脚
#define ESP_PANEL_BOARD_LCD_SPI_MODE (0)                  // SPI模式0-3，通常设置为0
#define ESP_PANEL_BOARD_LCD_SPI_CLK_HZ (20 * 1000 * 1000) // SPI时钟频率，应为80MHz的整数除数，通常设置为40MHz
#define ESP_PANEL_BOARD_LCD_SPI_CMD_BITS (8)              // 命令位宽：8位命令
#define ESP_PANEL_BOARD_LCD_SPI_PARAM_BITS (8)            // 参数位宽：8位参数
#elif ESP_PANEL_BOARD_LCD_BUS_TYPE == ESP_PANEL_BUS_TYPE_QSPI

/**
 * @brief QSPI总线
 */
/* 通用配置 */
#define ESP_PANEL_BOARD_LCD_QSPI_HOST_ID (1) // 通常设置为1
#if !ESP_PANEL_BOARD_LCD_BUS_SKIP_INIT_HOST
/* 主机配置 */
#define ESP_PANEL_BOARD_LCD_QSPI_IO_SCK (9)                // QSPI时钟引脚
#define ESP_PANEL_BOARD_LCD_QSPI_IO_DATA0 (10)             // QSPI数据线0
#define ESP_PANEL_BOARD_LCD_QSPI_IO_DATA1 (11)             // QSPI数据线1
#define ESP_PANEL_BOARD_LCD_QSPI_IO_DATA2 (12)             // QSPI数据线2
#define ESP_PANEL_BOARD_LCD_QSPI_IO_DATA3 (13)             // QSPI数据线3
#endif                                                     // ESP_PANEL_BOARD_LCD_BUS_SKIP_INIT_HOST
/* 面板配置 */
#define ESP_PANEL_BOARD_LCD_QSPI_IO_CS (5)                 // QSPI片选引脚，如果不使用则设置为-1
#define ESP_PANEL_BOARD_LCD_QSPI_MODE (0)                  // QSPI模式0-3，通常设置为0
#define ESP_PANEL_BOARD_LCD_QSPI_CLK_HZ (40 * 1000 * 1000) // QSPI时钟频率，应为80MHz的整数除数，通常设置为40MHz
#define ESP_PANEL_BOARD_LCD_QSPI_CMD_BITS (32)             // 命令位宽，通常设置为32
#define ESP_PANEL_BOARD_LCD_QSPI_PARAM_BITS (8)            // 参数位宽，通常设置为8

#elif ESP_PANEL_BOARD_LCD_BUS_TYPE == ESP_PANEL_BUS_TYPE_RGB

/**
 * @brief RGB总线
 */
/**
 * 如果使用不包含"3线SPI"接口的简单"RGB"接口，则设置为0。
 */
#define ESP_PANEL_BOARD_LCD_RGB_USE_CONTROL_PANEL (1) // 0/1. 通常设置为1

#if ESP_PANEL_BOARD_LCD_RGB_USE_CONTROL_PANEL
/* 控制面板配置 (3线SPI) */
#define ESP_PANEL_BOARD_LCD_RGB_SPI_IO_CS (0)                                // SPI片选引脚
#define ESP_PANEL_BOARD_LCD_RGB_SPI_IO_SCK (1)                               // SPI时钟引脚
#define ESP_PANEL_BOARD_LCD_RGB_SPI_IO_SDA (2)                               // SPI数据引脚
#define ESP_PANEL_BOARD_LCD_RGB_SPI_CS_USE_EXPNADER (0)                      // 如果信号由IO扩展器控制则设置为1
#define ESP_PANEL_BOARD_LCD_RGB_SPI_SCL_USE_EXPNADER (0)                     // 如果信号由IO扩展器控制则设置为1
#define ESP_PANEL_BOARD_LCD_RGB_SPI_SDA_USE_EXPNADER (0)                     // 如果信号由IO扩展器控制则设置为1
#define ESP_PANEL_BOARD_LCD_RGB_SPI_MODE (0)                                 // SPI模式0-3，通常设置为0
#define ESP_PANEL_BOARD_LCD_RGB_SPI_CMD_BYTES (1)                            // 命令字节长度，通常设置为1
#define ESP_PANEL_BOARD_LCD_RGB_SPI_PARAM_BYTES (1)                          // 参数字节长度，通常设置为1
#define ESP_PANEL_BOARD_LCD_RGB_SPI_USE_DC_BIT (1)                           // 0/1. 是否使用DC位，通常设置为1
#endif                                                                       // ESP_PANEL_BOARD_LCD_RGB_USE_CONTROL_PANEL
/* 刷新面板配置 (RGB) */
#define ESP_PANEL_BOARD_LCD_RGB_CLK_HZ (16 * 1000 * 1000)                    // RGB时钟频率(16MHz)
// 如需提高PCLK的上限，请参考：https://docs.espressif.com/projects/esp-faq/en/latest/software-framework/peripherals/lcd.html#how-can-i-increase-the-upper-limit-of-pclk-settings-on-esp32-s3-while-ensuring-normal-rgb-screen-display
#define ESP_PANEL_BOARD_LCD_RGB_HPW (10)                                     // 水平脉冲宽度
#define ESP_PANEL_BOARD_LCD_RGB_HBP (10)                                     // 水平后沿
#define ESP_PANEL_BOARD_LCD_RGB_HFP (20)                                     // 水平前沿
#define ESP_PANEL_BOARD_LCD_RGB_VPW (10)                                     // 垂直脉冲宽度
#define ESP_PANEL_BOARD_LCD_RGB_VBP (10)                                     // 垂直后沿
#define ESP_PANEL_BOARD_LCD_RGB_VFP (10)                                     // 垂直前沿
#define ESP_PANEL_BOARD_LCD_RGB_PCLK_ACTIVE_NEG (0)                          // 0: 上升沿有效, 1: 下降沿有效. 通常设置为0
                                                                             // 下表显示了数据宽度和像素位的有效组合：
                                                                             // ┏---------------------------------┳- -------------------------------┓
#define ESP_PANEL_BOARD_LCD_RGB_DATA_WIDTH (16)                              // |                16               |               8                 |
#define ESP_PANEL_BOARD_LCD_RGB_PIXEL_BITS (ESP_PANEL_LCD_COLOR_BITS_RGB565) // | ESP_PANEL_LCD_COLOR_BITS_RGB565 | ESP_PANEL_LCD_COLOR_BITS_RGB888 |
                                                                             // ┗---------------------------------┻---------------------------------┛
// 要理解RGB LCD的颜色格式，请参考：https://docs.espressif.com/projects/esp-iot-solution/en/latest/display/lcd/rgb_lcd.html#color-formats
#define ESP_PANEL_BOARD_LCD_RGB_BOUNCE_BUF_SIZE (ESP_PANEL_BOARD_WIDTH * 10) // 弹跳缓冲区大小(字节)
// 弹跳缓冲区用于避免ESP32-S3的屏幕漂移问题。通常设置为 `ESP_PANEL_BOARD_WIDTH * 10`
// 大小应满足 `size * N = LCD_width * LCD_height`，其中N是偶数。
// 更多详情请参考：https://github.com/esp-arduino-libs/ESP32_Display_Panel/blob/master/docs/FAQ.md#how-to-fix-screen-drift-issue-when-driving-rgb-lcd-with-esp32-s3
#define ESP_PANEL_BOARD_LCD_RGB_IO_HSYNC (46)                                // 水平同步信号引脚
#define ESP_PANEL_BOARD_LCD_RGB_IO_VSYNC (3)                                 // 垂直同步信号引脚
#define ESP_PANEL_BOARD_LCD_RGB_IO_DE (17)                                   // 数据使能引脚，如果不使用则设置为-1
#define ESP_PANEL_BOARD_LCD_RGB_IO_PCLK (9)                                  // 像素时钟引脚
#define ESP_PANEL_BOARD_LCD_RGB_IO_DISP (-1)                                 // 显示使能引脚，如果不使用则设置为-1，通常设置为-1

// 下表显示了ESP GPIO到LCD数据引脚的映射，
// 针对不同的数据宽度和颜色格式：
// ┏------┳- ------------┳--------------------------┓
// | ESP: | 8-bit RGB888 |      16-bit RGB565       |
// |------|--------------|--------------------------|
// | LCD: |    RGB888    | RGB565 | RGB666 | RGB888 |
// ┗------|--------------|--------|--------|--------|
#define ESP_PANEL_BOARD_LCD_RGB_IO_DATA0 (10)                                //        |      D0      |   B0   |  B0-1  |   B0-3 |
#define ESP_PANEL_BOARD_LCD_RGB_IO_DATA1 (11)                                //        |      D1      |   B1   |  B2    |   B4   |
#define ESP_PANEL_BOARD_LCD_RGB_IO_DATA2 (12)                                //        |      D2      |   B2   |  B3    |   B5   |
#define ESP_PANEL_BOARD_LCD_RGB_IO_DATA3 (13)                                //        |      D3      |   B3   |  B4    |   B6   |
#define ESP_PANEL_BOARD_LCD_RGB_IO_DATA4 (14)                                //        |      D4      |   B4   |  B5    |   B7   |
#define ESP_PANEL_BOARD_LCD_RGB_IO_DATA5 (21)                                //        |      D5      |   G0   |  G0    |   G0-2 |
#define ESP_PANEL_BOARD_LCD_RGB_IO_DATA6 (47)                                //        |      D6      |   G1   |  G1    |   G3   |
#define ESP_PANEL_BOARD_LCD_RGB_IO_DATA7 (48)                                //        |      D7      |   G2   |  G2    |   G4   |
#if ESP_PANEL_BOARD_LCD_RGB_DATA_WIDTH > 8                                   //        ┗--------------┫--------|--------|--------|
#define ESP_PANEL_BOARD_LCD_RGB_IO_DATA8 (45)                                //                       |   G3   |  G3    |   G5   |
#define ESP_PANEL_BOARD_LCD_RGB_IO_DATA9 (38)                                //                       |   G4   |  G4    |   G6   |
#define ESP_PANEL_BOARD_LCD_RGB_IO_DATA10 (39)                               //                       |   G5   |  G5    |   G7   |
#define ESP_PANEL_BOARD_LCD_RGB_IO_DATA11 (40)                               //                       |   R0   |  R0-1  |   R0-3 |
#define ESP_PANEL_BOARD_LCD_RGB_IO_DATA12 (41)                               //                       |   R1   |  R2    |   R4   |
#define ESP_PANEL_BOARD_LCD_RGB_IO_DATA13 (42)                               //                       |   R2   |  R3    |   R5   |
#define ESP_PANEL_BOARD_LCD_RGB_IO_DATA14 (2)                                //                       |   R3   |  R4    |   R6   |
#define ESP_PANEL_BOARD_LCD_RGB_IO_DATA15 (1)                                //                       |   R4   |  R5    |   R7   |
                                                                             //                       ┗--------┻--------┻--------┛
#endif                                                                       // ESP_PANEL_BOARD_LCD_RGB_DATA_WIDTH

#elif ESP_PANEL_BOARD_LCD_BUS_TYPE == ESP_PANEL_BUS_TYPE_MIPI_DSI

/**
 * @brief MIPI DSI总线
 */
/* 主机配置 */
#define ESP_PANEL_BOARD_LCD_MIPI_DSI_LANE_NUM (2)          // ESP32-P4支持1或2条通道
#define ESP_PANEL_BOARD_LCD_MIPI_DSI_LANE_RATE_MBPS (1000) // 单通道比特率，应查看LCD驱动IC
                                                           // 数据手册了解支持的通道速率。不同的
                                                           // 颜色格式(RGB565/RGB888)可能有不同的
                                                           // 通道比特率要求。
                                                           // ESP32-P4支持最高1500Mbps
/* 刷新面板配置 (DPI) */
#define ESP_PANEL_BOARD_LCD_MIPI_DPI_CLK_MHZ (52)          // DPI时钟频率(52MHz)
#define ESP_PANEL_BOARD_LCD_MIPI_DPI_PIXEL_BITS (ESP_PANEL_LCD_COLOR_BITS_RGB565)
// ESP_PANEL_LCD_COLOR_BITS_RGB565/RGB666/RGB888
#define ESP_PANEL_BOARD_LCD_MIPI_DPI_HPW (10)   // 水平脉冲宽度
#define ESP_PANEL_BOARD_LCD_MIPI_DPI_HBP (160)  // 水平后沿
#define ESP_PANEL_BOARD_LCD_MIPI_DPI_HFP (160)  // 水平前沿
#define ESP_PANEL_BOARD_LCD_MIPI_DPI_VPW (1)    // 垂直脉冲宽度
#define ESP_PANEL_BOARD_LCD_MIPI_DPI_VBP (23)   // 垂直后沿
#define ESP_PANEL_BOARD_LCD_MIPI_DPI_VFP (12)   // 垂直前沿
/* DSI电源PHY配置 */
#define ESP_PANEL_BOARD_LCD_MIPI_PHY_LDO_ID (3) // -1表示不使用。

#else

#error "该功能尚未准备好，将在未来实现。"

#endif // ESP_PANEL_BOARD_LCD_BUS_TYPE

/**
 * @brief LCD特定标志配置
 *
 * 这些标志特定于"3线SPI + RGB"总线。
 */
#if (ESP_PANEL_BOARD_LCD_BUS_TYPE == ESP_PANEL_BUS_TYPE_RGB) && ESP_PANEL_BOARD_LCD_RGB_USE_CONTROL_PANEL
/**
 * @brief 启用IO复用
 *
 * 如果3线SPI引脚与RGB接口的其他引脚共享以节省GPIO，则设置为1。然后，
 * 控制面板及其引脚（除CS信号外）将在LCD调用`init()`后被释放。所有`*_by_cmd`标志将失效。
 */
#define ESP_PANEL_BOARD_LCD_FLAGS_ENABLE_IO_MULTIPLEX (0) // 通常设置为0
/**
 * @brief 通过命令镜像
 *
 * 如果`mirror()`函数将通过LCD命令实现，则设置为1。否则，该函数将通过软件实现。
 * 仅在`ESP_PANEL_BOARD_LCD_FLAGS_ENABLE_IO_MULTIPLEX`为0时有效。
 */
#define ESP_PANEL_BOARD_LCD_FLAGS_MIRROR_BY_CMD (!ESP_PANEL_BOARD_LCD_FLAGS_ENABLE_IO_MULTIPLEX)
#endif // ESP_PANEL_BOARD_LCD_RGB_USE_CONTROL_PANEL

/**
 * @brief LCD厂商初始化命令
 *
 * 不同厂商的特定初始化可能不同，应向LCD供应商咨询初始化序列代码。
 * 请取消注释并修改以下宏定义。否则，LCD驱动将使用默认初始化序列代码。
 *
 * 初始化序列可以指定为两种格式：
 * 1. 原始格式：
 *    {命令, (uint8_t []){数据0, 数据1, ...}, 数据大小, 延迟毫秒}
 * 2. 辅助宏：
 *    - ESP_PANEL_LCD_CMD_WITH_8BIT_PARAM(延迟毫秒, 命令, {数据0, 数据1, ...})
 *    - ESP_PANEL_LCD_CMD_WITH_NONE_PARAM(延迟毫秒, 命令)
 */
/*
#define ESP_PANEL_BOARD_LCD_VENDOR_INIT_CMD()                       \
    {                                                               \
        {0xFF, (uint8_t []){0x77, 0x01, 0x00, 0x00, 0x10}, 5, 0},   \
        {0xC0, (uint8_t []){0x3B, 0x00}, 2, 0},                     \
        {0xC1, (uint8_t []){0x0D, 0x02}, 2, 0},                     \
        {0x29, (uint8_t []){0x00}, 0, 120},                         \
        或者
        ESP_PANEL_LCD_CMD_WITH_8BIT_PARAM(0, 0xFF, {0x77, 0x01, 0x00, 0x00, 0x10}), \
        ESP_PANEL_LCD_CMD_WITH_8BIT_PARAM(0, 0xC0, {0x3B, 0x00}),                   \
        ESP_PANEL_LCD_CMD_WITH_8BIT_PARAM(0, 0xC1, {0x0D, 0x02}),                   \
        ESP_PANEL_LCD_CMD_WITH_NONE_PARAM(120, 0x29),                               \
    }
*/

/**
 * @brief LCD颜色配置
 */
#define ESP_PANEL_BOARD_LCD_COLOR_BITS (ESP_PANEL_LCD_COLOR_BITS_RGB565)
// ESP_PANEL_LCD_COLOR_BITS_RGB565/RGB666/RGB888
#define ESP_PANEL_BOARD_LCD_COLOR_BGR_ORDER (1)  // 0: RGB, 1: BGR
#define ESP_PANEL_BOARD_LCD_COLOR_INEVRT_BIT (0) // 0/1. 颜色反转位

/**
 * @brief LCD变换配置
 */
#define ESP_PANEL_BOARD_LCD_SWAP_XY (0)  // 0/1. 交换X/Y轴
#define ESP_PANEL_BOARD_LCD_MIRROR_X (0) // 0/1. 水平镜像
#define ESP_PANEL_BOARD_LCD_MIRROR_Y (0) // 0/1. 垂直镜像
#define ESP_PANEL_BOARD_LCD_GAP_X (0)    // [0, ESP_PANEL_BOARD_WIDTH]. 水平偏移
#define ESP_PANEL_BOARD_LCD_GAP_Y (0)    // [0, ESP_PANEL_BOARD_HEIGHT]. 垂直偏移

/**
 * @brief LCD复位引脚配置
 */
#define ESP_PANEL_BOARD_LCD_RST_IO (3)    // 复位引脚，如果不使用则设置为-1
#define ESP_PANEL_BOARD_LCD_RST_LEVEL (0) // 复位有效电平，0: 低电平，1: 高电平

#endif // ESP_PANEL_BOARD_USE_LCD

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////// 请更新以下宏以配置触摸面板 //////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/**
 * @brief 触摸面板配置标志 (0/1)
 *
 * 设置为 `1` 启用触摸面板支持,`0` 禁用
 */
#define ESP_PANEL_BOARD_USE_TOUCH (1)

#if ESP_PANEL_BOARD_USE_TOUCH
/**
 * @brief 触摸控制器选择
 *
 * 支持的控制器:
 * - `AXS15231B`
 * - `CHSC6540`
 * - `CST816S`
 * - `CST820`
 * - `FT5x06`
 * - `GT911`, `GT1151`
 * - `SPD2010`
 * - `ST1633`, `ST7123`
 * - `STMPE610`
 * - `TT21100`
 * - `XPT2046`
 */
#define ESP_PANEL_BOARD_TOUCH_CONTROLLER XPT2046

/**
 * @brief 触摸总线类型选择
 *
 * 支持的类型:
 * - `ESP_PANEL_BUS_TYPE_I2C`
 * - `ESP_PANEL_BUS_TYPE_SPI`
 */
#define ESP_PANEL_BOARD_TOUCH_BUS_TYPE  (ESP_PANEL_BUS_TYPE_SPI)

#if (ESP_PANEL_BOARD_TOUCH_BUS_TYPE == ESP_PANEL_BUS_TYPE_I2C) || \
    (ESP_PANEL_BOARD_TOUCH_BUS_TYPE == ESP_PANEL_BUS_TYPE_SPI)
/**
 * 如果设置为1，总线将跳过初始化相应的主机。用户需要提前初始化主机。
 *
 * 对于由本库创建的驱动程序，即使它们使用相同的主机，主机也只会被初始化一次。
 * 因此，无需将该宏设置为`1`。对于其他驱动程序（如`Wire`），请将该宏设置为`1`
 * ensure that the host is initialized only once.
 */
#define ESP_PANEL_BOARD_TOUCH_BUS_SKIP_INIT_HOST (0) // 0/1. Typically set to 0
#endif

/**
 * @brief 触摸总线参数配置
 */
#if ESP_PANEL_BOARD_TOUCH_BUS_TYPE != ESP_PANEL_BUS_TYPE_I2C

/**
 * @brief I2C bus
 */
/* For general */
#define ESP_PANEL_BOARD_TOUCH_I2C_HOST_ID (0) // Typically set to 0
#if !ESP_PANEL_BOARD_TOUCH_BUS_SKIP_INIT_HOST
/* For host */
#define ESP_PANEL_BOARD_TOUCH_I2C_CLK_HZ (400 * 1000)
// Typically set to 400K
#define ESP_PANEL_BOARD_TOUCH_I2C_SCL_PULLUP (1) // 0/1. Typically set to 1
#define ESP_PANEL_BOARD_TOUCH_I2C_SDA_PULLUP (1) // 0/1. Typically set to 1
#define ESP_PANEL_BOARD_TOUCH_I2C_IO_SCL (18)
#define ESP_PANEL_BOARD_TOUCH_I2C_IO_SDA (8)
#endif
/* For panel */
#define ESP_PANEL_BOARD_TOUCH_I2C_ADDRESS (0) // 通常设置为0以使用默认地址。
                                              // - 对于只有一个地址的触摸设备，设置为0
                                              // - 对于有多个地址的触摸设备，设置为0或
                                              //   相应地址。例如GT911有两个地址：
                                              //   0x5D（默认）和0x14

#elif ESP_PANEL_BOARD_TOUCH_BUS_TYPE == ESP_PANEL_BUS_TYPE_SPI

/**
 * @brief SPI bus
 */
/* For general */
#define ESP_PANEL_BOARD_TOUCH_SPI_HOST_ID (2) // Typically set to 1
#if !ESP_PANEL_BOARD_TOUCH_BUS_SKIP_INIT_HOST
/* For host */
#define ESP_PANEL_BOARD_TOUCH_SPI_IO_SCK (18)
#define ESP_PANEL_BOARD_TOUCH_SPI_IO_MOSI (19)
#define ESP_PANEL_BOARD_TOUCH_SPI_IO_MISO (21)
#endif
/* For panel */
#define ESP_PANEL_BOARD_TOUCH_SPI_IO_CS (17)
#define ESP_PANEL_BOARD_TOUCH_SPI_CLK_HZ (1 * 1000 * 1000) // 应为80M的整数除数
#else

#error "该功能尚未准备好，将在未来实现。."

#endif // ESP_PANEL_BOARD_TOUCH_BUS_TYPE

/**
 * @brief 触摸面板转换标志
 */
#define ESP_PANEL_BOARD_TOUCH_SWAP_XY (0)  // 0/1// 交换X/Y轴
#define ESP_PANEL_BOARD_TOUCH_MIRROR_X (0) // 0/1// 水平镜像
#define ESP_PANEL_BOARD_TOUCH_MIRROR_Y (0) // 0/1// 垂直镜像

/**
 * @brief Touch panel control pins
 */
#define ESP_PANEL_BOARD_TOUCH_RST_IO (-1)   // 复位引脚，若不使用则为-1
#define ESP_PANEL_BOARD_TOUCH_RST_LEVEL (0) // 重置有效电平，0：低，1：高
#define ESP_PANEL_BOARD_TOUCH_INT_IO (7)   // 中断引脚，若未使用则为-1
#define ESP_PANEL_BOARD_TOUCH_INT_LEVEL (0) // 中断有效电平，0：低，1：高

#endif // ESP_PANEL_BOARD_USE_TOUCH

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////// 请更新以下宏以配置背光 //////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/**
 * @brief 背光配置标志 (0/1)
 *
 * 设置为 `1` 启用背光支持,`0` 禁用
 */
#define ESP_PANEL_BOARD_USE_BACKLIGHT (1)

#if ESP_PANEL_BOARD_USE_BACKLIGHT
/**
 * @brief 背光控制类型选择
 *
 * 支持的类型:
 * - `ESP_PANEL_BACKLIGHT_TYPE_SWITCH_GPIO`: 使用GPIO开关控制背光，仅支持开/关
 * - `ESP_PANEL_BACKLIGHT_TYPE_SWITCH_EXPANDER`: 使用IO扩展器控制背光，仅支持开/关
 * - `ESP_PANEL_BACKLIGHT_TYPE_PWM_LEDC`: 使用LEDC PWM控制背光，支持亮度调节
 * - `ESP_PANEL_BACKLIGHT_TYPE_CUSTOM`: 使用自定义函数控制背光
 */
#define ESP_PANEL_BOARD_BACKLIGHT_TYPE (ESP_PANEL_BACKLIGHT_TYPE_PWM_LEDC)

#if (ESP_PANEL_BOARD_BACKLIGHT_TYPE == ESP_PANEL_BACKLIGHT_TYPE_SWITCH_GPIO) ||     \
    (ESP_PANEL_BOARD_BACKLIGHT_TYPE == ESP_PANEL_BACKLIGHT_TYPE_SWITCH_EXPANDER) || \
    (ESP_PANEL_BOARD_BACKLIGHT_TYPE == ESP_PANEL_BACKLIGHT_TYPE_PWM_LEDC)

/**
 * @brief 背光控制引脚配置
 */
#define ESP_PANEL_BOARD_BACKLIGHT_IO (2)      // 输出GPIO引脚号
#define ESP_PANEL_BOARD_BACKLIGHT_ON_LEVEL (1) // 有效电平，0: 低电平，1: 高电平

#if ESP_PANEL_BOARD_BACKLIGHT_TYPE == ESP_PANEL_BACKLIGHT_TYPE_PWM_LEDC
/**
 * @brief PWM参数配置
 */
#define ESP_PANEL_BOARD_BACKLIGHT_PWM_FREQ_HZ (5000) // LEDC定时器频率。
                                                     // 不同的背光驱动芯片可能有不同的
                                                     // 频率限制，请参考特定芯片的数据手册。
                                                     // https://github.com/esp-arduino-libs/ESP32_Display_Panel/issues/188

#define ESP_PANEL_BOARD_BACKLIGHT_PWM_DUTY_RESOLUTION (10) // LEDC定时器占空比分辨率。
                                                           // LEDC定时器的频率和占空比分辨率
                                                           // 需要正确匹配，详情请参考：
                                                           // https://docs.espressif.com/projects/esp-idf/en/latest/esp32/api-reference/peripherals/ledc.html#supported-range-of-frequency-and-duty-resolutions
#endif

#elif ESP_PANEL_BOARD_BACKLIGHT_TYPE == ESP_PANEL_BACKLIGHT_TYPE_CUSTOM

/**
 * @brief 自定义背光控制函数
 *
 * @param[in] percent    亮度百分比 (0-100)
 * @param[in] user_data  用户数据指针，通常指向Board实例。
 *
 * @return 成功返回true，失败返回false
 */
#define ESP_PANEL_BOARD_BACKLIGHT_CUSTOM_FUNCTION(percent, user_data) \
    {                                                                 \
        auto board = static_cast<Board *>(user_data);                 \
        return true;                                                  \
    }

#endif // ESP_PANEL_BOARD_BACKLIGHT_TYPE

/**
 * @brief 背光空闲状态配置 (0/1)
 *
 * 如果要在初始化后关闭背光，则设置为1。否则，背光将保持开启。
 */
#define ESP_PANEL_BOARD_BACKLIGHT_IDLE_OFF (0)

#endif // ESP_PANEL_BOARD_USE_BACKLIGHT

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////// 请更新以下宏以配置IO扩展器 /////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/**
 * @brief IO扩展器配置标志 (0/1)
 *
 * 设置为 `1` 启用IO扩展器支持,`0` 禁用
 */
#define ESP_PANEL_BOARD_USE_EXPANDER (0)

#if ESP_PANEL_BOARD_USE_EXPANDER
/**
 * @brief IO扩展器芯片选择
 *
 * 支持的芯片:
 * - `CH422G`
 * - `HT8574`
 * - `TCA95XX_8BIT`
 * - `TCA95XX_16BIT`
 */
#define ESP_PANEL_BOARD_EXPANDER_CHIP TCA95XX_8BIT

/**
 * @brief IO扩展器I2C总线参数配置
 */
/**
 * 如果设置为1，总线将跳过初始化相应的主机。用户需要提前初始化主机。
 *
 * 对于由本库创建的驱动程序，即使它们使用相同的主机，主机也只会被初始化一次。
 * 因此，无需将该宏设置为`1`。对于其他设备，请将该宏设置为`1` 以确保
 * 主机只被初始化一次。
 */
#define ESP_PANEL_BOARD_EXPANDER_SKIP_INIT_HOST (0) // 0/1
/* 通用配置 */
#define ESP_PANEL_BOARD_EXPANDER_I2C_HOST_ID (0) // 通常设置为0
/* 主机配置 */
#if !ESP_PANEL_BOARD_EXPANDER_SKIP_INIT_HOST
#define ESP_PANEL_BOARD_EXPANDER_I2C_CLK_HZ (400 * 1000)
// 通常设置为400K
#define ESP_PANEL_BOARD_EXPANDER_I2C_SCL_PULLUP (1) // 0/1. 通常设置为1
#define ESP_PANEL_BOARD_EXPANDER_I2C_SDA_PULLUP (1) // 0/1. 通常设置为1
#define ESP_PANEL_BOARD_EXPANDER_I2C_IO_SCL (18)    // I2C时钟线引脚
#define ESP_PANEL_BOARD_EXPANDER_I2C_IO_SDA (8)     // I2C数据线引脚
#endif                                              // ESP_PANEL_BOARD_EXPANDER_SKIP_INIT_HOST
/* 设备配置 */
#define ESP_PANEL_BOARD_EXPANDER_I2C_ADDRESS (0x20) // 实际的I2C地址。即使是相同型号的IC，
                                                    // I2C地址也可能不同，需要根据
                                                    // 实际硬件连接进行确认
#endif                                              // ESP_PANEL_BOARD_USE_EXPANDER

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/////////////////////// 如需执行任何额外代码，请使用以下宏 //////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/**
 * @brief 开发板初始化前的函数
 *
 * @param[in] p 指向开发板对象的指针
 * @return 成功返回true，失败返回false
 */
/*
#define ESP_PANEL_BOARD_PRE_BEGIN_FUNCTION(p) \
    {  \
        auto board = static_cast<Board *>(p);  \
        return true;    \
    }
*/

/**
 * @brief 开发板初始化后的函数
 *
 * @param[in] p 指向开发板对象的指针
 * @return 成功返回true，失败返回false
 */
/*
#define ESP_PANEL_BOARD_POST_BEGIN_FUNCTION(p) \
    {  \
        auto board = static_cast<Board *>(p);  \
        return true;    \
    }
*/

/**
 * @brief 开发板删除前的函数
 *
 * @param[in] p 指向开发板对象的指针
 * @return 成功返回true，失败返回false
 */
/*
#define ESP_PANEL_BOARD_PRE_DEL_FUNCTION(p) \
    {  \
        auto board = static_cast<Board *>(p);  \
        return true;    \
    }
*/

/**
 * @brief 开发板删除后的函数
 *
 * @param[in] p 指向开发板对象的指针
 * @return 成功返回true，失败返回false
 */
/*
#define ESP_PANEL_BOARD_POST_DEL_FUNCTION(p) \
    {  \
        auto board = static_cast<Board *>(p);  \
        return true;    \
    }
*/

/**
 * @brief IO扩展器初始化前的函数
 *
 * @param[in] p 指向开发板对象的指针
 * @return 成功返回true，失败返回false
 */
/*
#define ESP_PANEL_BOARD_EXPANDER_PRE_BEGIN_FUNCTION(p) \
    {  \
        auto board = static_cast<Board *>(p);  \
        return true;    \
    }
*/

/**
 * @brief IO扩展器初始化后的函数
 *
 * @param[in] p 指向开发板对象的指针
 * @return 成功返回true，失败返回false
 */
/*
#define ESP_PANEL_BOARD_EXPANDER_POST_BEGIN_FUNCTION(p) \
    {  \
        auto board = static_cast<Board *>(p);  \
        return true;    \
    }
*/

/**
 * @brief LCD初始化前的函数
 *
 * @param[in] p 指向开发板对象的指针
 * @return 成功返回true，失败返回false
 */
/*
#define ESP_PANEL_BOARD_LCD_PRE_BEGIN_FUNCTION(p) \
    {  \
        auto board = static_cast<Board *>(p);  \
        return true;    \
    }
*/

/**
 * @brief LCD初始化后的函数
 *
 * @param[in] p 指向开发板对象的指针
 * @return 成功返回true，失败返回false
 */
/*
#define ESP_PANEL_BOARD_LCD_POST_BEGIN_FUNCTION(p) \
    {  \
        auto board = static_cast<Board *>(p);  \
        return true;    \
    }
*/

/**
 * @brief 触摸面板初始化前的函数
 *
 * @param[in] p 指向开发板对象的指针
 * @return 成功返回true，失败返回false
 */
/*
#define ESP_PANEL_BOARD_TOUCH_PRE_BEGIN_FUNCTION(p) \
    {  \
        auto board = static_cast<Board *>(p);  \
        return true;    \
    }
*/

/**
 * @brief 触摸面板初始化后的函数
 *
 * @param[in] p 指向开发板对象的指针
 * @return 成功返回true，失败返回false
 */
/*
#define ESP_PANEL_BOARD_TOUCH_POST_BEGIN_FUNCTION(p) \
    {  \
        auto board = static_cast<Board *>(p);  \
        return true;    \
    }
*/

/**
 * @brief 背光初始化前的函数
 *
 * @param[in] p 指向开发板对象的指针
 * @return 成功返回true，失败返回false
 */
/*
#define ESP_PANEL_BOARD_BACKLIGHT_PRE_BEGIN_FUNCTION(p) \
    {  \
        auto board = static_cast<Board *>(p);  \
        return true;    \
    }
*/

/**
 * @brief 背光初始化后的函数
 *
 * @param[in] p 指向开发板对象的指针
 * @return 成功返回true，失败返回false
 */
/*
#define ESP_PANEL_BOARD_BACKLIGHT_POST_BEGIN_FUNCTION(p) \
    {  \
        auto board = static_cast<Board *>(p);  \
        return true;    \
    }
*/

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////// 文件版本 /////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/**
 * 请勿更改以下版本号。这些版本号用于检查此配置文件与库之间的兼容性。
 * 版本号规则：
 * 1. 主版本号不匹配：配置不兼容，必须使用库的版本
 * 2. 次版本号不匹配：可能缺少新配置，建议更新
 * 3. 补丁版本号不匹配：不影响功能
 */
#define ESP_PANEL_BOARD_CUSTOM_FILE_VERSION_MAJOR 1
#define ESP_PANEL_BOARD_CUSTOM_FILE_VERSION_MINOR 2
#define ESP_PANEL_BOARD_CUSTOM_FILE_VERSION_PATCH 0

#endif // ESP_PANEL_BOARD_DEFAULT_USE_CUSTOM

// *INDENT-ON*
