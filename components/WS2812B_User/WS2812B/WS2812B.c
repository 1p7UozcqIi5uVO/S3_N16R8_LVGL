#include "WS2812B.h"
static const char *TAG = "WS2812B";

// ========== 静态变量 ==========

// 兼容层：维护一个默认灯带实例
static ws2812b_strip_t* g_default_strip = NULL;

// ========== 面向对象API实现 ==========

/**
 * @brief 创建并初始化WS2812B灯带
 * @param gpio_num GPIO引脚号
 * @param led_count 灯珠数量
 * @return 灯带实例指针，失败返回NULL
 */
ws2812b_strip_t* ws2812b_init(gpio_num_t gpio_num, uint16_t led_count)
{
    // 分配内存
    ws2812b_strip_t* strip = (ws2812b_strip_t*)malloc(sizeof(ws2812b_strip_t));
    if (strip == NULL) {
        ESP_LOGE(TAG, "内存分配失败");
        return NULL;
    }

    // 保存配置
    strip->gpio_num = gpio_num;
    strip->led_count = led_count;
    strip->initialized = false;

    // 配置LED灯带
    led_strip_config_t strip_config = {
        .strip_gpio_num = gpio_num,
        .max_leds = led_count,
        .led_model = LED_MODEL_WS2812,
        .color_component_format = LED_STRIP_COLOR_COMPONENT_FMT_GRB,
        .flags = {
            .invert_out = false,
        }
    };

    // RMT后端配置
    led_strip_rmt_config_t rmt_config = {
        .clk_src = RMT_CLK_SRC_DEFAULT,
        .resolution_hz = LED_STRIP_RMT_RES_HZ,
        .mem_block_symbols = 64,
        .flags = {
            .with_dma = true,
        }
    };

    // 创建LED灯带对象
    esp_err_t ret = led_strip_new_rmt_device(&strip_config, &rmt_config, &strip->handle);
    if (ret != ESP_OK) {
        ESP_LOGE(TAG, "创建LED灯带失败: %s", esp_err_to_name(ret));
        free(strip);
        return NULL;
    }

    // 清空灯带
    led_strip_clear(strip->handle);
    strip->initialized = true;

    ESP_LOGI(TAG, "WS2812B灯带初始化成功: GPIO=%d, LED数量=%d", gpio_num, led_count);
    return strip;
}

/**
 * @brief 设置指定灯珠颜色（不更新显示）
 */
esp_err_t ws2812b_set_pixel(ws2812b_strip_t* strip, uint32_t index, uint8_t red, uint8_t green, uint8_t blue)
{
    if (strip == NULL || !strip->initialized) {
        return ESP_ERR_INVALID_STATE;
    }
    if (index >= strip->led_count) {
        return ESP_ERR_INVALID_ARG;
    }
    return led_strip_set_pixel(strip->handle, index, red, green, blue);
}

/**
 * @brief 设置指定灯珠颜色并立即更新显示
 */
esp_err_t ws2812b_set_pixel_and_refresh(ws2812b_strip_t* strip, uint32_t index, uint8_t red, uint8_t green, uint8_t blue)
{
    esp_err_t ret = ws2812b_set_pixel(strip, index, red, green, blue);
    if (ret == ESP_OK) {
        ret = ws2812b_refresh(strip);
    }
    return ret;
}

/**
 * @brief 更新灯带显示
 */
esp_err_t ws2812b_refresh(ws2812b_strip_t* strip)
{
    if (strip == NULL || !strip->initialized) {
        return ESP_ERR_INVALID_STATE;
    }
    return led_strip_refresh(strip->handle);
}

/**
 * @brief 清空灯带
 */
esp_err_t ws2812b_clear(ws2812b_strip_t* strip)
{
    if (strip == NULL || !strip->initialized) {
        return ESP_ERR_INVALID_STATE;
    }
    return led_strip_clear(strip->handle);
}

/**
 * @brief 设置所有灯珠颜色
 */
esp_err_t ws2812b_fill(ws2812b_strip_t* strip, uint8_t red, uint8_t green, uint8_t blue)
{
    if (strip == NULL || !strip->initialized) {
        return ESP_ERR_INVALID_STATE;
    }

    for (uint32_t i = 0; i < strip->led_count; i++) {
        esp_err_t ret = led_strip_set_pixel(strip->handle, i, red, green, blue);
        if (ret != ESP_OK) {
            return ret;
        }
    }
    return ws2812b_refresh(strip);
}

/**
 * @brief 关闭所有灯珠
 */
esp_err_t ws2812b_off(ws2812b_strip_t* strip)
{
    return ws2812b_fill(strip, 0, 0, 0);
}

/**
 * @brief 释放灯带资源
 */
void ws2812b_deinit(ws2812b_strip_t* strip)
{
    if (strip == NULL) {
        return;
    }

    if (strip->initialized && strip->handle != NULL) {
        led_strip_del(strip->handle);
    }

    free(strip);
    ESP_LOGI(TAG, "WS2812B灯带资源已释放");
}

// ========== 面向对象API：光效函数实现 ==========

/**
 * @brief 呼吸灯效果（面向对象API）
 * 通过调整HSV亮度值实现呼吸效果
 */
void ws2812b_effect_breath(ws2812b_strip_t* strip, uint16_t cycles,
                           uint32_t delay_ms, uint8_t red, uint8_t green, uint8_t blue)
{
    if (strip == NULL || !strip->initialized) {
        ESP_LOGE(TAG, "灯带未初始化");
        return;
    }

    // RGB到HSV颜色空间转换
    float r = red / 255.0f;
    float g = green / 255.0f;
    float b = blue / 255.0f;

    float max = fmaxf(fmaxf(r, g), b);
    float min = fminf(fminf(r, g), b);
    float delta = max - min;

    float hue = 0.0f;
    float saturation = (max > 0.0f) ? (delta / max) : 0.0f;

    // 计算色调(Hue)分量
    if (delta > 0.0f) {
        if (max == r) {
            hue = (g - b) / delta;
        } else if (max == g) {
            hue = 2.0f + (b - r) / delta;
        } else {
            hue = 4.0f + (r - g) / delta;
        }
        hue *= 60.0f;
        if (hue < 0.0f) hue += 360.0f;
    }

    uint16_t h = (uint16_t)hue;
    uint8_t s = (uint8_t)(saturation * 255);

    // 呼吸灯效果实现
    uint8_t brightness = 0;
    int8_t direction = 1; // 1=增加, -1=减少

    while (cycles != 0) {
        // 设置所有LED为当前HSV颜色(固定色调和饱和度，只改变亮度)
        for (uint16_t i = 0; i < strip->led_count; i++) {
            led_strip_set_pixel_hsv(strip->handle, i, h, s, brightness);
        }
        ws2812b_refresh(strip);

        // 调整亮度值
        brightness += direction;

        // 当亮度达到极值时反转方向
        if (brightness >= 255) {
            brightness = 255;
            direction = -1;
        } else if (brightness <= 0) {
            brightness = 0;
            direction = 1;
            if (cycles != 0) cycles--; // 完成一个呼吸周期
        }

        // 延时控制呼吸速度
        vTaskDelay(delay_ms / portTICK_PERIOD_MS);
        vTaskDelay(5 / portTICK_PERIOD_MS); // 强制延时
    }
}

