/*
 * SPDX-FileCopyrightText: 2023-2025 Espressif Systems (Shanghai) CO LTD
 *
 * SPDX-License-Identifier: Apache-2.0
 */

#pragma once

#include <variant>
#include <map>
#include <memory>
#include "soc/soc_caps.h"
#include "esp_lcd_panel_ops.h"
#include "esp_lcd_panel_vendor.h"
#include "freertos/FreeRTOS.h"
#include "freertos/semphr.h"
#include "utils/esp_panel_utils_cxx.hpp"
#include "drivers/bus/esp_panel_bus_factory.hpp"
#include "port/esp_panel_lcd_vendor_types.h"
#include "esp_panel_lcd_conf_internal.h"

namespace esp_panel::drivers {

/**
 * @brief 所有 LCD 设备的基类
 *
 * 此类为 LCD 设备提供通用接口和功能。
 * 实现核心 LCD 功能，包括初始化、坐标变换、
 * 位图绘制和中断处理。
 *
 * @note 这是一个抽象基类，不能直接实例化
 */
class LCD {
public:
    /**
     * @brief 支持的默认最大帧缓冲数量
     */
    static constexpr int FRAME_BUFFER_MAX_NUM = 3;

    /**
     * @brief 用于刷新操作的面板句柄类型定义
     */
    using RefreshPanelHandle = esp_lcd_panel_handle_t;

    /**
     * @brief 位图绘制完成回调的函数指针类型
     *
     * @param[in] user_data 用户提供的将传递给回调的数据指针
     * @return 如果需要上下文切换则返回 `true`，否则返回 `false`
     */
    using FunctionDrawBitmapFinishCallback = bool (*)(void *user_data);

    /**
     * @brief 刷新完成回调的函数指针类型
     *
     * @param[in] user_data 用户提供的将传递给回调的数据指针
     * @return 如果需要上下文切换则返回 `true`，否则返回 `false`
     */
    using FunctionRefreshFinishCallback = bool (*)(void *user_data);

    /**
     * @brief LCD 设备的基本总线规格结构
     */
    struct BasicBusSpecification {
        /**
         * @brief 支持的色位数枚举
         */
        enum ColorBits : uint8_t {
            COLOR_BITS_RGB565_16 = 0,  /*!< RGB565 每像素 16 位 */
            COLOR_BITS_RGB666_18,      /*!< RGB666 每像素 18 位 */
            COLOR_BITS_RGB888_24,      /*!< RGB888 每像素 24 位 */
            COLOR_BITS_MAX,            /*!< 最大色位索引 */
        };

        /**
         * @brief 支持的 LCD 功能枚举
         */
        enum Function : uint8_t {
            FUNC_INVERT_COLOR = 0,  /*!< 反转显示颜色 */
            FUNC_MIRROR_X,          /*!< 沿 X 轴镜像显示 */
            FUNC_MIRROR_Y,          /*!< 沿 Y 轴镜像显示 */
            FUNC_SWAP_XY,           /*!< 交换 X 和 Y 坐标 */
            FUNC_GAP,               /*!< 设置显示间隙 */
            FUNC_DISPLAY_ON_OFF,    /*!< 控制显示开/关 */
            FUNC_MAX,               /*!< 最大功能索引 */
        };

        /**
         * @brief 打印总线规格信息用于调试
         *
         * @param[in] bus_name 可选的总线名称，包含在输出中
         */
        void print(utils::string bus_name = "") const;

        /**
         * @brief 获取支持色位的字符串表示
         *
         * @return 描述支持色位深度的字符串
         */
        utils::string getColorBitsString() const;

        /**
         * @brief 获取支持的色位
         *
         * @return 支持的色位
         */
        utils::vector<int> getColorBitsVector() const;

        /**
         * @brief 检查是否支持特定功能
         *
         * @param[in] func 要检查支持的功能
         * @return 如果功能受支持则返回 `true`，否则返回 `false`
         */
        bool isFunctionValid(Function func) const
        {
            return functions.test(func);
        }

        int x_coord_align = 1;  /*!< 所需的 X 坐标对齐，单位像素（默认：1，必须是 2 的幂） */
        int y_coord_align = 1;  /*!< 所需的 Y 坐标对齐，单位像素（默认：1，必须是 2 的幂） */
        std::bitset<COLOR_BITS_MAX> color_bits; /*!< 支持的色位深度列表 */
        std::bitset<FUNC_MAX> functions;        /*!< 支持功能的位图 */
    };

    /**
     * @brief 按总线类型存储总线规格的映射类型
     */
    using BasicBusSpecificationMap = utils::map<int, BasicBusSpecification>;

    /**
     * @brief LCD 设备的基本属性结构
     */
    struct BasicAttributes {
        /**
         * @brief 打印信息用于调试
         */
        void print() const;

        const char *name = "";                  /*!< LCD 控制器名称，默认为 `""` */
        BasicBusSpecification basic_bus_spec;   /*!< 总线接口规格 */
    };

