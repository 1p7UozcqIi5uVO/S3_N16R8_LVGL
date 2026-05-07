/**
 * @file ILI9341_User.h
 * @brief ILI9341 LCD + XPT2046 Touch 驱动封装层（基于 espressif__esp32_display_panel）
 *
 * 这是一个简化的 C 语言接口，封装了 espressif__esp32_display_panel 的 ILI9341 和 XPT2046 驱动
 *
 * 注意：本驱动已包含 XPT2046 触摸屏驱动，通过 enable_touch 参数控制是否启用触摸功能
 *       显示屏和触摸屏共享同一个 SPI 总线，使用不同的片选引脚进行区分
 *
 * 使用示例：
 * @code
 * // 使用默认配置初始化（不含触摸）
 * ILI9341_Init(NULL);
 *
 * // 使用默认配置初始化（启用触摸）
 * ILI9341_Config_t config = {
 *     .enable_touch = true,  // 启用触摸功能
 * };
 * ILI9341_Init(&config);
 *
 * // 打开/关闭背光
 * ILI9341_BacklightOn();
 * ILI9341_BacklightOff();
 *
 * // 获取屏幕尺寸
 * int width = ILI9341_GetWidth();
 * int height = ILI9341_GetHeight();
 *
 * // 读取触摸点
 * ILI9341_TouchPoint_t touch_point;
 * if (ILI9341_ReadTouch(&touch_point) == ESP_OK) {
 *     // 处理触摸点
 * }
 * @endcode
 */

#ifndef ILI9341_USER_H
#define ILI9341_USER_H

#include "esp_err.h"
#include <stdint.h>
#include <stdbool.h>
#include <stdlib.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