/**
 * @brief 彩虹/幻彩流转效果（面向对象API）
 * 通过循环改变HSV色调值实现彩虹流动
 */
void ws2812b_effect_rainbow(ws2812b_strip_t* strip, uint16_t cycles, uint32_t delay_ms)
{
    if (strip == NULL || !strip->initialized) {
        ESP_LOGE(TAG, "灯带未初始化");
        return;
    }

    uint16_t hue = 0;

    while (cycles != 0) {
        // 为每个LED灯珠设置HSV颜色值
        // 颜色计算：基准色调hue加上基于灯珠位置的偏移量，形成彩虹色带
        for (uint16_t i = 0; i < strip->led_count; i++) {
            uint16_t current_hue = (hue + (i * 360 / strip->led_count)) % 360;
            led_strip_set_pixel_hsv(strip->handle, i, current_hue, 255, 255);
        }

        // 更新LED灯带显示并调整基准色调
        ws2812b_refresh(strip);
        hue = (hue + 1) % 360;

        // 检查是否完成一个循环
        if (hue == 0 && cycles != 0) {
            cycles--;
        }

        vTaskDelay(5 / portTICK_PERIOD_MS); // 强制延时5ms
        // 控制动画帧率和持续时间
        vTaskDelay(delay_ms / portTICK_PERIOD_MS);
    }
}

/**
 * @brief 跑马灯效果（面向对象API）
 * 通过移动亮区位置实现跑马灯效果
 */
void ws2812b_effect_marquee(ws2812b_strip_t* strip, uint8_t red, uint8_t green, uint8_t blue,
                            uint32_t speed_ms, uint16_t cycles)
{
    if (strip == NULL || !strip->initialized) {
        ESP_LOGE(TAG, "灯带未初始化");
        return;
    }

    // 设置默认参数
    uint8_t width = strip->led_count / 4; // 默认宽度为LED总数的1/4
    if (width < 1) width = 1;

    // 初始化位置
    uint16_t position = 0;
    int8_t move_dir = 1;

    while (cycles != 0) {
        // 清空灯带
        ws2812b_clear(strip);

        // 设置当前点亮区域的LEDs
        for (uint8_t i = 0; i < width; i++) {
            uint16_t led_pos = (position + i) % strip->led_count;
            ws2812b_set_pixel(strip, led_pos, red, green, blue);
        }

        // 更新显示
        ws2812b_refresh(strip);

        // 移动位置
        position = (position + move_dir) % strip->led_count;

        // 检查是否完成一个循环
        if (position == 0 && cycles != 0) {
            cycles--;
        }

        vTaskDelay(5 / portTICK_PERIOD_MS); // 强制延时5ms
        // 延时控制速度
        vTaskDelay(speed_ms / portTICK_PERIOD_MS);
    }
}

/**
 * @brief 光剑伸出效果（面向对象API）
 * 从一端开始逐个点亮LED
 */
void ws2812b_effect_saber_extend(ws2812b_strip_t* strip, uint8_t red, uint8_t green, uint8_t blue, uint32_t delay_ms)
{
    if (strip == NULL || !strip->initialized) {
        ESP_LOGE(TAG, "灯带未初始化");
        return;
    }

    // 遍历LED灯带上的每一个灯珠，从一端开始逐个点亮
    for (uint16_t i = 0; i < strip->led_count; i++) {
        // 设置当前灯珠的颜色
        ws2812b_set_pixel(strip, i, red, green, blue);
        // 更新LED灯带的状态
        ws2812b_refresh(strip);
        // 添加延迟，控制光剑伸出的速度
        vTaskDelay(delay_ms / portTICK_PERIOD_MS);
    }
}

/**
 * @brief 光剑收回效果（面向对象API）
 * 从另一端开始逐个熄灭LED
 */
void ws2812b_effect_saber_retract(ws2812b_strip_t* strip, uint32_t delay_ms)
{
    if (strip == NULL || !strip->initialized) {
        ESP_LOGE(TAG, "灯带未初始化");
        return;
    }

    // 遍历LED灯带上的每一个灯珠，从最后一个开始逐个熄灭
    for (int i = strip->led_count - 1; i >= 0; i--) {
        // 设置当前灯珠的颜色为黑色，即关闭灯珠
        ws2812b_set_pixel(strip, i, 0, 0, 0);
        // 更新LED灯带的状态
        ws2812b_refresh(strip);
        // 添加延迟，控制光剑收回的速度
        vTaskDelay(delay_ms / portTICK_PERIOD_MS);
    }
}

// ========== 非阻塞式光效实现 ==========
//
// 【核心思想】：
// 阻塞式：函数内部包含while循环，一次性完成整个动画
// 非阻塞式：每次调用只执行一帧，通过state参数保存中间状态
//
// 【优点】：
// 1. 实时响应开关 - 用户关闭开关后最多20ms内停止
// 2. 可精确控制 - 可以动态调整速度、颜色等参数
// 3. 可组合多个效果 - 容易实现复杂的光效组合
//
// 【调用方式】：
// 在任务主循环中，每20ms调用一次帧函数
// state变量必须在任务中持久化（静态或全局变量）

/**
 * @brief 非阻塞式呼吸灯 - 执行一帧
 *
 * 【工作原理】：
 * 1. 将RGB转换为HSV，固定色调和饱和度，只改变亮度(V)
 * 2. 使用state->brightness作为当前亮度值
 * 3. 每帧调整brightness：+1(变亮) 或 -1(变暗)
 * 4. 到达边界时反转方向：0→1, 255→254
 *
 * 【参数说明】：
 * - delay_ms：虽然传入但未使用，由调用方控制帧率
 * - 返回值：总是返回true（呼吸灯是无限循环的）
 *
 * 【执行示例】：
 * 调用1次：brightness=0  → 更新为1  → 显示(0,0,0)黑色
 * 调用2次：brightness=1  → 更新为2  → 显示(1,1,1)微亮
 * ...
 * 调用256次：brightness=255 → 更新为254 → 显示最亮
 * 调用257次：brightness=254 → 更新为253 → 开始变暗
 */