    /**
     * @brief 简化设备配置结构
     */
    struct DevicePartialConfig {
        int reset_gpio_num = -1;                    /*!< 复位 GPIO 引脚编号（-1 表示未使用） */
        int rgb_ele_order = static_cast<int>(LCD_RGB_ELEMENT_ORDER_RGB); /*!< RGB 颜色元素顺序 */
        int bits_per_pixel = 16;                    /*!< 每像素色深，单位位 */
        bool flags_reset_active_high = 0;           /*!< 复位信号高电平有效标志 */
    };
    using DeviceFullConfig = esp_lcd_panel_dev_config_t;
    using DeviceConfig = std::variant<DevicePartialConfig, DeviceFullConfig>;

    /**
     * @brief 简化厂商配置结构
     */
    struct VendorPartialConfig {
        int hor_res = 0;    /*!< 面板水平分辨率（单位像素） */
        int ver_res = 0;    /*!< 面板垂直分辨率（单位像素） */
        const esp_panel_lcd_vendor_init_cmd_t *init_cmds = nullptr; /*!< 厂商初始化命令 */
        int init_cmds_size = 0;                     /*!< 初始化命令数组大小（单位字节） */
        bool flags_mirror_by_cmd = 1;               /*!< 通过命令启用镜像 */
        bool flags_enable_io_multiplex = 0;         /*!< 启用 IO 引脚复用 */
    };
    using VendorFullConfig = esp_panel_lcd_vendor_config_t;
    using VendorConfig = std::variant<VendorPartialConfig, VendorFullConfig>;

    /**
     * @brief LCD 设备配置结构
     */
    struct Config {
        /**
         * @brief 将部分配置转换为完整配置
         */
        void convertPartialToFull();

        /**
         * @brief 打印设备配置用于调试
         */
        void printDeviceConfig() const;

        /**
         * @brief 打印厂商配置用于调试
         */
        void printVendorConfig() const;

        /**
         * @brief 获取完整设备配置指针
         *
         * @return 完整设备配置指针，如果不可用则返回 nullptr
         */
        const DeviceFullConfig *getDeviceFullConfig() const
        {
            return std::holds_alternative<DeviceFullConfig>(device) ? &std::get<DeviceFullConfig>(device) : nullptr;
        }

        /**
         * @brief 获取完整厂商配置指针
         *
         * @return 完整厂商配置指针，如果不可用则返回 nullptr
         */
        const VendorFullConfig *getVendorFullConfig() const
        {
            return std::holds_alternative<VendorFullConfig>(vendor) ? &std::get<VendorFullConfig>(vendor) : nullptr;
        }

        DeviceConfig device = DevicePartialConfig{};     /*!< 设备配置存储 */
        VendorConfig vendor = VendorPartialConfig{};     /*!< 厂商配置存储 */
    };

    /**
     * @brief LCD 坐标变换设置
     */
    struct Transformation {
        bool swap_xy = false;    /*!< 为 true 时交换 X/Y 坐标 */
        bool mirror_x = false;   /*!< 为 true 时镜像 X 坐标 */
        bool mirror_y = false;   /*!< 为 true 时镜像 Y 坐标 */
        int gap_x = 0;          /*!< X 轴间隙偏移，单位像素 */
        int gap_y = 0;          /*!< Y 轴间隙偏移，单位像素 */
    };

    /**
     * @brief 驱动状态枚举
     */
    enum class State : uint8_t {
        DEINIT = 0,     /*!< 驱动未初始化 */
        INIT,           /*!< 驱动已初始化 */
        RESET,          /*!< 驱动已复位 */
        BEGIN,          /*!< 驱动已启动并就绪 */
    };

#if ESP_PANEL_DRIVERS_BUS_ENABLE_MIPI_DSI
    /**
     * @brief DSI 彩色条测试图类型
     */
    enum class DSI_ColorBarPattern : uint8_t {
        NONE = MIPI_DSI_PATTERN_NONE,                       /*!< 无测试图 */
        BAR_HORIZONTAL = MIPI_DSI_PATTERN_BAR_HORIZONTAL,   /*!< 水平彩色条 */
        BAR_VERTICAL = MIPI_DSI_PATTERN_BAR_VERTICAL,       /*!< 垂直彩色条 */
        BER_VERTICAL = MIPI_DSI_PATTERN_BER_VERTICAL,       /*!< 垂直 BER 图 */
    };
#endif

// *INDENT-OFF*
    /**
     * @brief 使用独立参数构造 LCD 设备
     *
     * @param[in] attr LCD 设备的基本属性
     * @param[in] bus 用于与 LCD 设备通信的总线接口
     * @param[in] width 面板宽度（水平方向，单位像素）
     * @param[in] height 面板高度（垂直方向，单位像素）
     * @param[in] color_bits 每像素色深，单位位（RGB565 为 16，RGB666 为 18，RGB888 为 24）
     * @param[in] rst_io 复位 GPIO 引脚编号（-1 表示未使用）
     * @note 此构造函数使用默认值配置大多数参数。使用 config*() 函数来自定义
     * @note 厂商初始化命令可能因制造商而异。请咨询 LCD 供应商并使用
     *       `configVendorCommands()` 进行配置
     */
    LCD(const BasicAttributes &attr, Bus *bus, int width, int height, int color_bits, int rst_io):
        _basic_attributes(attr),
        _bus(std::shared_ptr<Bus>(bus, [](Bus *bus) {})),
        _config{
            .device = DevicePartialConfig{
                .reset_gpio_num = rst_io,
                .bits_per_pixel = color_bits,
            },
            .vendor = VendorPartialConfig{
                .hor_res = width,
                .ver_res = height,
            },
        }
    {
    }