#include "esp_display_panel.hpp"
#include "esp_lcd_panel_io.h"
#include "esp_log.h"
#include "esp_heap_caps.h"
#include <string.h>
#include <memory>
#include <vector>
#include <optional>
#ifdef __cplusplus
extern "C"
{
#endif

    /**
     * @brief 触摸点结构体
     */
    typedef struct
    {
        int x;        /*!< X 坐标 */
        int y;        /*!< Y 坐标 */
        bool pressed; /*!< 是否按下 */
    } ILI9341_TouchPoint_t;

    /**
     * @brief ILI9341 + XPT2046 配置结构体
     *
     * 包含所有 ILI9341 显示屏和 XPT2046 触摸屏的硬件配置参数
     * 注意：显示屏和触摸屏共享 SPI 总线（相同的 MOSI、SCLK 引脚），但使用不同的片选引脚
     */
    typedef struct
    {
        // SPI 引脚配置（共享）
        int mosi_pin; /*!< SPI MOSI 数据引脚（显示和触摸共享） */
        int miso_pin; /*!< SPI MISO 数据引脚（触摸屏需要） */
        int sclk_pin; /*!< SPI SCLK 时钟引脚（显示和触摸共享） */

        // 显示屏 SPI 引脚
        int lcd_cs_pin; /*!< LCD SPI CS 片选引脚 */
        int lcd_dc_pin; /*!< LCD SPI DC 数据/命令引脚 */

        // 触摸屏 SPI 引脚
        int touch_cs_pin;  /*!< 触摸屏 SPI CS 片选引脚，-1 表示不使用触摸功能 */
        int touch_int_pin; /*!< 触摸屏中断引脚，-1 表示不使用中断功能 */

        // 控制引脚配置
        int rst_pin; /*!< 复位引脚，-1 表示不使用 */
        int bl_pin;  /*!< 背光引脚，-1 表示不使用 */

        // 屏幕参数
        int width;          /*!< 屏幕宽度（像素）*/
        int height;         /*!< 屏幕高度（像素）*/
        int color_bits;     /*!< 色彩深度：16(RGB565) 或 18(RGB666) */
        int spi_freq;       /*!< LCD SPI 频率（Hz），通常使用 40MHz */
        int touch_spi_freq; /*!< 触摸屏 SPI 频率（Hz），通常使用 1MHz */

        // RGB 顺序（某些屏幕需要 BGR 顺序）
        bool rgb_reverse;     /*!< 是否反转 RGB 顺序：true=BGR, false=RGB */
        bool rst_active_high; /*!< 复位信号是否高电平有效，0=低电平有效 */
        bool bl_on_high;      /*!< 背光是否高电平开启，1=高电平开启 */

        // 触摸配置
        bool enable_touch;   /*!< 是否启用触摸功能：true=启用，false=不启用 */
        bool touch_swap_xy;  /*!< 触摸坐标是否交换 XY */
        bool touch_mirror_x; /*!< 触摸坐标是否 X 轴镜像 */
        bool touch_mirror_y; /*!< 触摸坐标是否 Y 轴镜像 */
    } ILI9341_Config_t;

    /**
     * @brief RGB565 颜色定义
     *
     * 使用 16 位 RGB565 格式表示颜色
     * 每个像素占用 2 个字节，格式：RRRRRGGGGGGBBBBB
     */
    typedef uint16_t ili9341_color_t;

// 常用颜色定义（RGB565 格式）
#define ILI9341_COLOR_BLACK 0x0000   /*!< 黑色 */
#define ILI9341_COLOR_WHITE 0xFFFF   /*!< 白色 */
#define ILI9341_COLOR_RED 0xF800     /*!< 红色 */
#define ILI9341_COLOR_GREEN 0x07E0   /*!< 绿色 */
#define ILI9341_COLOR_BLUE 0x001F    /*!< 蓝色 */
#define ILI9341_COLOR_YELLOW 0xFFE0  /*!< 黄色 */
#define ILI9341_COLOR_CYAN 0x07FF    /*!< 青色 */
#define ILI9341_COLOR_MAGENTA 0xF81F /*!< 洋红色 */
#define ILI9341_COLOR_ORANGE 0xFD20  /*!< 橙色 */
#define ILI9341_COLOR_GRAY 0x8410    /*!< 灰色 */

    /**
     * @brief 初始化 ILI9341 显示屏（可选 XPT2046 触摸屏）
     *
     * 此函数会初始化 SPI 总线、创建 LCD 对象、配置显示屏参数
     * 如果 enable_touch=true，还会初始化 XPT2046 触摸屏
     *
     * @param config 配置参数，NULL 表示使用默认配置（不含触摸）
     *                默认配置：MOSI=19, MISO=20, SCLK=18, LCD_CS=4, LCD_DC=5, RST=3, BL=2
     *                屏幕尺寸：240x320, 16位色, 20MHz SPI
     *                触摸配置：TOUCH_CS=6, TOUCH_INT=7, 1MHz SPI
     * @return ESP_OK 初始化成功
     *         ESP_FAIL 初始化失败
     *         ESP_ERR_INVALID_ARG 参数无效
     */
    esp_err_t ILI9341_Init(const ILI9341_Config_t *config);

    /**
     * @brief 获取 ILI9341 LCD 驱动指针
     *
     * 此函数返回 ILI9341_User 内部维护的 LCD 驱动指针
     * 可以将其传递给 lvgl_port_init() 等 ESP Panel 函数
     *
     * @note 返回的指针由 ILI9341_User 内部管理，不要手动释放
     * @note 在调用此函数之前，必须先调用 ILI9341_Init()
     * @return LCD 驱动指针，如果未初始化则返回 NULL
     */
    esp_panel::drivers::LCD *ILI9341_GetLCD(void);

    /**
     * @brief 获取触摸屏驱动指针
     *
     * 此函数返回 ILI9341_User 内部维护的触摸屏驱动指针
     * 可以将其传递给 lvgl_port_init() 等 ESP Panel 函数
     *
     * @note 返回的指针由 ILI9341_User 内部管理，不要手动释放
     * @note 在调用此函数之前，必须先调用 ILI9341_Init() 并启用触摸
     * @return 触摸屏驱动指针，如果未初始化或未启用触摸则返回 NULL
     */
    esp_panel::drivers::Touch *ILI9341_GetTouch(void);

    /**
     * @brief 反初始化 ILI9341，释放资源
     *
     * 此函数会释放所有分配的资源，关闭显示和背光
     *
     * @return ESP_OK 反初始化成功
     */
    esp_err_t ILI9341_Deinit(void);

    /**
     * @brief 重置显示屏
     *
     * 发送复位信号到显示屏，重新初始化显示屏
     *
     * @return ESP_OK 复位成功
     *         ESP_ERR_INVALID_STATE 显示屏未初始化
     *         ESP_FAIL 复位失败
     */
    esp_err_t ILI9341_Reset(void);

    /**
     * @brief 打开显示
     *
     * 使显示屏开始显示内容
     *
     * @return ESP_OK 成功
     *         ESP_ERR_INVALID_STATE 显示屏未初始化
     *         ESP_ERR_NOT_SUPPORTED 不支持此功能
     */
    esp_err_t ILI9341_DisplayOn(void);

    /**
     * @brief 关闭显示
     *
     * 关闭显示屏显示，进入低功耗模式
     *
     * @return ESP_OK 成功
     *         ESP_ERR_INVALID_STATE 显示屏未初始化
     *         ESP_ERR_NOT_SUPPORTED 不支持此功能
     */
    esp_err_t ILI9341_DisplayOff(void);

    /**
     * @brief 打开背光
     *
     * 打开显示屏背光
     *
     * @return ESP_OK 成功
     *         ESP_ERR_NOT_SUPPORTED 未配置背光引脚
     *         ESP_FAIL 操作失败
     */
    esp_err_t ILI9341_BacklightOn(void);

    /**
     * @brief 关闭背光
     *
     * 关闭显示屏背光
     *
     * @return ESP_OK 成功
     *         ESP_ERR_NOT_SUPPORTED 未配置背光引脚
     *         ESP_FAIL 操作失败
     */
    esp_err_t ILI9341_BacklightOff(void);

    /**
     * @brief 设置背光亮度（如果支持 PWM）
     *
     * @param brightness 亮度值，范围 0-100
     * @return ESP_OK 成功
     *         ESP_ERR_NOT_SUPPORTED 未配置背光引脚
     *         ESP_FAIL 设置失败
     */
    esp_err_t ILI9341_SetBacklight(uint8_t brightness);

    /**
     * @brief 清屏（填充指定颜色）
     *
     * 使用指定颜色填充整个屏幕
     *
     * @param color 填充颜色（RGB565 格式）
     * @return ESP_OK 成功
     *         ESP_ERR_INVALID_STATE 显示屏未初始化
     *         ESP_FAIL 操作失败
     */
    esp_err_t ILI9341_Clear(ili9341_color_t color);

    /**
     * @brief 设置屏幕镜像
     *
     * 设置屏幕显示的镜像方向
     *
     * @param mirror_x 是否水平镜像
     * @param mirror_y 是否垂直镜像
     * @return ESP_OK 成功
     *         ESP_ERR_INVALID_STATE 显示屏未初始化
     *         ESP_FAIL 操作失败
     */
    esp_err_t ILI9341_SetMirror(bool mirror_x, bool mirror_y);

    /**
     * @brief 设置屏幕旋转（通过交换 XY）
     *
     * 交换 X 和 Y 坐标，实现 90 度旋转
     *
     * @param swap_xy 是否交换 X 和 Y 坐标
     * @return ESP_OK 成功
     *         ESP_ERR_INVALID_STATE 显示屏未初始化
     *         ESP_FAIL 操作失败
     */
    esp_err_t ILI9341_SetSwapXY(bool swap_xy);

    /**
     * @brief 反转颜色
     *
     * 反转显示的颜色（黑变白，白变黑）
     *
     * @param invert 是否反转颜色
     * @return ESP_OK 成功
     *         ESP_ERR_INVALID_STATE 显示屏未初始化
     *         ESP_ERR_NOT_SUPPORTED 不支持此功能
     *         ESP_FAIL 操作失败
     */
    esp_err_t ILI9341_SetInvert(bool invert);

    /**
     * @brief 获取屏幕宽度
     *
     * @return 屏幕宽度（像素），-1 表示未初始化
     */
    int ILI9341_GetWidth(void);

    /**
     * @brief 获取屏幕高度
     *
     * @return 屏幕高度（像素），-1 表示未初始化
     */
    int ILI9341_GetHeight(void);

    /**
     * @brief 绘制单个像素
     *
     * @param x X 坐标
     * @param y Y 坐标
     * @param color 颜色值（RGB565 格式）
     * @return ESP_OK 成功
     *         ESP_ERR_INVALID_STATE 显示屏未初始化
     *         ESP_FAIL 操作失败
     */
    esp_err_t ILI9341_DrawPixel(int x, int y, ili9341_color_t color);

    /**
     * @brief 绘制水平线
     *
     * @param x 起始 X 坐标
     * @param y Y 坐标
     * @param length 线条长度
     * @param color 颜色值（RGB565 格式）
     * @return ESP_OK 成功
     *         ESP_ERR_INVALID_STATE 显示屏未初始化
     *         ESP_FAIL 操作失败
     */
    esp_err_t ILI9341_DrawHLine(int x, int y, int length, ili9341_color_t color);

    /**
     * @brief 绘制垂直线
     *
     * @param x X 坐标
     * @param y 起始 Y 坐标
     * @param length 线条长度
     * @param color 颜色值（RGB565 格式）
     * @return ESP_OK 成功
     *         ESP_ERR_INVALID_STATE 显示屏未初始化
     *         ESP_FAIL 操作失败
     */
    esp_err_t ILI9341_DrawVLine(int x, int y, int length, ili9341_color_t color);

    /**
     * @brief 绘制矩形（空心）
     *
     * @param x 左上角 X 坐标
     * @param y 左上角 Y 坐标
     * @param width 矩形宽度
     * @param height 矩形高度
     * @param color 边框颜色（RGB565 格式）
     * @return ESP_OK 成功
     *         ESP_ERR_INVALID_STATE 显示屏未初始化
     *         ESP_FAIL 操作失败
     */
    esp_err_t ILI9341_DrawRect(int x, int y, int width, int height, ili9341_color_t color);

    /**
     * @brief 填充矩形（实心）
     *
     * @param x 左上角 X 坐标
     * @param y 左上角 Y 坐标
     * @param width 矩形宽度
     * @param height 矩形高度
     * @param color 填充颜色（RGB565 格式）
     * @return ESP_OK 成功
     *         ESP_ERR_INVALID_STATE 显示屏未初始化
     *         ESP_FAIL 操作失败
     */
    esp_err_t ILI9341_FillRect(int x, int y, int width, int height, ili9341_color_t color);

    /**
     * @brief 绘制位图
     *
     * @param x 起始 X 坐标
     * @param y 起始 Y 坐标
     * @param width 位图宽度
     * @param height 位图高度
     * @param bitmap 位图数据指针（RGB565 格式，每个像素 2 字节）
     * @param use_psram 是否使用 PSRAM 存储 bitmap 缓冲区（true=使用 PSRAM, false=使用内部 RAM）
     * @param timeout_ms 超时时间（毫秒），0=不等待，-1=无限等待
     * @return ESP_OK 成功
     *         ESP_ERR_INVALID_STATE 显示屏未初始化
     *         ESP_FAIL 操作失败
     */
    esp_err_t ILI9341_DrawBitmap(int x, int y, int width, int height, const uint8_t *bitmap, bool use_psram, int timeout_ms);

    // ==================== 触摸功能 API ====================

    /**
     * @brief 读取触摸点
     *
     * 读取当前的触摸点坐标（阻塞式，最多等待 100ms）
     *
     * @param point 触摸点结构体指针，用于返回触摸点信息
     * @return ESP_OK 读取成功
     *         ESP_ERR_INVALID_STATE 触摸屏未初始化
     *         ESP_FAIL 读取失败
     */
    esp_err_t ILI9341_ReadTouch(ILI9341_TouchPoint_t *point);

    /**
     * @brief 检查是否有触摸按下
     *
     * 非阻塞式检查触摸状态
     *
     * @return true 有触摸按下
     *         false 无触摸按下或触摸屏未初始化
     */
    bool ILI9341_IsTouched(void);

    /**
     * @brief 检查触摸中断标志（仅在使用中断模式时有效）
     *
     * 非阻塞式检查是否有触摸中断发生
     *
     * @return true 有触摸中断发生
     *         false 无触摸中断
     */
    bool ILI9341_IsTouchInterrupted(void);

    /**
     * @brief 设置触摸坐标变换
     *
     * 配置触摸坐标的交换和镜像，用于匹配显示方向
     *
     * @param swap_xy 是否交换 X 和 Y 坐标
     * @param mirror_x 是否 X 轴镜像
     * @param mirror_y 是否 Y 轴镜像
     * @return ESP_OK 成功
     *         ESP_ERR_INVALID_STATE 触摸屏未初始化
     *         ESP_FAIL 操作失败
     */
    esp_err_t ILI9341_SetTouchTransform(bool swap_xy, bool mirror_x, bool mirror_y);

    /**
     * @brief 等待触摸中断并获取触摸点
     *
     * 使用中断方式等待触摸事件，而不是轮询
     *
     * @param point 存储触摸点信息的结构体指针
     * @param timeout_ms 等待超时时间，单位毫秒
     * @return
     *      - ESP_OK: 成功获取触摸点
     *      - ESP_ERR_TIMEOUT: 超时未检测到触摸
     *      - ESP_ERR_INVALID_STATE: 触摸屏未初始化
     *      - ESP_ERR_INVALID_ARG: 参数错误
     */
    esp_err_t ILI9341_WaitForTouchInterrupt(ILI9341_TouchPoint_t *point, uint32_t timeout_ms);

#ifdef __cplusplus
}
#endif

#endif // ILI9341_USER_H