bool ws2812b_effect_breath_frame(ws2812b_strip_t* strip, ws2812b_effect_state_t* state,
                                   uint32_t delay_ms, uint8_t red, uint8_t green, uint8_t blue)
{
    // 参数校验
    if (strip == NULL || !strip->initialized || state == NULL) {
        return false;
    }

    // ========== 第一步：RGB转HSV颜色空间 ==========
    // 为什么要用HSV？因为这样可以只调整亮度，保持颜色不变
    float r = red / 255.0f;
    float g = green / 255.0f;
    float b = blue / 255.0f;

    float max = fmaxf(fmaxf(r, g), b);
    float min = fminf(fminf(r, g), b);
    float delta = max - min;

    float hue = 0.0f;
    float saturation = (max > 0.0f) ? (delta / max) : 0.0f;

    // 计算色调(Hue)
    if (delta > 0.0f) {
        if (max == r) {
            hue = (g - b) / delta;
        } else if (max == g) {
            hue = 2.0f + (b - r) / delta;
        } else {
            hue = 4.0f + (r - g) / delta;
        }
        hue *= 60.0f;
        if (hue < 0.0f) hue += 360.0f;
    }

    uint16_t h = (uint16_t)hue;
    uint8_t s = (uint8_t)(saturation * 255);

    // ========== 第二步：设置所有LED为当前亮度 ==========
    for (uint16_t i = 0; i < strip->led_count; i++) {
        led_strip_set_pixel_hsv(strip->handle, i, h, s, state->brightness);
    }
    ws2812b_refresh(strip);

    // ========== 第三步：准备下一帧的亮度值 ==========
    state->brightness += state->direction;  // +1 或 -1

    // 到达边界时反转方向
    if (state->brightness >= 255) {
        state->brightness = 255;
        state->direction = -1;  // 开始变暗
    } else if (state->brightness <= 0) {
        state->brightness = 0;
        state->direction = 1;   // 开始变亮
    }

    return true;  // 呼吸灯无限循环，总是返回true
}

/**
 * @brief 非阻塞式彩虹 - 执行一帧
 *
 * 【工作原理】：
 * 1. 使用state->hue作为基准色调(0-360)
 * 2. 每个灯珠的色调 = (hue + 灯珠位置偏移) % 360
 * 3. 例如：16个灯珠，每个灯珠偏移 360/16 = 22.5度
 * 4. 每帧将state->hue加1，整个彩虹向右移动1度
 *
 * 【视觉效果】：
 * 灯带显示完整的彩虹色(红橙黄绿青蓝紫)，彩虹不断流动
 */
void ws2812b_effect_rainbow_frame(ws2812b_strip_t* strip, ws2812b_effect_state_t* state, uint32_t delay_ms)
{
    if (strip == NULL || !strip->initialized || state == NULL) {
        return;
    }

    // ========== 第一步：为每个灯珠设置彩虹色 ==========
    // 每个灯珠的色调不同，形成彩虹渐变
    for (uint16_t i = 0; i < strip->led_count; i++) {
        // 当前灯珠色调 = 基准色调 + 位置偏移
        // 例如：灯带16个灯珠，hue=0时：
        //   LED0: 0+0=0度 (红色)
        //   LED1: 0+22=22度 (橙色)
        //   LED8: 0+180=180度 (青色)
        //   LED15: 0+337=337度 (紫色)
        uint16_t current_hue = (state->hue + (i * 360 / strip->led_count)) % 360;
        led_strip_set_pixel_hsv(strip->handle, i, current_hue, 255, 255);
    }

    // 更新LED灯带显示
    ws2812b_refresh(strip);

    // ========== 第二步：移动彩虹 ==========
    // 每帧加1度，彩虹向右流动
    state->hue = (state->hue + 1) % 360;
}

/**
 * @brief 非阻塞式跑马灯 - 执行一帧
 *
 * 【工作原理】：
 * 1. 使用state->marquee_pos记录当前点亮位置(0 ~ led_count-1)
 * 2. 每帧点亮连续的width个灯珠（默认为总数的1/4）
 * 3. 其他灯珠全部熄灭
 * 4. 每帧将marquee_pos加1，实现跑动效果
 * 5. 到达末尾时使用取模运算回到开头：(pos + 1) % led_count
 *
 * 【视觉效果】：
 * 一段亮区在灯带上循环跑动，像赛马的灯带
 */
void ws2812b_effect_marquee_frame(ws2812b_strip_t* strip, ws2812b_effect_state_t* state,
                                    uint8_t red, uint8_t green, uint8_t blue, uint32_t speed_ms)
{
    if (strip == NULL || !strip->initialized || state == NULL) {
        return;
    }

    // 亮区宽度：灯带总数的1/4
    uint8_t width = strip->led_count / 4;
    if (width < 1) width = 1;

    // ========== 第一步：清空灯带 ==========
    ws2812b_clear(strip);

    // ========== 第二步：点亮当前亮区 ==========
    for (uint8_t i = 0; i < width; i++) {
        // 计算当前要点亮的灯珠位置
        // 使用取模运算实现循环：到达末尾后回到开头
        uint16_t led_pos = (state->marquee_pos + i) % strip->led_count;
        ws2812b_set_pixel(strip, led_pos, red, green, blue);
    }

    // 更新显示
    ws2812b_refresh(strip);

    // ========== 第三步：移动亮区 ==========
    // 每帧加1，亮区向右跑动一格
    state->marquee_pos = (state->marquee_pos + 1) % strip->led_count;
}

/**
 * @brief 非阻塞式光剑伸出 - 执行一帧
 *
 * 【工作原理】：
 * 1. 使用state->saber_pos记录当前点亮的灯珠索引(0 ~ led_count-1)
 * 2. 每帧点亮saber_pos位置的灯珠
 * 3. saber_pos从0开始递增，依次点亮 LED0, LED1, LED2, ...
 * 4. 点亮到最后一个灯珠后返回false，表示动画完成
 *
 * 【特点】：
 * - 是一次性动画，不是循环动画
 * - 完成后保持灯带全部点亮状态
 * - 类似电影中的光剑"刷"地一下伸出
 *
 * 【返回值含义】：
 * - true：动画未完成，继续调用
 * - false：动画完成，可以停止调用或降低调用频率
 */