    /**
     * @brief 使用完整配置构造 LCD 设备
     *
     * @param[in] attr LCD 设备的基本属性
     * @param[in] bus 用于与 LCD 设备通信的总线接口
     * @param[in] config 完整的 LCD 配置结构
     * @note 厂商初始化命令可能因制造商而异。请咨询 LCD 供应商
     */
    LCD(const BasicAttributes &attr, Bus *bus, const Config &config):
        _basic_attributes(attr),
        _bus(std::shared_ptr<Bus>(bus, [](Bus *bus) {})),
        _config(config)
    {
    }

    /**
     * @brief 使用总线配置和设备配置构造 LCD 设备
     *
     * @param[in] attr LCD 设备的基本属性
     * @param[in] bus_config 总线配置
     * @param[in] lcd_config LCD 配置
     * @note 此构造函数使用提供的总线配置创建新的总线实例
     * @note 厂商初始化命令可能因制造商而异。请咨询 LCD 供应商
     */
    LCD(const BasicAttributes &attr, const BusFactory::Config &bus_config, const Config &lcd_config):
        _basic_attributes(attr),
        _bus(BusFactory::create(bus_config)),
        _config(lcd_config)
    {
    }
// *INDENT-OFF*

    /**
     * @brief 销毁 LCD 设备并释放资源
     */
    virtual ~LCD() = default;

    /**
     * @brief 配置厂商初始化命令
     *
     * @param[in] init_cmd 初始化命令
     * @param[in] init_cmd_size 初始化命令大小，单位字节
     * @return 如果成功则返回 `true`，否则返回 `false`
     * @note 此函数应在 `init()` 之前调用
     * @note 此函数对没有控制面板传输命令的单个 "RGB" 总线无效
     * @note 厂商特定的初始化命令可能因制造商而异，应咨询 LCD 供应商
     * @note 序列代码有两种格式：
     *       1. 原始数据：{command, (uint8_t []){ data0, data1, ... }, data_size, delay_ms}
     *       2. 格式化宏：ESP_PANEL_LCD_CMD_WITH_8BIT_PARAM(delay_ms, command, { data0, data1, ... }) 和
     *                     ESP_PANEL_LCD_CMD_WITH_NONE_PARAM(delay_ms, command)
     */
    bool configVendorCommands(const esp_panel_lcd_vendor_init_cmd_t init_cmd[], uint32_t init_cmd_size);

    /**
     * @brief 配置驱动通过命令实现镜像
     *
     * @param[in] en true：启用，false：禁用
     * @return 如果成功则返回 `true`，否则返回 `false`
     * @note 此函数应在 `init()` 之前调用
     * @note 使用此函数后，`mirror()` 函数将通过 LCD 命令实现。否则，`mirror()` 函数将通过软件实现
     * @note 此函数与 `configAutoReleaseBus()` 冲突，请勿同时使用
     * @note 此函数仅对 "3 线 SPI + RGB" 总线有效
     */
    bool configMirrorByCommand(bool en);

    /**
     * @brief 配置驱动启用 IO 复用功能
     *
     * @param[in] en true：启用，false：禁用
     * @return 如果成功则返回 `true`，否则返回 `false`
     * @note 此函数应在 `init()` 之前调用
     * @note 如果 "3 线 SPI" 接口与 "RGB" 接口共享引脚以节省 GPIO，请调用此函数
     *       释放总线对象和引脚（CS 信号除外）
     * @note 调用 `init()` 函数后，控制面板将自动删除
     * @note 此函数与 `configMirrorByCommand()` 冲突，请勿同时使用
     * @note 此函数仅对 "3 线 SPI + RGB" 总线有效
     */
    bool configEnableIO_Multiplex(bool en);

    /**
     * @brief 配置 LCD 的颜色顺序
     *
     * @param[in] reverse_order true：BGR 顺序，false：RGB 顺序
     * @return 如果成功则返回 `true`，否则返回 `false`
     * @note 此函数应在 `init()` 之前调用
     */
    bool configColorRGB_Order(bool reverse_order);

    /**
     * @brief 配置 LCD 的复位有效电平
     *
     * @param[in] level 0：低电平，1：高电平
     * @return 如果成功则返回 `true`，否则返回 `false`
     * @note 此函数应在 `init()` 之前调用
     */
    bool configResetActiveLevel(int level);

