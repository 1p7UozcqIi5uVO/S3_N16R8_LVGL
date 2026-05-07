// 防止头文件被重复包含
#ifndef WS2812B_H
#define WS2812B_H
#ifdef __cplusplus
extern "C" {
#endif

// 包含标准输入输出库
#include <stdio.h>

// 包含FreeRTOS相关头文件，用于任务管理和调度
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

// 包含ESP32的GPIO驱动头文件，用于控制GPIO引脚
#include "driver/gpio.h"

// 包含ESP32的日志系统头文件，用于打印调试信息
#include "esp_log.h"

// 包含LED灯带控制库的头文件
#include "led_strip.h"

// 包含ESP32错误处理头文件
#include "esp_err.h"

#include "math.h"

// ========== 默认配置宏定义（向后兼容）==========
#define LED_STRIP_GPIO_PIN 48
#define LED_STRIP_LED_COUNT 1
#define LED_STRIP_RMT_RES_HZ (10 * 1000 * 1000)

// ========== 面向对象API的数据结构 ==========

/**
 * @brief WS2812B灯带用户配置结构体（可选）
 * 用于高级用户自定义更多参数
 */
typedef struct {
    gpio_num_t gpio_num;        // GPIO引脚号
    uint16_t led_count;         // 灯珠数量
} ws2812b_config_t;

/**
 * @brief WS2812B灯带实例结构体
 * 初始化后返回，包含所有灯带相关信息
 */
typedef struct {
    led_strip_handle_t handle;  // LED Strip句柄
    gpio_num_t gpio_num;        // GPIO引脚号
    uint16_t led_count;         // 灯珠数量
    bool initialized;           // 初始化标志
} ws2812b_strip_t;

// ========== 面向对象API（推荐使用） ==========

/**
 * @brief 初始化一条WS2812B灯带（简化版）
 * @param gpio_num GPIO引脚号
 * @param led_count 灯珠数量
 * @return 返回灯带实例指针，失败返回NULL
 */
ws2812b_strip_t* ws2812b_init(gpio_num_t gpio_num, uint16_t led_count);

/**
 * @brief 设置指定灯珠颜色（不更新显示）
 * @param strip 灯带实例
 * @param index 灯珠索引
 * @param red, green, blue RGB值(0-255)
 * @return ESP_OK成功，其他失败
 */
esp_err_t ws2812b_set_pixel(ws2812b_strip_t* strip, uint32_t index, uint8_t red, uint8_t green, uint8_t blue);

/**
 * @brief 设置指定灯珠颜色并立即更新显示
 * @param strip 灯带实例
 * @param index 灯珠索引
 * @param red, green, blue RGB值(0-255)
 * @return ESP_OK成功，其他失败
 */
esp_err_t ws2812b_set_pixel_and_refresh(ws2812b_strip_t* strip, uint32_t index, uint8_t red, uint8_t green, uint8_t blue);

/**
 * @brief 更新灯带显示
 * @param strip 灯带实例
 * @return ESP_OK成功，其他失败
 */
esp_err_t ws2812b_refresh(ws2812b_strip_t* strip);

/**
 * @brief 清空灯带
 * @param strip 灯带实例
 * @return ESP_OK成功，其他失败
 */
esp_err_t ws2812b_clear(ws2812b_strip_t* strip);

/**
 * @brief 设置所有灯珠颜色
 * @param strip 灯带实例
 * @param red, green, blue RGB值(0-255)
 * @return ESP_OK成功，其他失败
 */
esp_err_t ws2812b_fill(ws2812b_strip_t* strip, uint8_t red, uint8_t green, uint8_t blue);

/**
 * @brief 关闭所有灯珠
 * @param strip 灯带实例
 * @return ESP_OK成功，其他失败
 */
esp_err_t ws2812b_off(ws2812b_strip_t* strip);

/**
 * @brief 释放灯带资源
 * @param strip 灯带实例
 */
void ws2812b_deinit(ws2812b_strip_t* strip);

// ========== 面向对象API：光效函数 ==========

/**
 * @brief 呼吸灯效果（面向对象API）
 * @param strip 灯带实例
 * @param cycles 循环次数，0表示无限
 * @param delay_ms 延时（毫秒）
 * @param red, green, blue RGB颜色值
 */
void ws2812b_effect_breath(ws2812b_strip_t* strip, uint16_t cycles,
                           uint32_t delay_ms, uint8_t red, uint8_t green, uint8_t blue);

/**
 * @brief 彩虹/幻彩流转效果（面向对象API）
 * @param strip 灯带实例
 * @param cycles 循环次数，0表示无限
 * @param delay_ms 延时（毫秒）
 */
void ws2812b_effect_rainbow(ws2812b_strip_t* strip, uint16_t cycles, uint32_t delay_ms);

/**
 * @brief 跑马灯效果（面向对象API）
 * @param strip 灯带实例
 * @param red, green, blue RGB颜色值
 * @param speed_ms 速度（毫秒）
 * @param cycles 循环次数，0表示无限
 */
void ws2812b_effect_marquee(ws2812b_strip_t* strip, uint8_t red, uint8_t green, uint8_t blue,
                            uint32_t speed_ms, uint16_t cycles);

/**
 * @brief 光剑伸出效果（面向对象API）
 * @param strip 灯带实例
 * @param red, green, blue RGB颜色值
 * @param delay_ms 延时（毫秒）
 */
void ws2812b_effect_saber_extend(ws2812b_strip_t* strip, uint8_t red, uint8_t green, uint8_t blue, uint32_t delay_ms);

/**
 * @brief 光剑收回效果（面向对象API）
 * @param strip 灯带实例
 * @param delay_ms 延时（毫秒）
 */
void ws2812b_effect_saber_retract(ws2812b_strip_t* strip, uint32_t delay_ms);

// ========== 非阻塞式光效（实时响应开关） ==========

/**
 * @brief 非阻塞式光效状态结构体
 *
 * 【设计思想】：
 * 阻塞式光效：while循环内部完成整个动画，无法中途退出
 * 非阻塞式光效：每次调用只执行一帧，通过state结构体保存中间状态
 *
 * 【为什么需要state？】
 * - 呼吸灯需要记住当前亮度值和变化方向
 * - 彩虹需要记住当前色调值
 * - 跑马灯需要记住当前点亮位置
 * - 光剑需要记住当前点亮的灯珠索引
 *
 * 【调用方式】：
 * 在任务主循环中，每20ms调用一次帧函数
 * state变量必须在任务中持久化（不能是局部变量）
 *
 * 【举例：呼吸灯】
 * 第1次调用：brightness=0 → 更新为1
 * 第2次调用：brightness=1 → 更新为2
 * ...
 * 第N次调用：brightness=255 → 更新为254（反转方向）
 */
typedef struct {
    uint8_t brightness;       // 呼吸灯当前亮度 (0-255)
    int8_t direction;         // 呼吸灯方向 (1:变亮, -1:变暗)
    uint16_t hue;             // 彩虹当前色调 (0-360)
    uint16_t marquee_pos;     // 跑马灯当前点亮位置 (0 ~ led_count-1)
    uint16_t saber_pos;       // 光剑当前点亮的灯珠索引
    bool saber_extend;        // 保留字段（未使用）
} ws2812b_effect_state_t;

/**
 * @brief 非阻塞式呼吸灯（执行一帧）
 *
 * 【工作原理】：
 * 1. 将RGB颜色转换为HSV，保持色调和饱和度不变
 * 2. 使用state->brightness作为V（亮度）分量
 * 3. 根据state->direction调整亮度值（+1或-1）
 * 4. 到达边界时反转方向：0→1, 255→254
 *
 * 【调用示例】：
 * ```cpp
 * ws2812b_effect_state_t state = {0, 1, 0, 0, 0};  // 初始亮度0，方向变亮
 * while (1) {
 *     if (!effect_enable) { ws2812b_off(P48); continue; }
 *     ws2812b_effect_breath_frame(P48, &state, 20, 255, 0, 0);
 *     vTaskDelay(pdMS_TO_TICKS(20));
 * }
 * ```
 *
 * @param strip 灯带实例
 * @param state 状态指针（必须在任务中持久化）
 * @param delay_ms 每帧之间的延时（影响呼吸速度）
 * @param red, green, blue RGB颜色值
 * @return true=继续运行, false=完成（呼吸灯总是返回true，因为无限循环）
 */
bool ws2812b_effect_breath_frame(ws2812b_strip_t* strip, ws2812b_effect_state_t* state,
                                   uint32_t delay_ms, uint8_t red, uint8_t green, uint8_t blue);

/**
 * @brief 非阻塞式彩虹（执行一帧）
 *
 * 【工作原理】：
 * 1. 使用state->hue作为基准色调
 * 2. 每个灯珠的色调 = (hue + 灯珠位置偏移) % 360
 * 3. 每次调用将state->hue加1，实现彩虹流动效果
 *
 * 【调用示例】：
 * ```cpp
 * ws2812b_effect_state_t state = {0};  // 所有字段初始化为0
 * while (1) {
 *     if (!effect_enable) { ws2812b_off(P48); continue; }
 *     ws2812b_effect_rainbow_frame(P48, &state, 20);
 *     vTaskDelay(pdMS_TO_TICKS(20));
 * }
 * ```
 *
 * @param strip 灯带实例
 * @param state 状态指针（必须在任务中持久化）
 * @param delay_ms 每帧之间的延时（影响流动速度）
 */
void ws2812b_effect_rainbow_frame(ws2812b_strip_t* strip, ws2812b_effect_state_t* state, uint32_t delay_ms);

/**
 * @brief 非阻塞式跑马灯（执行一帧）
 *
 * 【工作原理】：
 * 1. 使用state->marquee_pos记录当前点亮位置
 * 2. 点亮连续的width个灯珠（默认为总数的1/4）
 * 3. 每次调用将marquee_pos加1，实现移动效果
 * 4. 使用取模运算实现循环跑动：(pos + 1) % led_count
 *
 * 【调用示例】：
 * ```cpp
 * ws2812b_effect_state_t state = {0};
 * while (1) {
 *     if (!effect_enable) { ws2812b_off(P48); continue; }
 *     ws2812b_effect_marquee_frame(P48, &state, 255, 0, 0, 50);
 *     vTaskDelay(pdMS_TO_TICKS(20));
 * }
 * ```
 *
 * @param strip 灯带实例
 * @param state 状态指针（必须在任务中持久化）
 * @param red, green, blue RGB颜色值
 * @param speed_ms 每帧之间的延时（影响跑动速度）
 */
void ws2812b_effect_marquee_frame(ws2812b_strip_t* strip, ws2812b_effect_state_t* state,
                                    uint8_t red, uint8_t green, uint8_t blue, uint32_t speed_ms);

/**
 * @brief 非阻塞式光剑伸出（执行一帧）
 *
 * 【工作原理】：
 * 1. 使用state->saber_pos记录当前点亮的灯珠索引
 * 2. 每次调用点亮saber_pos位置的灯珠
 * 3. saber_pos从0开始递增，直到led_count-1
 * 4. 到达末尾时返回false，表示动画完成
 *
 * 【特点】：
 * - 是一次性动画，不是循环动画
 * - 完成后保持灯带点亮状态
 * - 需要在外部检查返回值决定是否继续调用
 *
 * 【调用示例】：
 * ```cpp
 * ws2812b_effect_state_t state = {0};  // saber_pos初始为0
 * while (1) {
 *     if (!effect_enable) { ws2812b_off(P48); state.saber_pos = 0; continue; }
 *     if (ws2812b_effect_saber_extend_frame(P48, &state, 255, 0, 0, 20)) {
 *         vTaskDelay(pdMS_TO_TICKS(20));  // 动画未完成，继续执行
 *     } else {
 *         vTaskDelay(pdMS_TO_TICKS(100)); // 动画完成，保持状态，降低刷新率
 *     }
 * }
 * ```
 *
 * @param strip 灯带实例
 * @param state 状态指针（必须在任务中持久化）
 * @param red, green, blue RGB颜色值
 * @param delay_ms 每帧之间的延时（影响伸出速度）
 * @return true=继续运行（未完成）, false=完成
 */
bool ws2812b_effect_saber_extend_frame(ws2812b_strip_t* strip, ws2812b_effect_state_t* state,
                                        uint8_t red, uint8_t green, uint8_t blue, uint32_t delay_ms);

/**
 * @brief 非阻塞式光剑收回（执行一帧）
 *
 * 【工作原理】：
 * 1. 使用state->saber_pos记录当前熄灭的灯珠索引
 * 2. 每次调用熄灭saber_pos位置的灯珠
 * 3. saber_pos从led_count-1开始递减，直到0
 * 4. 到达开头时返回false，表示动画完成
 *
 * 【特点】：
 * - 与光剑伸出相反，从末尾向开头熄灭
 * - 完成后灯带全黑
 * - 需要在外部检查返回值决定是否继续调用
 *
 * 【调用示例】：
 * ```cpp
 * ws2812b_effect_state_t state = {0};
 * state.saber_pos = led_count - 1;  // 从末尾开始
 * while (1) {
 *     if (!effect_enable) { ws2812b_off(P48); continue; }
 *     if (ws2812b_effect_saber_retract_frame(P48, &state, 20)) {
 *         vTaskDelay(pdMS_TO_TICKS(20));
 *     } else {
 *         vTaskDelay(pdMS_TO_TICKS(100));
 *     }
 * }
 * ```
 *
 * @param strip 灯带实例
 * @param state 状态指针（必须在任务中持久化）
 * @param delay_ms 每帧之间的延时（影响收回速度）
 * @return true=继续运行（未完成）, false=完成
 */
bool ws2812b_effect_saber_retract_frame(ws2812b_strip_t* strip, ws2812b_effect_state_t* state, uint32_t delay_ms);

// ========== 兼容层API（向后兼容，单灯带） ==========

/**
 * @brief 初始化WS2812B灯带（使用默认GPIO 48和1个灯珠）
 * @return 无
 */
void WS2812B_init(void);

/**
 * @brief 设置指定灯珠颜色（不更新显示）
 * @param index 灯珠索引
 * @param red, green, blue RGB值
 */
void WS2812B_set_RGB(uint32_t index, uint8_t red, uint8_t green, uint8_t blue);

/**
 * @brief 更新LED灯带显示
 * @return 无
 */
void WS2812B_update(void);

/**
 * @brief 清空WS2812B灯带
 * @return 无
 */
void WS2812B_clear(void);

/**
 * @brief 释放WS2812B灯带资源
 * @return 无
 */
void WS2812B_deinit(void);

/**
 * @brief 设置指定灯珠颜色并更新显示
 * @param index 灯珠索引
 * @param red, green, blue RGB值
 */
void WS2812B_set_pixel_color(uint32_t index, uint8_t red, uint8_t green, uint8_t blue);

/**
 * @brief 设置所有灯珠颜色
 * @param red, green, blue RGB值
 */
void WS2812B_adjust_color(uint8_t red, uint8_t green, uint8_t blue);

/**
 * @brief 关闭所有灯珠
 */
void WS2812B_Off(void);

/**
 * @brief 光剑伸出效果
 * @param red, green, blue RGB值
 * @param delay_ms 延迟时间
 */
void WS2812B_saber_extend(uint8_t red, uint8_t green, uint8_t blue, uint32_t delay_ms);

/**
 * @brief 光剑收回效果
 * @param delay_ms 延迟时间
 */
void WS2812B_saber_retract(uint32_t delay_ms);

/**
 * @brief 彩虹效果
 * @param delay_ms 延迟时间
 * @param k 循环次数
 */
void WS2812B_rainbow(uint32_t delay_ms, uint16_t k);

/**
 * @brief RGB呼吸灯效果
 * @param cycles 循环次数
 * @param delay_ms 延迟时间
 * @param red, green, blue RGB值
 */
void WS2812B_breath_rgb(uint16_t cycles, uint32_t delay_ms, uint8_t red, uint8_t green, uint8_t blue);

/**
 * @brief 跑马灯效果
 * @param red, green, blue RGB值
 * @param speed_ms 速度
 * @param cycles 循环次数
 */
void WS2812B_marquee(uint8_t red, uint8_t green, uint8_t blue,
                     uint32_t speed_ms, uint16_t cycles);

/**
 * @brief 8x8矩阵显示
 * @param data 8行数据
 * @param red, green, blue RGB值
 */
void WS2812B_matrix_8x8(uint8_t *data, uint8_t red, uint8_t green, uint8_t blue);

/**
 * @brief 8x8矩阵动画
 * @param data 8x8数据数组
 * @param red, green, blue RGB值
 */
void WS2812B_matrix_8X8_animation(uint8_t data[8][8], uint8_t red, uint8_t green, uint8_t blue);

/**
 * @brief 16x16自定义矩阵显示
 * @param data 16行数据
 * @param red, green, blue RGB值
 */
void WS2812B_matrix_16x16_custom(uint16_t data[16], uint8_t red, uint8_t green, uint8_t blue);

/**
 * @brief 16x16矩阵动画
 * @param data 8x16数据数组
 * @param red, green, blue RGB值
 */
void WS2812B_matrix_16X16_animation(uint16_t data[8][16], uint8_t red, uint8_t green, uint8_t blue);

/**
 * @brief 48x16三块矩阵显示
 * @param data 3x16数据数组
 * @param red, green, blue RGB值
 */
void WS2812B_matrix_48x16_triple(uint16_t data[3][16], uint8_t red, uint8_t green, uint8_t blue);

// ========== 便捷宏定义 ==========

// （宏定义已废弃，直接使用 ws2812b_init 即可）

/**
 * @brief RGB颜色构造宏
 */
#define RGB(r, g, b) ((r) << 16 | (g) << 8 | (b))

// ========== 颜色常量定义 ==========
#define COLOR_RED      255, 0, 0
#define COLOR_GREEN    0, 255, 0
#define COLOR_BLUE     0, 0, 255
#define COLOR_WHITE    255, 255, 255
#define COLOR_BLACK    0, 0, 0
#define COLOR_YELLOW   255, 255, 0
#define COLOR_CYAN     0, 255, 255
#define COLOR_MAGENTA  255, 0, 255
#define COLOR_ORANGE   255, 128, 0
#define COLOR_PURPLE   128, 0, 255
#define COLOR_PINK     255, 192, 203



#ifdef __cplusplus
}
#endif

// 结束防止重复包含的宏定义
#endif