bool ws2812b_effect_saber_extend_frame(ws2812b_strip_t* strip, ws2812b_effect_state_t* state,
                                        uint8_t red, uint8_t green, uint8_t blue, uint32_t delay_ms)
{
    if (strip == NULL || !strip->initialized || state == NULL) {
        return false;
    }

    // ========== 第一步：点亮当前灯珠 ==========
    ws2812b_set_pixel(strip, state->saber_pos, red, green, blue);
    ws2812b_refresh(strip);

    // ========== 第二步：准备下一帧 ==========
    state->saber_pos++;

    // ========== 第三步：检查是否完成 ==========
    // 如果已经点亮了所有灯珠，返回false
    if (state->saber_pos >= strip->led_count) {
        state->saber_pos = strip->led_count - 1;  // 保持在最后一个灯珠位置
        return false;  // 动画完成
    }

    return true;  // 动画未完成，继续执行
}

/**
 * @brief 非阻塞式光剑收回 - 执行一帧
 *
 * 【工作原理】：
 * 1. 使用state->saber_pos记录当前熄灭的灯珠索引
 * 2. 每帧熄灭saber_pos位置的灯珠
 * 3. saber_pos从led_count-1开始递减，依次熄灭 LED15, LED14, LED13, ...
 * 4. 熄灭到第一个灯珠后返回false，表示动画完成
 *
 * 【特点】：
 * - 与光剑伸出相反，从末尾向开头熄灭
 * - 完成后灯带全黑
 * - 类似电影中的光剑"嗖"地一下收回
 *
 * 【返回值含义】：
 * - true：动画未完成，继续调用
 * - false：动画完成，可以停止调用或降低调用频率
 */
bool ws2812b_effect_saber_retract_frame(ws2812b_strip_t* strip, ws2812b_effect_state_t* state, uint32_t delay_ms)
{
    if (strip == NULL || !strip->initialized || state == NULL) {
        return false;
    }

    // ========== 第一步：熄灭当前灯珠 ==========
    ws2812b_set_pixel(strip, state->saber_pos, 0, 0, 0);
    ws2812b_refresh(strip);

    // ========== 第二步：准备下一帧 ==========
    if (state->saber_pos > 0) {
        state->saber_pos--;
    }

    // ========== 第三步：检查是否完成 ==========
    // 如果已经熄灭了所有灯珠，返回false
    if (state->saber_pos == 0) {
        ws2812b_set_pixel(strip, 0, 0, 0, 0);  // 最后熄灭第一个灯珠
        ws2812b_refresh(strip);
        return false;  // 动画完成
    }

    return true;  // 动画未完成，继续执行
}

// ========== 兼容层实现 ==========

// 静态变量，用于存储LED灯带的句柄（向后兼容）
static led_strip_handle_t led_strip_global = NULL;

/**
 * @brief 配置并初始化LED灯带（兼容层内部函数）
 */
void configure_led(void)
{
    // 如果已经初始化过，直接返回
    if (g_default_strip != NULL && led_strip_global != NULL) {
        return;
    }

    // 使用新API创建默认灯带
    g_default_strip = ws2812b_init(LED_STRIP_GPIO_PIN, LED_STRIP_LED_COUNT);

    if (g_default_strip != NULL) {
        led_strip_global = g_default_strip->handle;
    }
}

/**
 * @brief 初始化WS2812B灯带（兼容层）
 */
void WS2812B_init(void)
{
    configure_led();
}

/**
 * @brief 设置指定LED灯的颜色数据
 *
 * 此函数通过ESP-IDF的led_strip驱动接口设置WS2812B灯带中特定LED灯的颜色。
 * 它首先使用led_strip_set_pixel函数设置指定LED灯的颜色值，
 *
 * @param index 指定要设置颜色的LED灯的索引
 * @param red 红色分量的强度，范围为0-255
 * @param green 绿色分量的强度，范围为0-255
 * @param blue 蓝色分量的强度，范围为0-255
 *
 * @note 不更新ws2812b的状态,只把颜色数据写到内存中
 */
void WS2812B_set_RGB(uint32_t index, uint8_t red, uint8_t green, uint8_t blue)
{
    // 设置指定LED灯的颜色值
    ESP_ERROR_CHECK(led_strip_set_pixel(led_strip_global, index, red, green, blue));
}

// 更新LED灯带，将设置的颜色值写入到LED灯带中
void WS2812B_update(void)
{
    // 更新LED灯带，将设置的颜色值写入到LED灯带中
    ESP_ERROR_CHECK(led_strip_refresh(led_strip_global));
}

/**
 * 清空WS2812B LED灯带的颜色
 *
 * 此函数的目的是将WS2812B LED灯带上的所有LED像素点的颜色清空，即将它们的颜色设置为黑色（RGB值为0,0,0）。
 * 它通过调用led_strip_clear函数来实现，该函数需要一个led_strip_handle_t类型的参数，该参数是一个全局变量。
 *
 * 注意：此函数假设led_strip_global变量已经在其他地方被正确初始化和配置。
 */
void WS2812B_clear(void)
{
    // 清空LED灯带，将所有像素点的颜色设置为黑色（0,0,0）
    ESP_ERROR_CHECK(led_strip_clear(led_strip_global));
}
/**
 * @brief 释放WS2812B灯带资源（兼容层）
 */
void WS2812B_deinit(void)
{
    if (g_default_strip != NULL) {
        ws2812b_deinit(g_default_strip);
        g_default_strip = NULL;
        led_strip_global = NULL;
    }
}

/**
 * @brief 设置WS2812B LED灯带上所有灯珠的颜色
 *
 * 该函数用于统一设置LED灯带上所有灯珠的RGB颜色值，并更新灯带状态。
 * 适用于需要同时控制整个灯带颜色的场景。
 *
 * @param red   红色分量值 (0-255)
 * @param green 绿色分量值 (0-255)
 * @param blue  蓝色分量值 (0-255)
 * @return 无返回值
 */
void WS2812B_adjust_color(uint8_t red, uint8_t green, uint8_t blue)
{
    // 遍历并设置每个LED灯珠的颜色
    for (int i = 0; i < LED_STRIP_LED_COUNT; i++)
    {
        WS2812B_set_RGB(i, red, green, blue);
    }

    // 将颜色数据发送到LED灯带，更新显示
    WS2812B_update();
}
void WS2812B_Off()
{
    // 遍历并设置每个LED灯珠的颜色
    for (int i = 0; i < LED_STRIP_LED_COUNT; i++)
    {
        WS2812B_set_RGB(i, 0, 0, 0);
    }

    // 将颜色数据发送到LED灯带，更新显示
    WS2812B_update();
}