    /**
     * @brief 配置帧缓冲数量
     *
     * @param[in] num 帧缓冲数量
     * @return 如果成功则返回 `true`，否则返回 `false`
     * @note 此函数应在 `init()` 之前调用
     * @note 此函数仅对 MIPI-DSI/RGB 总线有效
     */
    bool configFrameBufferNumber(int num);

    /**
     * @brief 初始化 LCD 设备
     *
     * @return 如果成功则返回 `true`，否则返回 `false`
     * @note 此函数应在总线启动后调用
     * @note 此函数通常调用 `esp_lcd_new_panel_*()` 创建刷新面板
     */
    virtual bool init() = 0;

    /**
     * @brief 启动 LCD 设备
     *
     * @return 如果成功则返回 `true`，否则返回 `false`
     * @note 此函数应在 `init()` 之后调用
     * @note 此函数通常调用 `esp_lcd_panel_init()` 初始化刷新面板
     */
    bool begin();

    /**
     * @brief 复位 LCD
     *
     * @return 如果成功则返回 `true`，否则返回 `false`
     * @note 此函数应在 `init()` 之后调用
     * @note 此函数通常调用 `esp_lcd_panel_reset()` 复位刷新面板
     * @note 如果未设置 RESET 引脚，此函数将执行软件复位而非硬件复位
     */
    virtual bool reset();

    /**
     * @brief 删除 LCD 设备，释放资源
     *
     * @return 如果成功则返回 `true`，否则返回 `false`
     * @note 此函数通常调用 `esp_lcd_panel_del()` 删除刷新面板
     */
    bool del();

    /**
     * @brief 将位图绘制到 LCD，不等待绘制完成
     *
     * @param[in] x_start 起始点 X 坐标，范围为 [0, lcd_width - 1]
     * @param[in] y_start 起始点 Y 坐标，范围为 [0, lcd_height - 1]
     * @param[in] width 位图宽度，范围为 [0, lcd_width - x_start]
     * @param[in] height 位图高度，范围为 [0, lcd_height - y_start]
     * @param[in] color_data 颜色数据数组指针
     * @param[in] timeout_ms 等待绘制完成的超时时间，单位毫秒，默认为 0，-1 表示永久等待
     * @return 如果成功则返回 `true`，否则返回 `false`
     * @note 此函数应在 `begin()` 之后调用
     * @note 此函数通常调用 `esp_lcd_panel_draw_bitmap()` 绘制位图
     * @note 当 `timeout_ms` 为 0 时，此函数为非阻塞，绘制将在后台完成
     * @note 当 `timeout_ms` 不为 0 时，此函数为阻塞，直到绘制完成或超时，因此位图数据可以在返回后修改
     * @note 位图数据在绘制完成前不应被修改
     * @note 对于不使用 DMA 操作的总线（如 RGB），此函数通常使用 `memcpy()` 将
     *       位图数据复制到帧缓冲区。因此位图数据可以立即修改
     */
    bool drawBitmap(int x_start, int y_start, int width, int height, const uint8_t *color_data, int timeout_ms = 0);

    /**
     * @brief 镜像 X 轴
     *
     * @param[in] en true：启用，false：禁用
     * @return 如果成功则返回 `true`，否则返回 `false`
     * @note 此函数应在 `begin()` 之后调用
     * @note 此函数通常调用 `esp_lcd_panel_mirror()` 镜像轴
     */
    bool mirrorX(bool en);

    /**
     * @brief 镜像 Y 轴
     *
     * @param[in] en true：启用，false：禁用
     * @return 如果成功则返回 `true`，否则返回 `false`
     * @note 此函数应在 `begin()` 之后调用
     * @note 此函数通常调用 `esp_lcd_panel_mirror()` 镜像轴
     */
    bool mirrorY(bool en);

    /**
     * @brief 交换 X 和 Y 轴
     *
     * @param[in] en true：启用，false：禁用
     * @return 如果成功则返回 `true`，否则返回 `false`
     * @note 此函数应在 `begin()` 之后调用
     * @note 此函数通常调用 `esp_lcd_panel_swap_xy()` 交换轴
     */
    bool swapXY(bool en);

    /**
     * @brief 设置 X 轴间隙
     *
     * @param[in] gap 间隙，单位像素
     * @return 如果成功则返回 `true`，否则返回 `false`
     * @note 此函数应在 `begin()` 之后调用
     * @note 此函数通常调用 `esp_lcd_panel_set_gap()` 设置间隙
     */
    bool setGapX(uint16_t gap);

    /**
     * @brief 设置 Y 轴间隙
     *
     * @param[in] gap 间隙，单位像素
     * @return 如果成功则返回 `true`，否则返回 `false`
     * @note 此函数应在 `begin()` 之后调用
     * @note 此函数通常调用 `esp_lcd_panel_set_gap()` 设置间隙
     */
    bool setGapY(uint16_t gap);

