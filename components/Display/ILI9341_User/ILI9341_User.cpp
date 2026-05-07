/**
 * @file ILI9341_User.cpp
 * @brief ILI9341 LCD + XPT2046 Touch 驱动封装层实现（基于 espressif__esp32_display_panel）
 *
 * 这是一个 C++ 实现的底层驱动，对外通过 extern "C" 导出 C 语言接口
 * 封装了 espressif__esp32_display_panel 的 ILI9341 和 XPT2046 驱动
 * 提供简单易用的 C 语言接口，方便在 ESP-IDF 项目中使用
 *
 * 注意：本驱动已包含 XPT2046 触摸屏驱动，显示屏和触摸屏共享同一个 SPI 总线
 */

#include "ILI9341_User.h"

// 使用 C++ 实现底层驱动，通过 extern "C" 导出 C 接口
// 因为 espressif__esp32_display_panel 是 C++ 库，必须用 C++ 编译
// 但对外提供纯 C 语言接口

extern "C"
{

    // 日志标签
    static const char *TAG = "ILI9341";

    // 全局对象指针（使用 shared_ptr 管理生命周期）
    static std::shared_ptr<esp_panel::drivers::LCD> g_lcd = nullptr;
    static std::shared_ptr<esp_panel::drivers::Backlight> g_backlight = nullptr;
    static std::shared_ptr<esp_panel::drivers::BusSPI> g_spi_bus = nullptr;   // LCD 的 SPI 总线
    static std::shared_ptr<esp_panel::drivers::BusSPI> g_touch_bus = nullptr; // 触摸屏的 SPI 总线（复用 host）
    static std::shared_ptr<esp_panel::drivers::Touch> g_touch = nullptr;

    // 触摸中断标志（用于中断回调和主程序通信）
    static volatile bool g_touch_interrupted = false;

    // 保存屏幕尺寸
    static int g_screen_width = 320;
    static int g_screen_height = 240;

    // 默认配置（ESP32-S3 常用配置，不含触摸）
    static const ILI9341_Config_t g_default_config = {
        .mosi_pin = 19,            // MOSI 引脚（共享）
        .miso_pin = 21,            // MISO 引脚（共享，触摸屏需要）
        .sclk_pin = 18,            // SCLK 引脚（共享）
        .lcd_cs_pin = 4,           // LCD CS 引脚
        .lcd_dc_pin = 5,           // LCD DC 引脚
        .touch_cs_pin = 6,         // 触摸 CS 引脚
        .touch_int_pin = 7,        // 触摸中断引脚（低电平触发，触摸时为低电平）
        .rst_pin = 3,              // RST 引脚
        .bl_pin = 2,               // 背光引脚
        .width = 240,              // 屏幕宽度
        .height = 320,             // 屏幕高度
        .color_bits = 16,          // 16 位色彩（RGB565）
        .spi_freq = 20000000,      // 20MHz LCD SPI 频率
        .touch_spi_freq = 5000000, // 1MHz 触摸 SPI 频率
        .rgb_reverse = true,       // ILI9341 通常需要 BGR 顺序
        .rst_active_high = 0,      // 低电平复位
        .bl_on_high = 1,           // 高电平开启背光
        .enable_touch = true,      // 默认启用触摸
        .touch_swap_xy = false,    // 触摸屏 XY 轴交换
        .touch_mirror_x = false,   // 触摸屏 X 轴镜像
        .touch_mirror_y = false,   // 触摸屏 Y 轴镜像
    };

    /**
     * @brief 获取或使用默认配置
     *
     * @param config 用户提供的配置，可为 NULL
     * @return 使用的配置指针
     */
    static const ILI9341_Config_t *get_config_or_default(const ILI9341_Config_t *config)
    {
        if (config == NULL)
        {
            ESP_LOGI(TAG, "使用默认配置初始化");
            return &g_default_config;
        }
        ESP_LOGI(TAG, "使用用户自定义配置初始化");
        return config;
    }

    esp_err_t ILI9341_Init(const ILI9341_Config_t *config)
    {
        ESP_LOGI(TAG, "========================================");
        ESP_LOGI(TAG, "正在初始化 ILI9341 显示屏...");
        ESP_LOGI(TAG, "========================================");

        // 如果已经初始化，先反初始化
        if (g_lcd != nullptr || g_backlight != nullptr)
        {
            ESP_LOGW(TAG, "显示屏已经初始化，先执行反初始化...");
            ILI9341_Deinit();
        }

        const ILI9341_Config_t *cfg = get_config_or_default(config);

        // 保存屏幕尺寸
        g_screen_width = cfg->width;
        g_screen_height = cfg->height;

        // 1. 创建背光对象（如果配置了背光引脚）
        if (cfg->bl_pin >= 0)
        {
            ESP_LOGI(TAG, "初始化背光控制，引脚: %d", cfg->bl_pin);
            g_backlight = std::make_shared<esp_panel::drivers::BacklightPWM_LEDC>(
                cfg->bl_pin,
                cfg->bl_on_high);

            if (g_backlight == nullptr)
            {
                ESP_LOGE(TAG, "创建背光对象失败");
                return ESP_FAIL;
            }

            if (!g_backlight->begin())
            {
                ESP_LOGE(TAG, "初始化背光失败");
                g_backlight = nullptr;
                return ESP_FAIL;
            }

            // 打开背光
            g_backlight->on();
            ESP_LOGI(TAG, "背光初始化成功并已打开");
        }
        else
        {
            ESP_LOGW(TAG, "未配置背光引脚，跳过背光初始化");
        }

        // 2. 创建 SPI 总线（共享给 LCD 和触摸屏）
        ESP_LOGI(TAG, "正在创建 SPI 总线...");
        ESP_LOGI(TAG, "  MOSI 引脚: %d (共享)", cfg->mosi_pin);
        ESP_LOGI(TAG, "  MISO 引脚: %d (共享)", cfg->miso_pin);
        ESP_LOGI(TAG, "  SCLK 引脚: %d (共享)", cfg->sclk_pin);
        ESP_LOGI(TAG, "  LCD CS 引脚:  %d", cfg->lcd_cs_pin);
        ESP_LOGI(TAG, "  LCD DC 引脚:  %d", cfg->lcd_dc_pin);

        g_spi_bus = std::make_shared<esp_panel::drivers::BusSPI>(
            cfg->lcd_cs_pin,
            cfg->lcd_dc_pin,
            cfg->sclk_pin,
            cfg->mosi_pin,
            cfg->miso_pin);

        if (g_spi_bus == nullptr)
        {
            ESP_LOGE(TAG, "创建 SPI 总线对象失败");
            ILI9341_Deinit();
            return ESP_FAIL;
        }

        // 设置 LCD SPI 频率
        g_spi_bus->configSPI_FreqHz(cfg->spi_freq);

        // 初始化总线
        if (!g_spi_bus->begin())
        {
            ESP_LOGE(TAG, "初始化 SPI 总线失败");
            ILI9341_Deinit();
            return ESP_FAIL;
        }

        ESP_LOGI(TAG, "SPI 总线初始化成功，LCD 频率: %d MHz", cfg->spi_freq / 1000000);

        // 3. 创建 LCD 对象（ILI9341）
        ESP_LOGI(TAG, "正在创建 ILI9341 LCD 对象...");
        ESP_LOGI(TAG, "  屏幕尺寸: %d x %d 像素", cfg->width, cfg->height);
        ESP_LOGI(TAG, "  色彩深度: %d 位", cfg->color_bits);
        ESP_LOGI(TAG, "  复位引脚: %d", cfg->rst_pin);
        ESP_LOGI(TAG, "  RGB 顺序: %s", cfg->rgb_reverse ? "BGR" : "RGB");

        // 配置 LCD
        esp_panel::drivers::LCD::Config lcd_config = {
            .device = esp_panel::drivers::LCD::DevicePartialConfig{
                .reset_gpio_num = cfg->rst_pin,
                .rgb_ele_order = cfg->rgb_reverse ? LCD_RGB_ELEMENT_ORDER_BGR : LCD_RGB_ELEMENT_ORDER_RGB,
                .bits_per_pixel = cfg->color_bits,
                .flags_reset_active_high = cfg->rst_active_high,
            },
            .vendor = esp_panel::drivers::LCD::VendorPartialConfig{
                .hor_res = cfg->width,
                .ver_res = cfg->height,
            },
        };

        g_lcd = std::make_shared<esp_panel::drivers::LCD_ILI9341>(g_spi_bus.get(), lcd_config);

        if (g_lcd == nullptr)
        {
            ESP_LOGE(TAG, "创建 ILI9341 对象失败");
            ILI9341_Deinit();
            return ESP_FAIL;
        }

        // 初始化 LCD
        ESP_LOGI(TAG, "正在初始化 LCD...");
        if (!g_lcd->init())
        {
            ESP_LOGE(TAG, "初始化 ILI9341 失败");
            ILI9341_Deinit();
            return ESP_FAIL;
        }

        // 复位 LCD
        ESP_LOGI(TAG, "正在复位 LCD...");
        if (!g_lcd->reset())
        {
            ESP_LOGE(TAG, "复位 ILI9341 失败");
            ILI9341_Deinit();
            return ESP_FAIL;
        }

        // 开始 LCD
        ESP_LOGI(TAG, "正在启动 LCD...");
        if (!g_lcd->begin())
        {
            ESP_LOGE(TAG, "启动 ILI9341 失败");
            ILI9341_Deinit();
            return ESP_FAIL;
        }

        // 打开显示
        if (g_lcd->getBasicAttributes().basic_bus_spec.isFunctionValid(
                esp_panel::drivers::LCD::BasicBusSpecification::FUNC_DISPLAY_ON_OFF))
        {
            g_lcd->setDisplayOnOff(true);
            ESP_LOGI(TAG, "显示屏已打开");
        }

        ESP_LOGI(TAG, "========================================");
        ESP_LOGI(TAG, "ILI9341 初始化成功！");
        ESP_LOGI(TAG, "========================================");

        // 清屏为色
        ESP_LOGI(TAG, "正在清屏为蓝色...");
        ILI9341_Clear(ILI9341_COLOR_BLUE);

        // 4. 初始化触摸屏（如果启用）
        if (cfg->enable_touch && cfg->touch_cs_pin >= 0)
        {
            ESP_LOGI(TAG, "========================================");
            ESP_LOGI(TAG, "正在初始化 XPT2046 触摸屏...");
            ESP_LOGI(TAG, "========================================");

            // 配置触摸屏
            ESP_LOGI(TAG, "  触摸 CS 引脚: %d", cfg->touch_cs_pin);
            ESP_LOGI(TAG, "  触摸中断引脚: %d", cfg->touch_int_pin);
            ESP_LOGI(TAG, "  触摸 SPI 频率: %d kHz", cfg->touch_spi_freq / 1000);
            ESP_LOGI(TAG, "  复用 LCD 的 SPI Host (不重新初始化)");

            // 为触摸屏创建独立的 BusSPI 实例，复用 LCD 的 SPI host
            esp_panel::drivers::BusSPI::Config touch_bus_config = {
                .host_id = SPI2_HOST, // 使用与 LCD 相同的 host
                .host = std::nullopt, // 不初始化 host，复用已存在的
                .control_panel = (esp_panel::drivers::BusSPI::ControlPanelFullConfig)
                    ESP_LCD_TOUCH_IO_SPI_XPT2046_CONFIG(cfg->touch_cs_pin),
            };
            // 设置触摸屏的 SPI 频率
            std::get<esp_panel::drivers::BusSPI::ControlPanelFullConfig>(touch_bus_config.control_panel).pclk_hz = cfg->touch_spi_freq;

            // 创建触摸屏的 SPI bus 实例（复用 host）
            g_touch_bus = std::make_shared<esp_panel::drivers::BusSPI>(touch_bus_config);
            if (g_touch_bus == nullptr)
            {
                ESP_LOGE(TAG, "创建触摸屏 SPI bus 失败");
                ILI9341_Deinit();
                return ESP_FAIL;
            }

            // 初始化触摸屏 bus
            if (!g_touch_bus->begin())
            {
                ESP_LOGE(TAG, "初始化触摸屏 SPI bus 失败");
                g_touch_bus = nullptr;
                ILI9341_Deinit();
                return ESP_FAIL;
            }

            // 触摸屏设备配置
            esp_panel::drivers::Touch::Config touch_config = {
                .device = esp_panel::drivers::Touch::DevicePartialConfig{
                    .x_max = cfg->width,
                    .y_max = cfg->height,
                    .rst_gpio_num = -1,
                    .int_gpio_num = cfg->touch_int_pin >= 0 ? cfg->touch_int_pin : -1,
                },
            };

            // 创建触摸对象
            g_touch = std::make_shared<esp_panel::drivers::TouchXPT2046>(
                g_touch_bus.get(),
                touch_config);

            // 配置触摸中断（如果启用了中断引脚）- 在初始化之前配置
            if (cfg->touch_int_pin >= 0)
            {
                ESP_LOGI(TAG, "配置触摸中断：引脚 %d，低电平触发", cfg->touch_int_pin);

                // 根据错误消息，此函数需要在 init/begin 之前调用
                g_touch->configInterruptActiveLevel(0); // XPT2046 中断为低电平有效
            }

            // 初始化触摸屏
            if (!g_touch->begin())
            {
                ESP_LOGE(TAG, "初始化 XPT2046 失败");
                g_touch = nullptr;
                ILI9341_Deinit();
                return ESP_FAIL;
            }

            // 配置触摸坐标变换（在初始化之后）
            ESP_LOGI(TAG, "配置触摸坐标变换...");
            g_touch->swapXY(cfg->touch_swap_xy);
            g_touch->mirrorX(cfg->touch_mirror_x);
            g_touch->mirrorY(cfg->touch_mirror_y);

            // 配置触摸中断回调（在初始化之后）
            if (cfg->touch_int_pin >= 0 && g_touch->isInterruptEnabled())
            {
                // 定义正确签名的静态函数作为回调
                static auto interrupt_callback = [](void *user_data) -> bool
                {
                    g_touch_interrupted = true;
                    return false; // 不阻塞中断
                };
                g_touch->attachInterruptCallback(interrupt_callback);
                ESP_LOGI(TAG, "触摸中断已启用");
            }
            else if (cfg->touch_int_pin >= 0)
            {
                ESP_LOGW(TAG, "触摸中断配置失败，将使用轮询模式");
            }
            else
            {
                ESP_LOGI(TAG, "触摸中断未配置，将使用轮询模式");
            }

            ESP_LOGI(TAG, "========================================");
            ESP_LOGI(TAG, "XPT2046 触摸屏初始化成功！");
            ESP_LOGI(TAG, "========================================");
        }
        else
        {
            ESP_LOGI(TAG, "触摸功能未启用");
        }

        return ESP_OK;
    }

    esp_err_t ILI9341_Deinit(void)
    {
        ESP_LOGI(TAG, "正在反初始化 ILI9341...");

        // 释放对象（shared_ptr 会自动管理资源）
        // 按照依赖关系的相反顺序释放：触摸屏 -> 触摸屏总线 -> LCD -> LCD总线 -> 背光
        g_touch = nullptr;     // 先释放触摸屏（依赖触摸屏 SPI 总线）
        g_touch_bus = nullptr; // 再释放触摸屏 SPI 总线
        g_lcd = nullptr;       // 再释放 LCD（依赖 LCD SPI 总线）
        g_spi_bus = nullptr;   // 最后释放 LCD SPI 总线（最后释放，host 也会被释放）
        g_backlight = nullptr; // 背光独立，可以随时释放

        ESP_LOGI(TAG, "ILI9341 反初始化完成");

        return ESP_OK;
    }

    esp_err_t ILI9341_Reset(void)
    {
        if (g_lcd == nullptr)
        {
            ESP_LOGE(TAG, "显示屏未初始化，无法复位");
            return ESP_ERR_INVALID_STATE;
        }

        ESP_LOGI(TAG, "正在复位显示屏...");
        if (!g_lcd->reset())
        {
            ESP_LOGE(TAG, "复位显示屏失败");
            return ESP_FAIL;
        }

        ESP_LOGI(TAG, "显示屏复位成功");
        return ESP_OK;
    }

    esp_err_t ILI9341_DisplayOn(void)
    {
        if (g_lcd == nullptr)
        {
            ESP_LOGE(TAG, "显示屏未初始化");
            return ESP_ERR_INVALID_STATE;
        }

        if (!g_lcd->getBasicAttributes().basic_bus_spec.isFunctionValid(
                esp_panel::drivers::LCD::BasicBusSpecification::FUNC_DISPLAY_ON_OFF))
        {
            ESP_LOGW(TAG, "不支持显示开关功能");
            return ESP_ERR_NOT_SUPPORTED;
        }

        ESP_LOGI(TAG, "正在打开显示...");
        if (!g_lcd->setDisplayOnOff(true))
        {
            ESP_LOGE(TAG, "打开显示失败");
            return ESP_FAIL;
        }

        return ESP_OK;
    }

    esp_err_t ILI9341_DisplayOff(void)
    {
        if (g_lcd == nullptr)
        {
            ESP_LOGE(TAG, "显示屏未初始化");
            return ESP_ERR_INVALID_STATE;
        }

        if (!g_lcd->getBasicAttributes().basic_bus_spec.isFunctionValid(
                esp_panel::drivers::LCD::BasicBusSpecification::FUNC_DISPLAY_ON_OFF))
        {
            ESP_LOGW(TAG, "不支持显示开关功能");
            return ESP_ERR_NOT_SUPPORTED;
        }

        ESP_LOGI(TAG, "正在关闭显示...");
        if (!g_lcd->setDisplayOnOff(false))
        {
            ESP_LOGE(TAG, "关闭显示失败");
            return ESP_FAIL;
        }

        return ESP_OK;
    }

    esp_err_t ILI9341_BacklightOn(void)
    {
        if (g_backlight == nullptr)
        {
            ESP_LOGW(TAG, "未配置背光，无法操作");
            return ESP_ERR_NOT_SUPPORTED;
        }

        ESP_LOGI(TAG, "正在打开背光...");
        if (!g_backlight->on())
        {
            ESP_LOGE(TAG, "打开背光失败");
            return ESP_FAIL;
        }

        return ESP_OK;
    }

    esp_err_t ILI9341_BacklightOff(void)
    {
        if (g_backlight == nullptr)
        {
            ESP_LOGW(TAG, "未配置背光，无法操作");
            return ESP_ERR_NOT_SUPPORTED;
        }

        ESP_LOGI(TAG, "正在关闭背光...");
        if (!g_backlight->off())
        {
            ESP_LOGE(TAG, "关闭背光失败");
            return ESP_FAIL;
        }

        return ESP_OK;
    }

    esp_err_t ILI9341_SetBacklight(uint8_t brightness)
    {
        if (g_backlight == nullptr)
        {
            ESP_LOGW(TAG, "未配置背光，无法设置亮度");
            return ESP_ERR_NOT_SUPPORTED;
        }

        ESP_LOGI(TAG, "正在设置背光亮度: %d%%", brightness);

        // setBrightness 参数本身就是 0-100 的百分比
        if (!g_backlight->setBrightness(brightness))
        {
            ESP_LOGE(TAG, "设置背光亮度失败");
            return ESP_FAIL;
        }

        return ESP_OK;
    }

    esp_err_t ILI9341_Clear(ili9341_color_t color)
    {
        if (g_lcd == nullptr)
        {
            ESP_LOGE(TAG, "显示屏未初始化");
            return ESP_ERR_INVALID_STATE;
        }

        ESP_LOGI(TAG, "正在清屏，颜色值: 0x%04X", color);

        // 使用 FillRect 来清屏，避免调用 colorBarTest 可能导致的 cache 问题
        int width = g_lcd->getFrameWidth();
        int height = g_lcd->getFrameHeight();

        return ILI9341_FillRect(0, 0, width, height, color);
    }

    esp_err_t ILI9341_SetMirror(bool mirror_x, bool mirror_y)
    {
        if (g_lcd == nullptr)
        {
            ESP_LOGE(TAG, "显示屏未初始化");
            return ESP_ERR_INVALID_STATE;
        }

        ESP_LOGI(TAG, "设置镜像: X=%s, Y=%s",
                 mirror_x ? "是" : "否",
                 mirror_y ? "是" : "否");

        bool result = true;

        if (!g_lcd->mirrorX(mirror_x))
        {
            ESP_LOGE(TAG, "设置 X 轴镜像失败");
            result = false;
        }

        if (!g_lcd->mirrorY(mirror_y))
        {
            ESP_LOGE(TAG, "设置 Y 轴镜像失败");
            result = false;
        }

        return result ? ESP_OK : ESP_FAIL;
    }

    esp_err_t ILI9341_SetSwapXY(bool swap_xy)
    {
        if (g_lcd == nullptr)
        {
            ESP_LOGE(TAG, "显示屏未初始化");
            return ESP_ERR_INVALID_STATE;
        }

        ESP_LOGI(TAG, "设置交换 XY: %s", swap_xy ? "是" : "否");

        if (!g_lcd->swapXY(swap_xy))
        {
            ESP_LOGE(TAG, "设置 XY 交换失败");
            return ESP_FAIL;
        }

        return ESP_OK;
    }

    esp_err_t ILI9341_SetInvert(bool invert)
    {
        if (g_lcd == nullptr)
        {
            ESP_LOGE(TAG, "显示屏未初始化");
            return ESP_ERR_INVALID_STATE;
        }

        if (!g_lcd->getBasicAttributes().basic_bus_spec.isFunctionValid(
                esp_panel::drivers::LCD::BasicBusSpecification::FUNC_INVERT_COLOR))
        {
            ESP_LOGW(TAG, "不支持颜色反转功能");
            return ESP_ERR_NOT_SUPPORTED;
        }

        ESP_LOGI(TAG, "设置颜色反转: %s", invert ? "是" : "否");

        if (!g_lcd->invertColor(invert))
        {
            ESP_LOGE(TAG, "设置颜色反转失败");
            return ESP_FAIL;
        }

        return ESP_OK;
    }

    int ILI9341_GetWidth(void)
    {
        if (g_lcd == nullptr)
        {
            ESP_LOGE(TAG, "显示屏未初始化");
            return -1;
        }

        return g_lcd->getFrameWidth();
    }

    int ILI9341_GetHeight(void)
    {
        if (g_lcd == nullptr)
        {
            ESP_LOGE(TAG, "显示屏未初始化");
            return -1;
        }

        return g_lcd->getFrameHeight();
    }

    esp_panel::drivers::LCD *ILI9341_GetLCD(void)
    {
        if (g_lcd == nullptr)
        {
            ESP_LOGE(TAG, "显示屏未初始化");
            return nullptr;
        }

        ESP_LOGI(TAG, "获取 LCD 驱动指针: %p", g_lcd.get());
        return g_lcd.get();
    }

    esp_panel::drivers::Touch *ILI9341_GetTouch(void)
    {
        if (g_touch == nullptr)
        {
            ESP_LOGW(TAG, "触摸屏未初始化或未启用");
            return nullptr;
        }

        ESP_LOGI(TAG, "获取触摸屏驱动指针: %p", g_touch.get());
        return g_touch.get();
    }

    esp_err_t ILI9341_DrawPixel(int x, int y, ili9341_color_t color)
    {
        if (g_lcd == nullptr)
        {
            ESP_LOGE(TAG, "显示屏未初始化");
            return ESP_ERR_INVALID_STATE;
        }

        // 检查坐标是否在有效范围内
        int width = g_lcd->getFrameWidth();
        int height = g_lcd->getFrameHeight();
        if (x < 0 || x >= width || y < 0 || y >= height)
        {
            ESP_LOGE(TAG, "坐标超出范围: (%d, %d)", x, y);
            return ESP_ERR_INVALID_ARG;
        }

        // 使用 ILI9341 的绘制函数绘制单个像素
        // 将颜色转换为 RGB565 字节数组（大端序：高字节在前）
        // 注意：当 rgb_reverse=true 时，ILI9341 期望 BGR 顺序
        uint8_t pixel_data[2] = {
            (uint8_t)((color >> 8) & 0xFF), // 高字节在前
            (uint8_t)(color & 0xFF)         // 低字节在后
        };

        if (!g_lcd->drawBitmap(x, y, 1, 1, pixel_data, 1000))
        {
            ESP_LOGE(TAG, "绘制像素失败: (%d, %d)", x, y);
            return ESP_FAIL;
        }

        return ESP_OK;
    }

    esp_err_t ILI9341_DrawHLine(int x, int y, int length, ili9341_color_t color)
    {
        if (g_lcd == nullptr)
        {
            ESP_LOGE(TAG, "显示屏未初始化");
            return ESP_ERR_INVALID_STATE;
        }

        // 检查坐标是否在有效范围内
        int width = g_lcd->getFrameWidth();
        int height = g_lcd->getFrameHeight();
        if (x < 0 || y < 0 || y >= height || x + length > width)
        {
            ESP_LOGE(TAG, "坐标或长度超出范围");
            return ESP_ERR_INVALID_ARG;
        }

        // 如果长度为0或负数，直接返回成功
        if (length <= 0)
        {
            return ESP_OK;
        }

        // 在内部 RAM 中分配缓冲区（绘制线条数据量小，使用内部 RAM）
        uint8_t *line_buffer = (uint8_t *)heap_caps_malloc(length * 2, MALLOC_CAP_DMA | MALLOC_CAP_8BIT);
        if (line_buffer == NULL)
        {
            ESP_LOGE(TAG, "分配线条缓冲区失败");
            return ESP_ERR_NO_MEM;
        }

        // 填充颜色数据（RGB565，大端序：高字节在前）
        uint8_t color_high = (uint8_t)((color >> 8) & 0xFF);
        uint8_t color_low = (uint8_t)(color & 0xFF);
        for (int i = 0; i < length; i++)
        {
            line_buffer[i * 2] = color_high;    // 高字节在前
            line_buffer[i * 2 + 1] = color_low; // 低字节在后
        }

        // 绘制水平线
        if (!g_lcd->drawBitmap(x, y, length, 1, line_buffer, 1000))
        {
            ESP_LOGE(TAG, "绘制水平线失败");
            heap_caps_free(line_buffer);
            return ESP_FAIL;
        }

        heap_caps_free(line_buffer);
        return ESP_OK;
    }

    esp_err_t ILI9341_DrawVLine(int x, int y, int length, ili9341_color_t color)
    {
        if (g_lcd == nullptr)
        {
            ESP_LOGE(TAG, "显示屏未初始化");
            return ESP_ERR_INVALID_STATE;
        }

        // 检查坐标是否在有效范围内
        int width = g_lcd->getFrameWidth();
        int height = g_lcd->getFrameHeight();
        if (x < 0 || y < 0 || x >= width || y + length > height)
        {
            ESP_LOGE(TAG, "坐标或长度超出范围");
            return ESP_ERR_INVALID_ARG;
        }

        // 如果长度为0或负数，直接返回成功
        if (length <= 0)
        {
            return ESP_OK;
        }

        // 在内部 RAM 中分配缓冲区（绘制线条数据量小，使用内部 RAM）
        uint8_t *line_buffer = (uint8_t *)heap_caps_malloc(length * 2, MALLOC_CAP_DMA | MALLOC_CAP_8BIT);
        if (line_buffer == NULL)
        {
            ESP_LOGE(TAG, "分配线条缓冲区失败");
            return ESP_ERR_NO_MEM;
        }

        // 填充颜色数据（RGB565，大端序：高字节在前）
        uint8_t color_high = (uint8_t)((color >> 8) & 0xFF);
        uint8_t color_low = (uint8_t)(color & 0xFF);
        for (int i = 0; i < length; i++)
        {
            line_buffer[i * 2] = color_high;    // 高字节在前
            line_buffer[i * 2 + 1] = color_low; // 低字节在后
        }

        // 绘制垂直线
        if (!g_lcd->drawBitmap(x, y, 1, length, line_buffer, 1000))
        {
            ESP_LOGE(TAG, "绘制垂直线失败");
            heap_caps_free(line_buffer);
            return ESP_FAIL;
        }

        heap_caps_free(line_buffer);
        return ESP_OK;
    }

    esp_err_t ILI9341_DrawRect(int x, int y, int width, int height, ili9341_color_t color)
    {
        if (width <= 0 || height <= 0)
        {
            return ESP_OK;
        }

        // 绘制矩形四边
        esp_err_t ret;

        // 上边
        ret = ILI9341_DrawHLine(x, y, width, color);
        if (ret != ESP_OK)
        {
            return ret;
        }

        // 下边
        ret = ILI9341_DrawHLine(x, y + height - 1, width, color);
        if (ret != ESP_OK)
        {
            return ret;
        }

        // 左边
        ret = ILI9341_DrawVLine(x, y, height, color);
        if (ret != ESP_OK)
        {
            return ret;
        }

        // 右边
        ret = ILI9341_DrawVLine(x + width - 1, y, height, color);
        if (ret != ESP_OK)
        {
            return ret;
        }

        return ESP_OK;
    }

    esp_err_t ILI9341_FillRect(int x, int y, int width, int height, ili9341_color_t color)
    {
        if (g_lcd == nullptr)
        {
            ESP_LOGE(TAG, "显示屏未初始化");
            return ESP_ERR_INVALID_STATE;
        }

        // 检查坐标是否在有效范围内
        int screen_width = g_lcd->getFrameWidth();
        int screen_height = g_lcd->getFrameHeight();
        if (x < 0 || y < 0 || x >= screen_width || y >= screen_height)
        {
            ESP_LOGE(TAG, "坐标超出范围");
            return ESP_ERR_INVALID_ARG;
        }

        // 如果宽度或高度为0或负数，直接返回成功
        if (width <= 0 || height <= 0)
        {
            return ESP_OK;
        }

        // 调整宽度和高度，确保不超出屏幕范围
        if (x + width > screen_width)
        {
            width = screen_width - x;
        }
        if (y + height > screen_height)
        {
            height = screen_height - y;
        }

        // 计算缓冲区大小
        size_t buffer_size = (size_t)width * (size_t)height * 2; // RGB565：每个像素 2 字节

        // 限制单次绘制最大 16KB (8192 像素)
        const size_t MAX_BUFFER_SIZE = 16384;
        const int MAX_PIXELS_PER_CHUNK = 8192;

        if (buffer_size <= MAX_BUFFER_SIZE)
        {
            // 小区域，一次性绘制
            uint8_t *rect_buffer = (uint8_t *)heap_caps_malloc(buffer_size, MALLOC_CAP_DMA | MALLOC_CAP_8BIT);
            if (rect_buffer == NULL)
            {
                ESP_LOGE(TAG, "分配矩形缓冲区失败 (需要 %zu 字节)", buffer_size);
                return ESP_ERR_NO_MEM;
            }

            // 填充颜色数据（RGB565，大端序：高字节在前）
            uint8_t color_high = (uint8_t)((color >> 8) & 0xFF);
            uint8_t color_low = (uint8_t)(color & 0xFF);
            for (size_t i = 0; i < buffer_size; i += 2)
            {
                rect_buffer[i] = color_high;    // 高字节在前
                rect_buffer[i + 1] = color_low; // 低字节在后
            }

            // 绘制矩形
            bool success = g_lcd->drawBitmap(x, y, width, height, rect_buffer, 3000);
            heap_caps_free(rect_buffer);

            if (!success)
            {
                ESP_LOGE(TAG, "填充矩形失败");
                return ESP_FAIL;
            }
        }
        else
        {
            // 大区域，分段绘制
            int chunk_height = MAX_PIXELS_PER_CHUNK / width;
            if (chunk_height < 1)
            {
                chunk_height = 1;
            }

            size_t chunk_size = (size_t)width * (size_t)chunk_height * 2;
            uint8_t *chunk_buffer = (uint8_t *)heap_caps_malloc(chunk_size, MALLOC_CAP_DMA | MALLOC_CAP_8BIT);
            if (chunk_buffer == NULL)
            {
                ESP_LOGE(TAG, "分配矩形缓冲区失败 (需要 %zu 字节)", chunk_size);
                return ESP_ERR_NO_MEM;
            }

            // 填充颜色数据（RGB565，大端序：高字节在前）
            uint8_t color_high = (uint8_t)((color >> 8) & 0xFF);
            uint8_t color_low = (uint8_t)(color & 0xFF);
            for (size_t i = 0; i < chunk_size; i += 2)
            {
                chunk_buffer[i] = color_high;    // 高字节在前
                chunk_buffer[i + 1] = color_low; // 低字节在后
            }

            // 分段绘制
            int remaining_height = height;
            int current_y = y;
            while (remaining_height > 0)
            {
                int draw_height = (remaining_height > chunk_height) ? chunk_height : remaining_height;

                // 绘制当前块
                if (!g_lcd->drawBitmap(x, current_y, width, draw_height, chunk_buffer, 3000))
                {
                    ESP_LOGE(TAG, "填充矩形失败 at (%d, %d), size %dx%d", x, current_y, width, draw_height);
                    heap_caps_free(chunk_buffer);
                    return ESP_FAIL;
                }

                current_y += draw_height;
                remaining_height -= draw_height;
            }

            heap_caps_free(chunk_buffer);
        }

        return ESP_OK;
    }

    esp_err_t ILI9341_DrawBitmap(int x, int y, int width, int height, const uint8_t *bitmap, bool use_psram, int timeout_ms)
    {
        if (g_lcd == nullptr)
        {
            ESP_LOGE(TAG, "显示屏未初始化");
            return ESP_ERR_INVALID_STATE;
        }

        if (bitmap == NULL)
        {
            ESP_LOGE(TAG, "bitmap 数据指针为 NULL");
            return ESP_ERR_INVALID_ARG;
        }

        // 检查坐标是否在有效范围内
        int screen_width = g_lcd->getFrameWidth();
        int screen_height = g_lcd->getFrameHeight();
        if (x < 0 || y < 0 || x >= screen_width || y >= screen_height)
        {
            ESP_LOGE(TAG, "坐标超出范围");
            return ESP_ERR_INVALID_ARG;
        }

        // 检查 bitmap 数据是否在 DMA 可访问的内存中
        if (!use_psram)
        {
            // 如果不使用 PSRAM，检查 bitmap 是否在 DMA 可访问的内存中
            if (!esp_ptr_dma_capable(bitmap))
            {
                ESP_LOGW(TAG, "bitmap 不在 DMA 可访问的内存中，可能需要先拷贝到内部 RAM");
            }
        }

        // 调用官方库的 drawBitmap 函数
        if (!g_lcd->drawBitmap(x, y, width, height, bitmap, timeout_ms))
        {
            ESP_LOGE(TAG, "绘制位图失败");
            return ESP_FAIL;
        }

        return ESP_OK;
    }

    // ==================== 触摸功能 API 实现 ====================

    esp_err_t ILI9341_ReadTouch(ILI9341_TouchPoint_t *point)
    {
        if (g_touch == nullptr)
        {
            ESP_LOGE(TAG, "触摸屏未初始化");
            return ESP_ERR_INVALID_STATE;
        }

        if (point == nullptr)
        {
            ESP_LOGE(TAG, "触摸点结构体指针为 NULL");
            return ESP_ERR_INVALID_ARG;
        }

        // 读取原始触摸数据
        if (!g_touch->readRawData(1, 0, 100))
        {
            // 没有触摸按下
            point->pressed = false;
            point->x = 0;
            point->y = 0;
            return ESP_OK;
        }

        // 获取触摸点坐标
        std::vector<esp_panel::drivers::TouchPoint> touch_points;
        if (!g_touch->getPoints(touch_points) || touch_points.empty())
        {
            point->pressed = false;
            point->x = 0;
            point->y = 0;
            return ESP_OK;
        }

        // 返回第一个触摸点
        point->pressed = true;
        point->x = touch_points[0].x;
        point->y = touch_points[0].y;

        return ESP_OK;
    }

    bool ILI9341_IsTouched(void)
    {
        if (g_touch == nullptr)
        {
            return false;
        }

        // 读取原始触摸数据
        if (!g_touch->readRawData(1, 0, 0))
        {
            return false;
        }

        // 检查是否有触摸点
        std::vector<esp_panel::drivers::TouchPoint> touch_points;
        if (!g_touch->getPoints(touch_points))
        {
            return false;
        }
        return !touch_points.empty();
    }

    bool ILI9341_IsTouchInterrupted(void)
    {
        return g_touch_interrupted;
    }

    esp_err_t ILI9341_WaitForTouchInterrupt(ILI9341_TouchPoint_t *point, uint32_t timeout_ms)
    {
        if (g_touch == nullptr)
        {
            ESP_LOGE(TAG, "触摸屏未初始化");
            return ESP_ERR_INVALID_STATE;
        }

        if (point == nullptr)
        {
            ESP_LOGE(TAG, "触摸点结构体指针为 NULL");
            return ESP_ERR_INVALID_ARG;
        }

        // 计算超时时间点
        TickType_t start_tick = xTaskGetTickCount();
        TickType_t timeout_ticks = pdMS_TO_TICKS(timeout_ms);

        // 等待触摸中断标志
        while (!g_touch_interrupted)
        {
            // 检查是否超时
            if (timeout_ms != 0 && (xTaskGetTickCount() - start_tick) >= timeout_ticks)
            {
                return ESP_ERR_TIMEOUT;
            }

            // 释放CPU，让其他任务运行
            vTaskDelay(pdMS_TO_TICKS(1));
        }

        // 读取触摸数据
        esp_err_t ret = ILI9341_ReadTouch(point);

        // 清除中断标志（读取触摸数据后自动清除）
        g_touch_interrupted = false;

        // 如果检测到了触摸事件，等待触摸释放（中断引脚回到高电平）
        if (ret == ESP_OK && point->pressed)
        {
            // 等待触摸释放，最多等待500ms
            TickType_t release_start_tick = xTaskGetTickCount();
            TickType_t release_timeout_ticks = pdMS_TO_TICKS(500);

            // 等待直到触摸不再被按下
            while (ILI9341_IsTouched())
            {
                if ((xTaskGetTickCount() - release_start_tick) >= release_timeout_ticks)
                {
                    ESP_LOGW(TAG, "等待触摸释放超时");
                    break;
                }
                vTaskDelay(pdMS_TO_TICKS(10)); // 每10ms检查一次
            }
        }

        return ret;
    }

    esp_err_t ILI9341_SetTouchTransform(bool swap_xy, bool mirror_x, bool mirror_y)
    {
        if (g_touch == nullptr)
        {
            ESP_LOGE(TAG, "触摸屏未初始化");
            return ESP_ERR_INVALID_STATE;
        }

        ESP_LOGI(TAG, "设置触摸坐标变换: swap_xy=%d, mirror_x=%d, mirror_y=%d",
                 swap_xy, mirror_x, mirror_y);

        if (!g_touch->swapXY(swap_xy))
        {
            ESP_LOGE(TAG, "设置触摸 XY 交换失败");
            return ESP_FAIL;
        }

        if (!g_touch->mirrorX(mirror_x))
        {
            ESP_LOGE(TAG, "设置触摸 X 轴镜像失败");
            return ESP_FAIL;
        }

        if (!g_touch->mirrorY(mirror_y))
        {
            ESP_LOGE(TAG, "设置触摸 Y 轴镜像失败");
            return ESP_FAIL;
        }

        return ESP_OK;
    }

} // extern "C"