// 光剑伸出效果函数
// 该函数用于控制WS2812B LED灯带，实现类似光剑伸出的效果
// 具体实现是通过逐个点亮LED灯带上的灯珠，从一端开始，逐渐点亮到另一端
// @param red 红色分量的强度，范围为0-255
// @param green 绿色分量的强度，范围为0-255
// @param blue 蓝色分量的强度，范围为0-255
// @param delay_ms 每次更新之间的时间间隔，单位为毫秒
void WS2812B_saber_extend(uint8_t red, uint8_t green, uint8_t blue, uint32_t delay_ms)
{
    // 遍历LED灯带上的每一个灯珠，从一端开始逐个点亮
    for (int i = 0; i < LED_STRIP_LED_COUNT; i++)
    {
        // 设置当前灯珠的颜色
        WS2812B_set_RGB(i, red, green, blue);
        // 更新LED灯带的状态
        WS2812B_update();
        // 添加延迟，控制光剑伸出的速度
        vTaskDelay(delay_ms / portTICK_PERIOD_MS);
    }
}

// 光剑收回效果函数
// 该函数用于控制WS2812B LED灯带，实现类似光剑收回的效果
// 具体实现是通过逐个熄灭LED灯带上的灯珠，从另一端开始，逐渐熄灭到一端
// @param delay_ms 每次更新之间的时间间隔，单位为毫秒
void WS2812B_saber_retract(uint32_t delay_ms)
{
    // 遍历LED灯带上的每一个灯珠，从最后一个开始逐个熄灭
    for (int i = LED_STRIP_LED_COUNT - 1; i >= 0; i--)
    {
        // 设置当前灯珠的颜色为黑色，即关闭灯珠
        WS2812B_set_RGB(i, 0, 0, 0);
        // 更新LED灯带的状态
        WS2812B_update();
        // 添加延迟，控制光剑收回的速度
        vTaskDelay(delay_ms / portTICK_PERIOD_MS);
    }
}

// 设置某个灯珠颜色
// 此函数用于设置指定索引的灯珠颜色，通过控制红色、绿色和蓝色的强度来实现颜色的变化
// 参数:
// index: 灯珠的索引，用于指定要设置颜色的灯珠位置
// red: 红色的强度，范围是0-255，其中0表示无红色，255表示最强红色
// green: 绿色的强度，范围是0-255，其中0表示无绿色，255表示最强绿色
// blue: 蓝色的强度，范围是0-255，其中0表示无蓝色，255表示最强蓝色
void WS2812B_set_pixel_color(uint32_t index, uint8_t red, uint8_t green, uint8_t blue)
{
    // 设置当前灯珠的颜色
    // 这里调用WS2812B_set_RGB函数来设置指定灯珠的RGB颜色值
    WS2812B_set_RGB(index, red, green, blue);

    // 更新LED灯带的状态
    // 调用WS2812B_update函数来更新灯带的状态，确保颜色设置生效
    WS2812B_update();
}

/**
 * @brief 实现WS2812B LED灯带的RGB呼吸灯效果
 *
 * 该函数将RGB颜色转换为HSV色彩空间，并通过调整亮度值(V)来实现呼吸灯效果。
 * 呼吸灯效果会循环指定次数，每次循环中亮度从0逐渐增加到255，然后再逐渐减少到0。
 *
 * @param cycles 呼吸灯循环次数，
 * @param delay_ms 每次亮度变化后的延时(毫秒)，控制呼吸速度
 * @param red RGB颜色中的红色分量(0-255)
 * @param green RGB颜色中的绿色分量(0-255)
 * @param blue RGB颜色中的蓝色分量(0-255)
 * @return 无返回值
 */
void WS2812B_breath_rgb(uint16_t cycles, uint32_t delay_ms, uint8_t red, uint8_t green, uint8_t blue)
{
    // RGB到HSV颜色空间转换
    // 计算最大值、最小值和差值
    float r = red / 255.0f;
    float g = green / 255.0f;
    float b = blue / 255.0f;

    float max = fmaxf(fmaxf(r, g), b);
    float min = fminf(fminf(r, g), b);
    float delta = max - min;

    float hue = 0.0f;
    float saturation = (max > 0.0f) ? (delta / max) : 0.0f;

    // 计算色调(Hue)分量
    if (delta > 0.0f)
    {
        if (max == r)
        {
            hue = (g - b) / delta;
        }
        else if (max == g)
        {
            hue = 2.0f + (b - r) / delta;
        }
        else
        {
            hue = 4.0f + (r - g) / delta;
        }
        hue *= 60.0f;
        if (hue < 0.0f)
            hue += 360.0f;
    }

    // 将浮点HSV值转换为整数表示
    uint16_t h = (uint16_t)hue;
    uint8_t s = (uint8_t)(saturation * 255);

    // 呼吸灯效果实现
    uint8_t brightness = 0;
    int8_t direction = 1; // 1=增加, -1=减少
    while (cycles != 0)
    {
        // 设置所有LED为当前HSV颜色(固定色调和饱和度，只改变亮度)
        for (uint8_t i = 0; i < LED_STRIP_LED_COUNT; i++)
        {
            ESP_ERROR_CHECK(led_strip_set_pixel_hsv(led_strip_global, i, h, s, brightness));
        }
        WS2812B_update();

        // 调整亮度值
        brightness += direction;

        // 当亮度达到极值时反转方向
        if (brightness >= 255)
        {
            brightness = 255;
            direction = -1;
        }
        else if (brightness <= 0)
        {
            brightness = 0;
            direction = 1;
        }
        // 延时控制呼吸速度
        vTaskDelay(delay_ms / portTICK_PERIOD_MS);
        vTaskDelay(5 / portTICK_PERIOD_MS); // 强制延时
    }
}

/**
 * @brief 实现WS2812B灯带的跑马灯效果（简化版）
 *
 * 该函数通过逐帧移动点亮LED的位置，实现跑马灯的流动效果。
 * 默认设置：宽度为LED总数的1/4，方向从左到右
 *
 * @param red 红色分量(0-255)
 * @param green 绿色分量(0-255)
 * @param blue 蓝色分量(0-255)
 * @param speed_ms 每次移动的间隔时间(毫秒)
 * @param cycles 循环
 */