    /**
     * @brief 反转每个像素的颜色
     *
     * @param[in] en true：反转，false：恢复
     * @return 如果成功则返回 `true`，否则返回 `false`
     * @note 此函数应在 `begin()` 之后调用
     * @note 此函数通常调用 `esp_lcd_panel_invert_color()` 反转颜色
     */
    bool invertColor(bool en);

    /**
     * @brief 打开或关闭显示
     *
     * @param[in] enable_on true：打开，false：关闭
     * @return 如果成功则返回 `true`，否则返回 `false`
     * @note 此函数应在 `begin()` 之后调用
     * @note 此函数通常调用 `esp_lcd_panel_disp_on_off()` 控制显示
     */
    bool setDisplayOnOff(bool enable_on);

    /**
     * @brief 附加一个回调函数，在位图绘制完成时调用
     *
     * @param[in] callback 完成时调用的函数
     * @param[in] user_data 传递给回调函数的用户数据
     * @return 如果成功则返回 `true`，否则返回 `false`
     * @note 对于不使用 DMA 操作的总线（如 RGB），回调在绘制函数结束时调用
     * @note 对于其他总线类型，回调在 DMA 操作完成时调用
     */
    bool attachDrawBitmapFinishCallback(FunctionDrawBitmapFinishCallback callback, void *user_data = nullptr);

    /**
     * @brief 附加一个回调函数，在帧缓冲区刷新完成时调用
     *
     * @param[in] callback 完成时调用的函数
     * @param[in] user_data 传递给回调函数的用户数据
     * @return 如果成功则返回 `true`，否则返回 `false`
     * @note 仅对维护帧缓冲区（GRAM）的 RGB/MIPI-DSI 总线有效
     * @note 回调应在 IRAM 中，如果满足以下条件：
     *       1. 对于 MIPI-DSI 总线，当 `CONFIG_LCD_DSI_ISR_IRAM_SAFE` 设置时
     *       2. 对于 RGB 总线，当 `CONFIG_LCD_RGB_ISR_IRAM_SAFE` 设置且禁用 PSRAM XIP 时
     */
    bool attachRefreshFinishCallback(FunctionRefreshFinishCallback callback, void *user_data = nullptr);

    /**
     * @brief 切换到指定的帧缓冲区
     *
     * @param[in] frame_buffer 将要切换到的帧缓冲区
     * @return 如果成功则返回 `true`，否则返回 `false`
     * @note 此函数仅对维护帧缓冲区（GRAM）的 RGB/MIPI-DSI 总线有效
     * @note 此函数应在 `begin()` 之后调用
     * @note 此函数通常调用 `esp_lcd_panel_draw_bitmap()` 切换到指定的帧缓冲区
     */
    bool switchFrameBufferTo(void *frame_buffer);

    /**
     * @brief 绘制彩色条用于测试
     *
     * @param[in] width 彩色条宽度，通常为 LCD 宽度
     * @param[in] height 彩色条高度，通常为 LCD 高度
     * @return 如果成功则返回 `true`，否则返回 `false`
     * @note 此函数应在 `begin()` 之后调用
     * @note 每个条代表 1 个色位。对于 16 位色深，将有 16 个条
     * @note 如果高度不能被 bits_per_pixel 整除，剩余区域填充白色
     */
    bool colorBarTest(uint16_t width, uint16_t height);

    /**
     * @brief 绘制彩色条用于测试
     *
     * @return 如果成功则返回 `true`，否则返回 `false`
     * @note 此函数应在 `begin()` 之后调用
     * @note 每个条代表 1 个色位。对于 16 位色深，将有 16 个条
     * @note 如果高度不能被 bits_per_pixel 整除，剩余区域填充白色
     */
    bool colorBarTest();

#if ESP_PANEL_DRIVERS_BUS_ENABLE_MIPI_DSI
    /**
     * @brief 显示 DSI 彩色条测试图
     *
     * @param[in] pattern 要显示的彩色条图
     * @return 如果成功则返回 `true`，否则返回 `false`
     * @note 此函数应在 `begin()` 之后调用
     * @note 用于测试 MIPI-DSI 总线功能
     */
    bool DSI_ColorBarPatternTest(DSI_ColorBarPattern pattern);
#endif

    /**
     * @brief 检查驱动是否达到指定状态
     *
     * @param[in] state 要检查的状态
     * @return 如果当前状态 >= 给定状态则返回 `true`，否则返回 `false`
     */
    bool isOverState(State state)
    {
        return (_state >= state);
    }

    /**
     * @brief 检查是否支持 LCD 功能
     *
     * @param[in] function 要检查的功能
     * @return 如果功能受支持则返回 `true`，否则返回 `false`
     */
    bool isFunctionSupported(BasicBusSpecification::Function function)
    {
        return _basic_attributes.basic_bus_spec.isFunctionValid(function);
    }

    /**
     * @brief 获取帧宽度（水平方向，单位像素）
     */
    int getFrameWidth()
    {
        return getVendorFullConfig().hor_res;
    }