void WS2812B_marquee(uint8_t red, uint8_t green, uint8_t blue,
                     uint32_t speed_ms, uint16_t cycles)
{
    // 设置默认参数
    uint8_t width = LED_STRIP_LED_COUNT / 4; // 默认宽度为LED总数的1/4
    uint8_t direction = 0;                   // 默认从左到右方向

    // 初始化位置
    uint16_t position = (direction == 0) ? 0 : LED_STRIP_LED_COUNT - width;
    int8_t move_dir = (direction == 0) ? 1 : -1;

    while (cycles != 0)
    {
        // 清空灯带
        WS2812B_clear();

        // 设置当前点亮区域的LEDs
        for (uint8_t i = 0; i < width; i++)
        {
            uint16_t led_pos = position + i;
            if (led_pos < LED_STRIP_LED_COUNT)
            {
                WS2812B_set_RGB(led_pos, red, green, blue);
            }
        }

        // 更新显示
        WS2812B_update();

        // 移动位置
        position += move_dir;

        // 检查边界并重置位置
        if (direction == 0 && position >= LED_STRIP_LED_COUNT)
        {
            position = 0;
            if (cycles != 0)
                cycles--;
        }
        else if (direction == 1 && position >= LED_STRIP_LED_COUNT)
        {
            position = LED_STRIP_LED_COUNT - width;
            if (cycles != 0)
                cycles--;
        }

        vTaskDelay(5 / portTICK_PERIOD_MS); // 强制延时5ms
        // 延时控制速度
        vTaskDelay(speed_ms / portTICK_PERIOD_MS);
    }
}

/**
 * @brief 在WS2812B LED灯带上生成彩虹效果
 *
 * 该函数通过循环改变LED灯珠的HSV色调值，产生彩虹流动效果。
 * 每个LED灯珠的颜色基于基准色调加上位置偏移量计算得出，基准色调会不断递增形成动画效果。
 *
 * @param delay_ms 每次颜色更新后的延迟时间（毫秒），控制动画速度
 * @param k 循环
 * @return 无返回值
 */
void WS2812B_rainbow(uint32_t delay_ms, uint16_t k)
{
    static uint16_t hue = 0; // 静态变量保存当前基准色调值

    while (k != 0)
    {
        // 为每个LED灯珠设置HSV颜色值
        // 颜色计算：基准色调hue加上基于灯珠位置的偏移量，形成彩虹色带
        for (int i = 0; i < LED_STRIP_LED_COUNT; i++)
        {
            uint16_t current_hue = (hue + (i * 360 / LED_STRIP_LED_COUNT)) % 360;
            ESP_ERROR_CHECK(led_strip_set_pixel_hsv(led_strip_global, i, current_hue, 255, 255));
        }

        // 更新LED灯带显示并调整基准色调
        WS2812B_update();
        hue = (hue + 1) % 360;

        vTaskDelay(5 / portTICK_PERIOD_MS); // 强制延时5ms
        // 控制动画帧率和持续时间
        vTaskDelay(delay_ms / portTICK_PERIOD_MS);
    }
}

/*
8*8 LED灯带
 7, 6, 5, 4, 3, 2, 1, 0,
 8, 9,10,11,12,13,14,15,
23,22,21,20,19,18,17,16,
24,25,26,27,28,29,30,31,
39,38,37,36,35,34,33,32,
40,41,42,43,44,45,46,47,
55,54,53,52,51,50,49,48,
56,57,58,59,60,61,62,63
*/

/**
 * @brief 8x8矩阵屏显示函数（S型扫描，低位在前）
 *
 * 此函数用于控制WS2812B LED灯带，实现一个8x8的点阵显示屏。
 * 灯珠排列顺序为S型，水平扫描，从右到左，从上到下，低位在前。
 * 输入参数是一个包含8个8位元素的数组，每个元素代表一行中哪些灯珠应该亮起。
 *
 * 示例：
 * - data[0] = 0x10 表示第0行第4个灯亮（从右往左数）
 * - data[3] = 0x12 表示第3行第1和第4个灯亮（从右往左数），即第27和第30个灯亮
 *
 * @param data 一个包含8个8位元素的数组，表示每一行要亮的灯珠位置
 * @param red 红色分量值
 * @param green 绿色分量值
 * @param blue 蓝色分量值
 */
void WS2812B_matrix_8x8(uint8_t *data, uint8_t red, uint8_t green, uint8_t blue)
{
    // 遍历每一行（共8行）
    for (int row = 0; row < 8; row++)
    {
        // 获取当前行的数据字节
        uint8_t byte = data[row];

        // 遍历当前行的每一位（共8列）
        for (int col = 0; col < 8; col++)
        {
            int index; // 当前灯珠的索引

            // 根据行号判断灯珠排列方向
            // 修改 WS2812B_matrix_8x8 函数中的排列逻辑
            if (row % 2 == 0)
            {
                // 偶数行：改为从左到右排列
                index = row * 8 + col;
            }
            else
            {
                // 奇数行：改为从右到左排列
                index = row * 8 + (7 - col);
            }

            // 判断当前位是否为1（低位在前）
            // (byte >> col) & 0x01 将数据字节的当前位移到最低位，并与0x01进行按位与操作
            if ((byte >> col) & 0x01)
            {
                // 如果是1，点亮对应的灯珠
                // 设置指定索引的灯珠颜色为传入的RGB值
                WS2812B_set_RGB(index, red, green, blue);
            }
            else
            {
                // 如果是0，关闭对应的灯珠
                // 设置指定索引的灯珠颜色为黑色（0, 0, 0），即关闭
                WS2812B_set_RGB(index, 0, 0, 0);
            }
        }
    }

    // 更新LED灯带的状态
    // 调用更新函数将所有设置的颜色写入到实际的LED灯带上
    WS2812B_update();
}

/**
 * @brief 16x16矩阵屏显示函数（自定义灯珠映射）
 *
 * 此函数用于控制WS2812B LED灯带，实现一个16x16的点阵显示屏。
 * 使用 uint16_t 数组表示每一行的LED状态（共16位）。
 * 灯珠排列顺序为给定的特定顺序：240,239,208,207,...,16,15（高位在前）
 *
 * 示例：
 * - data[0] = 0x8000 表示第0行最高位亮（即索引240）
 * - data[0] = 0x0001 表示第0行最低位亮（即索引15）
 *
 * @param data 一个包含16个uint16_t元素的数组，表示每一行要亮的灯珠位置
 * @param red 红色分量值
 * @param green 绿色分量值
 * @param blue 蓝色分量值
 */