    /**
     * @brief 获取帧高度（垂直方向，单位像素）
     */
    int getFrameHeight()
    {
        return getVendorFullConfig().ver_res;
    }

    /**
     * @brief 获取帧缓冲区色深，单位位
     *
     * @return 色深，单位位，失败则返回 -1
     */
    int getFrameColorBits();

    /**
     * @brief 按索引获取帧缓冲区
     *
     * @param[in] index 帧缓冲区索引，范围为 [0, LCD::FRAME_BUFFER_MAX_NUM-1]
     * @return 帧缓冲区指针，失败则返回 nullptr
     * @note 此函数应在 `begin()` 之后调用
     * @note 仅对维护帧缓冲区（GRAM）的 RGB/MIPI-DSI 总线有效
     */
    void *getFrameBufferByIndex(uint8_t index = 0);

    /**
     * @brief 获取 LCD 基本属性
     *
     * @return 基本属性结构的引用
     */
    const BasicAttributes &getBasicAttributes()
    {
        return _basic_attributes;
    }

    /**
     * @brief 获取 LCD 变换设置
     *
     * @return 变换结构的引用
     */
    const Transformation &getTransformation()
    {
        return _transformation;
    }

    /**
     * @brief 获取 LCD 配置
     *
     * @return 配置结构的引用
     */
    const Config &getConfig()
    {
        return _config;
    }

    /**
     * @brief 获取 LCD 总线接口
     *
     * @return 总线接口指针
     */
    Bus *getBus()
    {
        return _bus.get();
    }

    /**
     * @brief 获取 LCD 刷新面板句柄
     *
     * @return 如果可用则返回面板句柄，否则返回 nullptr
     * @note 可用于直接调用低级 esp_lcd_panel_* 函数
     */
    RefreshPanelHandle getRefreshPanelHandle()
    {
        return refresh_panel;
    }

    /**
     * @brief 向后兼容的别名
     * @deprecated 请使用其他构造函数
     */
    [[deprecated("Use other constructor instead")]]
    LCD(const BasicAttributes &attr, Bus *bus, int color_bits, int rst_io):
        LCD(attr, bus, 0, 0, color_bits, rst_io)
    {
    }

    /**
     * @brief 配置 LCD 的颜色顺序（已弃用）
     *
     * @param[in] reverse_order true：BGR 顺序，false：RGB 顺序
     * @return 如果成功则返回 `true`，否则返回 `false`
     * @deprecated 请使用 `configColorRGB_Order()` 代替
     * @note 此函数应在 `init()` 之前调用
     */
    [[deprecated("Use `configColorRGB_Order()` instead")]]
    bool configColorRgbOrder(bool reverse_order)
    {
        return configColorRGB_Order(reverse_order);
    }

    /**
     * @brief 配置驱动启用 IO 复用功能（已弃用）
     *
     * @param[in] en true：启用，false：禁用
     * @return 如果成功则返回 `true`，否则返回 `false`
     * @deprecated 请使用 `configEnableIO_Multiplex()` 代替
     * @note 此函数应在 `init()` 之前调用
     * @note 如果 "3 线 SPI" 接口与 "RGB" 接口共享引脚以节省 GPIO，请调用此函数
     *       释放总线对象和引脚（CS 信号除外）
     * @note 调用 `init()` 函数后，控制面板将自动删除
     * @note 此函数与 `configMirrorByCommand()` 冲突，请勿同时使用
     * @note 此函数仅对 "3 线 SPI + RGB" 总线有效
     */
    [[deprecated("Use `configEnableIO_Multiplex()` instead")]]
    bool configAutoReleaseBus(bool en)
    {
        return configEnableIO_Multiplex(en);
    }

#if ESP_PANEL_DRIVERS_BUS_ENABLE_MIPI_DSI
    /**
     * @brief 显示 DSI 彩色条测试图（已弃用）
     *
     * @param[in] pattern 要显示的彩色条图
     * @return 如果成功则返回 `true`，否则返回 `false`
     * @deprecated 请使用 `DSI_ColorBarPatternTest()` 代替
     * @note 此函数应在 `begin()` 之后调用
     * @note 用于测试 MIPI-DSI 总线功能
     */
    [[deprecated("Use `DSI_ColorBarPatternTest()` instead")]]
    bool showDsiPattern(DSI_ColorBarPattern pattern)
    {
        return DSI_ColorBarPatternTest(pattern);
    }
#endif

    /**
     * @brief 打开显示（已弃用）
     *
     * @return 如果成功则返回 `true`，否则返回 `false`
     * @deprecated 请使用 `setDisplayOnOff(true)` 代替
     * @note 此函数应在 `begin()` 之后调用
     * @note 此函数通常调用 `esp_lcd_panel_disp_on_off()` 控制显示
     */
    [[deprecated("Use `setDisplayOnOff(true)` instead")]]
    bool displayOn()
    {
        return setDisplayOnOff(true);
    }

    /**
     * @brief 关闭显示（已弃用）
     *
     * @return 如果成功则返回 `true`，否则返回 `false`
     * @deprecated 请使用 `setDisplayOnOff(false)` 代替
     * @note 此函数应在 `begin()` 之后调用
     * @note 此函数通常调用 `esp_lcd_panel_disp_on_off()` 控制显示
     */
    [[deprecated("Use `setDisplayOnOff(false)` instead")]]
    bool displayOff()
    {
        return setDisplayOnOff(false);
    }

    /**
     * @brief 将位图绘制到 LCD 并等待绘制完成（已弃用）
     *
     * @param[in] x_start 起始点 X 坐标，范围为 [0, lcd_width - 1]
     * @param[in] y_start 起始点 Y 坐标，范围为 [0, lcd_height - 1]
     * @param[in] width 位图宽度，范围为 [0, lcd_width - x_start]
     * @param[in] height 位图高度，范围为 [0, lcd_height - y_start]
     * @param[in] color_data 颜色数据数组指针
     * @param[in] timeout_ms 等待绘制完成的超时时间，单位毫秒，默认为 -1（永久等待）
     * @return 如果成功则返回 `true`，否则返回 `false`
     * @deprecated 请使用 `drawBitmap()` 代替
     * @note 此函数应在 `begin()` 之后调用
     * @note 此函数为阻塞调用，直到绘制完成或超时
     */
    [[deprecated("Use `drawBitmap()` instead")]]
    bool drawBitmapWaitUntilFinish(
        uint16_t x_start, uint16_t y_start, uint16_t width, uint16_t height, const uint8_t *color_data,
        int timeout_ms = -1
    )
    {
        return drawBitmap(x_start, y_start, width, height, color_data, timeout_ms);
    }

    /**
     * @brief 获取 X/Y 坐标交换标志（已弃用）
     *
     * @return true 表示已交换 X/Y 坐标，false 表示未交换
     * @deprecated 请使用 `getTransformation().swap_xy` 代替
     */
    [[deprecated("Use `getTransformation().swap_xy` instead")]]
    bool getSwapXYFlag()
    {
        return getTransformation().swap_xy;
    }

    /**
     * @brief 获取 X 轴镜像标志（已弃用）
     *
     * @return true 表示已启用 X 轴镜像，false 表示未启用
     * @deprecated 请使用 `getTransformation().mirror_x` 代替
     */
    [[deprecated("Use `getTransformation().mirror_x` instead")]]
    bool getMirrorXFlag()
    {
        return getTransformation().mirror_x;
    }

    /**
     * @brief 获取 Y 轴镜像标志（已弃用）
     *
     * @return true 表示已启用 Y 轴镜像，false 表示未启用
     * @deprecated 请使用 `getTransformation().mirror_y` 代替
     */
    [[deprecated("Use `getTransformation().mirror_y` instead")]]
    bool getMirrorYFlag()
    {
        return getTransformation().mirror_y;
    }

    /**
     * @brief 获取帧缓冲区色深，单位位（已弃用）
     *
     * @return 色深，单位位，失败则返回 -1
     * @deprecated 请使用 `getFrameColorBits()` 代替
     */
    [[deprecated("Use `getFrameColorBits()` instead")]]
    int getColorBits()
    {
        return getFrameColorBits();
    }

#if ESP_PANEL_DRIVERS_BUS_ENABLE_RGB
    /**
     * @brief 按索引获取 RGB 帧缓冲区（已弃用）
     *
     * @param[in] index 帧缓冲区索引，范围为 [0, LCD::FRAME_BUFFER_MAX_NUM-1]
     * @return 帧缓冲区指针，失败则返回 nullptr
     * @deprecated 请使用 `getFrameBufferByIndex()` 代替
     * @note 此函数应在 `begin()` 之后调用
     * @note 仅对维护帧缓冲区（GRAM）的 RGB 总线有效
     */
    [[deprecated("Use `getFrameBufferByIndex()` instead")]]
    void *getRgbBufferByIndex(uint8_t index = 0)
    {
        return getFrameBufferByIndex(index);
    }
#endif

    /**
     * @brief 获取 X 坐标对齐值（已弃用）
     *
     * @return X 坐标对齐值，单位像素
     * @deprecated 请使用 `getBasicAttributes().basic_bus_spec.x_coord_align` 代替
     */
    [[deprecated("Use `getBasicAttributes().basic_bus_spec.x_coord_align` instead")]]
    uint8_t getXCoordAlign()
    {
        return getBasicAttributes().basic_bus_spec.x_coord_align;
    }

    /**
     * @brief 获取 Y 坐标对齐值（已弃用）
     *
     * @return Y 坐标对齐值，单位像素
     * @deprecated 请使用 `getBasicAttributes().basic_bus_spec.y_coord_align` 代替
     */
    [[deprecated("Use `getBasicAttributes().basic_bus_spec.y_coord_align` instead")]]
    uint8_t getYCoordAlign()
    {
        return getBasicAttributes().basic_bus_spec.y_coord_align;
    }