void WS2812B_matrix_16x16_custom(uint16_t data[16], uint8_t red, uint8_t green, uint8_t blue)
{
    // 定义每行16个灯珠的索引映射表（从高位到低位）
    const int index_map[16][16] = {
        {240, 239, 208, 207, 176, 175, 144, 143, 112, 111, 80, 79, 48, 47, 16, 15},
        {241, 238, 209, 206, 177, 174, 145, 142, 113, 110, 81, 78, 49, 46, 17, 14},
        {242, 237, 210, 205, 178, 173, 146, 141, 114, 109, 82, 77, 50, 45, 18, 13},
        {243, 236, 211, 204, 179, 172, 147, 140, 115, 108, 83, 76, 51, 44, 19, 12},
        {244, 235, 212, 203, 180, 171, 148, 139, 116, 107, 84, 75, 52, 43, 20, 11},
        {245, 234, 213, 202, 181, 170, 149, 138, 117, 106, 85, 74, 53, 42, 21, 10},
        {246, 233, 214, 201, 182, 169, 150, 137, 118, 105, 86, 73, 54, 41, 22, 9},
        {247, 232, 215, 200, 183, 168, 151, 136, 119, 104, 87, 72, 55, 40, 23, 8},
        {248, 231, 216, 199, 184, 167, 152, 135, 120, 103, 88, 71, 56, 39, 24, 7},
        {249, 230, 217, 198, 185, 166, 153, 134, 121, 102, 89, 70, 57, 38, 25, 6},
        {250, 229, 218, 197, 186, 165, 154, 133, 122, 101, 90, 69, 58, 37, 26, 5},
        {251, 228, 219, 196, 187, 164, 155, 132, 123, 100, 91, 68, 59, 36, 27, 4},
        {252, 227, 220, 195, 188, 163, 156, 131, 124, 99, 92, 67, 60, 35, 28, 3},
        {253, 226, 221, 194, 189, 162, 157, 130, 125, 98, 93, 66, 61, 34, 29, 2},
        {254, 225, 222, 193, 190, 161, 158, 129, 126, 97, 94, 65, 62, 33, 30, 1},
        {255, 224, 223, 192, 191, 160, 159, 128, 127, 96, 95, 64, 63, 32, 31, 0}};

    // 遍历每一行（共16行）
    for (int row = 0; row < 16; row++)
    {
        uint16_t line_data = data[row]; // 获取当前行的16位数据

        // 遍历当前行的每一位（共16位）
        for (int bit_pos = 0; bit_pos < 16; bit_pos++)
        {
            int index = index_map[row][bit_pos]; // 获取当前行当前位对应的LED索引

            // 判断当前位是否为1（高位在前）
            if ((line_data >> (15 - bit_pos)) & 0x01)
            {
                // 如果是1，点亮对应的灯珠
                WS2812B_set_RGB(index, red, green, blue);
            }
            else
            {
                // 如果是0，关闭对应的灯珠
                WS2812B_set_RGB(index, 0, 0, 0); // 设置为黑色（关闭）
            }
        }
    }

    // 更新LED灯带的状态
    WS2812B_update();
}

/**
 * @brief 控制三张16x16矩阵屏拼接显示（48x16 LED 屏幕）
 *
 * 使用 uint16_t data[3][16] 表示每行的LED状态（共48位）
 * 映射顺序参考提供的LED索引表：高位在前
 *
 * @param data 一个包含3块、每块16行的uint16_t数据数组
 * @param red 红色分量值
 * @param green 绿色分量值
 * @param blue 蓝色分量值
 */