    /**
     * @brief 获取 LCD 刷新面板句柄（已弃用）
     *
     * @return 如果可用则返回面板句柄，否则返回 nullptr
     * @deprecated 请使用 `getRefreshPanelHandle()` 代替
     * @note 可用于直接调用低级 esp_lcd_panel_* 函数
     */
    [[deprecated("Use `getRefreshPanelHandle()` instead")]]
    RefreshPanelHandle getHandle()
    {
        return getRefreshPanelHandle();
    }

protected:
    /**
     * @brief 处理设备初始化
     *
     * @param[in] bus_specs 来自派生类的总线规格
     * @return 如果成功则返回 `true`，否则返回 `false`
     * @note 必须在派生类 init() 的开始处调用
     */
    bool processDeviceOnInit(const BasicBusSpecificationMap &bus_specs);

    /**
     * @brief 检查总线接口是否有效
     *
     * @return 如果有效则返回 `true`，否则返回 `false`
     */
    bool isBusValid()
    {
        return (_bus != nullptr);
    }

    /**
     * @brief 设置驱动状态
     *
     * @param[in] state 要设置的新状态
     */
    void setState(State state)
    {
        _state = state;
    }

    RefreshPanelHandle refresh_panel = nullptr;      /*!< 刷新面板句柄 */

private:
    /**
     * @brief 中断处理结构
     */
    struct Interruption {
        /**
         * @brief 回调数据结构
         */
        struct CallbackData {
            void *lcd_ptr = nullptr;      /*!< LCD 实例指针 */
            void *user_data = nullptr;    /*!< 用户提供的的数据 */
        };

        CallbackData data = {};                                           /*!< 回调数据 */
        FunctionDrawBitmapFinishCallback on_draw_bitmap_finish = nullptr; /*!< 绘制完成回调 */
        FunctionRefreshFinishCallback on_refresh_finish = nullptr;        /*!< 刷新完成回调 */
        SemaphoreHandle_t draw_bitmap_finish_sem = nullptr;              /*!< 绘制完成信号量 */
        std::shared_ptr<StaticSemaphore_t> on_draw_bitmap_finish_sem_buffer = nullptr; /*!< 信号量缓冲区 */
    };

    /**
     * @brief 获取完整设备配置
     *
     * 如有必要，将部分配置转换为完整配置
     *
     * @return 完整设备配置的引用
     */
    DeviceFullConfig &getDeviceFullConfig();

    /**
     * @brief 获取完整厂商配置
     *
     * 如有必要，将部分配置转换为完整配置
     *
     * @return 完整厂商配置的引用
     */
    VendorFullConfig &getVendorFullConfig();

#if ESP_PANEL_DRIVERS_BUS_ENABLE_RGB
    /**
     * @brief 获取 RGB 总线刷新面板的完整配置
     *
     * @return RGB 总线刷新面板完整配置的指针，如果未启用 RGB 总线则返回 `nullptr`
     */
    const BusRGB::RefreshPanelFullConfig *getBusRGB_RefreshPanelFullConfig();
#endif

#if ESP_PANEL_DRIVERS_BUS_ENABLE_MIPI_DSI
    /**
     * @brief 获取 MIPI-DSI 总线刷新面板的完整配置
     *
     * @return MIPI-DSI 总线刷新面板完整配置的指针，如果未启用 MIPI-DSI 总线则返回 `nullptr`
     */
    const BusDSI::RefreshPanelFullConfig *getBusDSI_RefreshPanelFullConfig();
#endif

    IRAM_ATTR static bool onDrawBitmapFinish(void *panel_io, void *edata, void *user_ctx);
    IRAM_ATTR static bool onRefreshFinish(void *panel_io, void *edata, void *user_ctx);

    BasicAttributes _basic_attributes = {};     /*!< 基本设备属性 */
    std::shared_ptr<Bus> _bus = nullptr;        /*!< 总线接口指针 */
    Config _config = {};                        /*!< 设备配置 */
    State _state = State::DEINIT;               /*!< 当前驱动状态 */
    Transformation _transformation = {};        /*!< 坐标变换设置 */
    Interruption _interruption = {};            /*!< 中断处理 */
};

} // namespace esp_panel::drivers

#if ESP_PANEL_DRIVERS_BUS_ENABLE_MIPI_DSI
/**
 * @brief 向后兼容的别名
 * @deprecated 请使用 `esp_panel::drivers::LCD::DSI_ColorBarPattern`
 */
using DsiPatternType [[deprecated("Use `esp_panel::drivers::LCD::DSI_ColorBarPattern` instead")]] =
    esp_panel::drivers::LCD::DSI_ColorBarPattern;
#endif

/**
 * @brief 向后兼容的别名
 * @deprecated 请使用 `esp_panel::drivers::LCD`
 */
using ESP_PanelLcd [[deprecated("Use `esp_panel::drivers::LCD` instead")]] = esp_panel::drivers::LCD;