void WS2812B_matrix_48x16_triple(uint16_t data[3][16], uint8_t red, uint8_t green, uint8_t blue)
{
    // 定义完整的48x16灯珠索引映射表（高位在前）
    const int index_map[16][48] = {
        {496, 495, 464, 463, 432, 431, 400, 399, 368, 367, 336, 335, 304, 303, 272, 271, 240, 239, 208, 207, 176, 175, 144, 143, 112, 111, 80, 79, 48, 47, 16, 15,
         752, 751, 720, 719, 688, 687, 656, 655, 624, 623, 592, 591, 560, 559, 528, 527},
        {497, 494, 465, 462, 433, 430, 401, 398, 369, 366, 337, 334, 305, 302, 273, 270, 241, 238, 209, 206, 177, 174, 145, 142, 113, 110, 81, 78, 49, 46, 17, 14,
         753, 750, 721, 718, 689, 686, 657, 654, 625, 622, 593, 590, 561, 558, 529, 526},
        {498, 493, 466, 461, 434, 429, 402, 397, 370, 365, 338, 333, 306, 301, 274, 269, 242, 237, 210, 205, 178, 173, 146, 141, 114, 109, 82, 77, 50, 45, 18, 13,
         754, 749, 722, 717, 690, 685, 658, 653, 626, 621, 594, 589, 562, 557, 530, 525},
        {499, 492, 467, 460, 435, 428, 403, 396, 371, 364, 339, 332, 307, 300, 275, 268, 243, 236, 211, 204, 179, 172, 147, 140, 115, 108, 83, 76, 51, 44, 19, 12,
         755, 748, 723, 716, 691, 684, 659, 652, 627, 620, 595, 588, 563, 556, 531, 524},
        {500, 491, 468, 459, 436, 427, 404, 395, 372, 363, 340, 331, 308, 299, 276, 267, 244, 235, 212, 203, 180, 171, 148, 139, 116, 107, 84, 75, 52, 43, 20, 11,
         756, 747, 724, 715, 692, 683, 660, 651, 628, 619, 596, 587, 564, 555, 532, 523},
        {501, 490, 469, 458, 437, 426, 405, 394, 373, 362, 341, 330, 309, 298, 277, 266, 245, 234, 213, 202, 181, 170, 149, 138, 117, 106, 85, 74, 53, 42, 21, 10,
         757, 746, 725, 714, 693, 682, 661, 650, 629, 618, 597, 586, 565, 554, 533, 522},
        {502, 489, 470, 457, 438, 425, 406, 393, 374, 361, 342, 329, 310, 297, 278, 265, 246, 233, 214, 201, 182, 169, 150, 137, 118, 105, 86, 73, 54, 41, 22, 9,
         758, 745, 726, 713, 694, 681, 662, 649, 630, 617, 598, 585, 566, 553, 534, 521},
        {503, 488, 471, 456, 439, 424, 407, 392, 375, 360, 343, 328, 311, 296, 279, 264, 247, 232, 215, 200, 183, 168, 151, 136, 119, 104, 87, 72, 55, 40, 23, 8,
         759, 744, 727, 712, 695, 680, 663, 648, 631, 616, 599, 584, 567, 552, 535, 520},
        {504, 487, 472, 455, 440, 423, 408, 391, 376, 359, 344, 327, 312, 295, 280, 263, 248, 231, 216, 199, 184, 167, 152, 135, 120, 103, 88, 71, 56, 39, 24, 7,
         760, 743, 728, 711, 696, 679, 664, 647, 632, 615, 600, 583, 568, 551, 536, 519},
        {505, 486, 473, 454, 441, 422, 409, 390, 377, 358, 345, 326, 313, 294, 281, 262, 249, 230, 217, 198, 185, 166, 153, 134, 121, 102, 89, 70, 57, 38, 25, 6,
         761, 742, 729, 710, 697, 678, 665, 646, 633, 614, 601, 582, 569, 550, 537, 518},
        {506, 485, 474, 453, 442, 421, 410, 389, 378, 357, 346, 325, 314, 293, 282, 261, 250, 229, 218, 197, 186, 165, 154, 133, 122, 101, 90, 69, 58, 37, 26, 5,
         762, 741, 730, 709, 698, 677, 666, 645, 634, 613, 602, 581, 570, 549, 538, 517},
        {507, 484, 475, 452, 443, 420, 411, 388, 379, 356, 347, 324, 315, 292, 283, 260, 251, 228, 219, 196, 187, 164, 155, 132, 123, 100, 91, 68, 59, 36, 27, 4,
         763, 740, 731, 708, 699, 676, 667, 644, 635, 612, 603, 580, 571, 548, 539, 516},
        {508, 483, 476, 451, 444, 419, 412, 387, 380, 355, 348, 323, 316, 291, 284, 259, 252, 227, 220, 195, 188, 163, 156, 131, 124, 99, 92, 67, 60, 35, 28, 3,
         764, 739, 732, 707, 700, 675, 668, 643, 636, 611, 604, 579, 572, 547, 540, 515},
        {509, 482, 477, 450, 445, 418, 413, 386, 381, 354, 349, 322, 317, 290, 285, 258, 253, 226, 221, 194, 189, 162, 157, 130, 125, 98, 93, 66, 61, 34, 29, 2,
         765, 738, 733, 706, 701, 674, 669, 642, 637, 610, 605, 578, 573, 546, 541, 514},
        {510, 481, 478, 449, 446, 417, 414, 385, 382, 353, 350, 321, 318, 289, 286, 257, 254, 225, 222, 193, 190, 161, 158, 129, 126, 97, 94, 65, 62, 33, 30, 1,
         766, 737, 734, 705, 702, 673, 670, 641, 638, 609, 606, 577, 574, 545, 542, 513},
        {511, 480, 479, 448, 447, 416, 415, 384, 383, 352, 351, 320, 319, 288, 287, 256, 255, 224, 223, 192, 191, 160, 159, 128, 127, 96, 95, 64, 63, 32, 31, 0,
         767, 736, 735, 704, 703, 672, 671, 640, 639, 608, 607, 576, 575, 544, 543, 512}};

    // 遍历每一行（共16行）
    for (int row = 0; row < 16; row++)
    {
        uint16_t line_data_0 = data[0][row]; // 左边矩阵数据
        uint16_t line_data_1 = data[1][row]; // 中间矩阵数据
        uint16_t line_data_2 = data[2][row]; // 右边矩阵数据

        // 遍历每一位（共48位）
        for (int bit_pos = 0; bit_pos < 48; bit_pos++)
        {
            int index = index_map[row][bit_pos]; // 获取当前行当前位对应的LED索引

            // 判断当前位属于哪一块屏幕
            uint16_t line_data;
            if (bit_pos < 16)
            {
                line_data = line_data_0;
            }
            else if (bit_pos < 32)
            {
                line_data = line_data_1;
            }
            else
            {
                line_data = line_data_2;
            }

            // 判断当前位是否为1（高位在前）
            if ((line_data >> (15 - (bit_pos % 16))) & 0x01)
            {
                // 如果是1，点亮对应的灯珠
                WS2812B_set_RGB(index, red, green, blue);
            }
            else
            {
                // 如果是0，关闭对应的灯珠
                WS2812B_set_RGB(index, 0, 0, 0); // 设置为黑色（关闭）
            }
        }
    }

    // 更新LED灯带的状态
    WS2812B_update();
}

/**
 * @brief 逐行显示8x8的WS2812B矩阵动画
 *
 * 该函数通过逐行更新LED矩阵来创建动画效果。每行数据在显示后会有一个短暂的延迟，
 * 以此来实现动画的视觉效果。
 *
 * @param data 8x8的双层数组，代表LED矩阵的8行像素值
 * @param red 红色的亮度值，范围0-255
 * @param green 绿色的亮度值，范围0-255
 * @param blue 蓝色的亮度值，范围0-255
 */
void WS2812B_matrix_8X8_animation(uint8_t data[8][8], uint8_t red, uint8_t green, uint8_t blue)
{
    // 遍历每一行数据
    for (int i = 0; i < 8; i++)
    {
        // 调用函数显示当前行的数据
        WS2812B_matrix_8x8(data[i], red, green, blue);
        // 延时
        vTaskDelay(125 / portTICK_PERIOD_MS);
    }
}

/**
 * @brief 在16x16的WS2812B LED矩阵上逐行显示动画效果
 *
 * 该函数通过循环调用 `WS2812B_matrix_16x16_custom` 来更新每一行数据，
 * 并在每帧之间加入固定延迟，以形成动画效果。
 *
 * @param data 一个二维数组，包含16行的LED矩阵每行的显示数据（每个元素为16位）
 * @param red 红色分量值
 * @param green 绿色分量值
 * @param blue 蓝色分量值
 */
void WS2812B_matrix_16X16_animation(uint16_t data[8][16], uint8_t red, uint8_t green, uint8_t blue)
{
    for (int i = 0; i < 8; i++)
    {
        // 显示当前行的数据
        WS2812B_matrix_16x16_custom(data[i], red, green, blue);

        // 延迟时间控制动画速度
        vTaskDelay(200 / portTICK_PERIOD_MS); // 定义宏：#define MS_TO_TICKS(ms) ((ms) / portTICK_PERIOD_MS)
    }
}
