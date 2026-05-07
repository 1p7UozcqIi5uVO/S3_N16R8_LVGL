#ifndef PCF8575_USER_H
#define PCF8575_USER_H

#include <stdint.h>
#include <stdbool.h>
#include "esp_err.h"
#include "driver/i2c.h"
#include "driver/gpio.h"

#ifdef __cplusplus
extern "C"
{
#endif

// ==================== 配置宏定义 ====================
// I2C地址
#define PCF8575_I2C_ADDR 0x20 // 默认地址（A2=0, A1=0, A0=0）

// I2C参数
#define PCF8575_I2C_PORT I2C_NUM_0
#define PCF8575_SDA_GPIO GPIO_NUM_4
#define PCF8575_SCL_GPIO GPIO_NUM_5
#define PCF8575_I2C_FREQ 100000 // 100kHz

// 中断引脚（设为 -1 表示不使用中断）
#define PCF8575_INT_GPIO GPIO_NUM_6

// ==================== PCF8575 引脚映射表 ====================
// PCF8575 共 16 个 I/O 引脚，分为两个端口（PORT0 和 PORT1）
// 每个端口 8 位，用于配置方向掩码和输出电平掩码
// 引脚名称表示法: 0-7 (PORT0) 和 10-17 (PORT1)
//
// ┌─────────────────────────────────────────────────────────────────────┐
// │                    PCF8575 引脚映射表                          │
// ├─────────────────────────────────────────────────────────────────────┤
// │ 引脚名称 │ 内部索引 │ 掩码位值 │ 端口 │ 说明                │
// ├───────────┼───────────┼───────────┼───────┼────────────────────┤
// │   0       │    0      │  0x0001   │ PORT0 │ P00 低位，bit 0    │
// │   1       │    1      │  0x0002   │ PORT0 │ P01 bit 1         │
// │   2       │    2      │  0x0004   │ PORT0 │ P02 bit 2         │
// │   3       │    3      │  0x0008   │ PORT0 │ P03 bit 3         │
// │   4       │    4      │  0x0010   │ PORT0 │ P04 bit 4         │
// │   5       │    5      │  0x0020   │ PORT0 │ P05 bit 5         │
// │   6       │    6      │  0x0040   │ PORT0 │ P06 bit 6         │
// │   7       │    7      │  0x0080   │ PORT0 │ P07 bit 7，高位    │
// ├───────────┼───────────┼───────────┼───────┼────────────────────┤
// │   10      │    8      │  0x0100   │ PORT1 │ P10 低位，bit 0    │
// │   11      │    9      │  0x0200   │ PORT1 │ P11 bit 1         │
// │   12      │   10      │  0x0400   │ PORT1 │ P12 bit 2         │
// │   13      │   11      │  0x0800   │ PORT1 │ P13 bit 3         │
// │   14      │   12      │  0x1000   │ PORT1 │ P14 bit 4         │
// │   15      │   13      │  0x2000   │ PORT1 │ P15 bit 5         │
// │   16      │   14      │  0x4000   │ PORT1 │ P16 bit 6         │
// │   17      │   15      │  0x8000   │ PORT1 │ P17 bit 7，高位    │
// └───────────┴───────────┴───────────┴───────┴────────────────────┘
//
// ==================== 配置掩码示例 ====================
// 【方向掩码】1=输出，0=输入
// pcf8575_config_dir(&dev, 0x0000);  // 全部输入
// pcf8575_config_dir(&dev, 0xFFFF);  // 全部输出
// pcf8575_config_dir(&dev, 0x00FF);  // 0-7 输出，10-17 输入
// pcf8575_config_dir(&dev, 0xFF00);  // 0-7 输入，10-17 输出
// pcf8575_config_dir(&dev, 0x5555);  // 01010101... 交替配置
//
// 【输出电平掩码】1=高电平，0=低电平
// pcf8575_set_output(&dev, 0x0000);  // 全部低电平
// pcf8575_set_output(&dev, 0xFFFF);  // 全部高电平
// pcf8575_set_output(&dev, 0x00FF);  // 0-7 高电平，10-17 低电平
//
// 【组合配置示例】
// pcf8575_config_dir(&dev, 0x00FF);   // 0-7 输出，10-17 输入
// pcf8575_set_output(&dev, 0x00AA);    // 0-7 中：01010101（0=低,1=高,2=低,3=高...）
// pcf8575_set_output(&dev, 0x5500);    // 10-17 中：01010101（10=低,11=高,12=低,13=高...）
//
// 【引脚名称转换示例】
// const char* name = pcf8575_pin_to_name(0);   // 返回 "0"
// const char* name = pcf8575_pin_to_name(8);   // 返回 "10"
// const char* name = pcf8575_pin_to_name(15);  // 返回 "17"
// uint8_t index = pcf8575_name_to_pin("5");    // 返回 5
// uint8_t index = pcf8575_name_to_pin("12");   // 返回 10
//
// ==================== 便捷宏定义 ====================
// 端口 0 (P00-P07)
#define PCF8575_P00 (1 << 0) // 0x0001
#define PCF8575_P01 (1 << 1) // 0x0002
#define PCF8575_P02 (1 << 2) // 0x0004
#define PCF8575_P03 (1 << 3) // 0x0008
#define PCF8575_P04 (1 << 4) // 0x0010
#define PCF8575_P05 (1 << 5) // 0x0020
#define PCF8575_P06 (1 << 6) // 0x0040
#define PCF8575_P07 (1 << 7) // 0x0080

// 端口 1 (P10-P17)
#define PCF8575_P10 (1 << 8)  // 0x0100
#define PCF8575_P11 (1 << 9)  // 0x0200
#define PCF8575_P12 (1 << 10) // 0x0400
#define PCF8575_P13 (1 << 11) // 0x0800
#define PCF8575_P14 (1 << 12) // 0x1000
#define PCF8575_P15 (1 << 13) // 0x2000
#define PCF8575_P16 (1 << 14) // 0x4000
#define PCF8575_P17 (1 << 15) // 0x8000

    // ==================== 设备结构体 ====================
    /**
     * @brief PCF8575 设备句柄
     * @note PCF8575 引脚特性说明：
     *       - 准双向 I/O 端口：引脚同时具有输入和输出功能
     *       - 输出模式：写入 1=高电平，写入 0=低电平
     *       - 输入模式：写入 1 释放引脚（外部电路控制电平），写入 0 强制拉低
     *       - 读取操作：读取实际引脚电平（无论配置为输入或输出）
     */
    typedef struct
    {
        uint8_t addr;              // I2C 地址 (7位地址)
        uint16_t pin_state;        // 当前引脚输出状态（bit0=P00, bit15=P17）
        uint16_t pin_dir;          // 引脚方向配置（1=输出, 0=输入）
        bool i2c_initialized;      // I2C驱动是否由本组件初始化
        bool int_enabled;          // 是否使用中断
        gpio_num_t int_gpio;       // 中断引脚
        uint16_t last_input_state; // 上次读取的输入状态（用于检测变化）
    } pcf8575_dev_t;

    // ==================== 中断回调类型 ====================
    /**
     * @brief 中断回调函数类型
     * @note 中断回调函数中不能调用 I2C 相关函数、日志输出或延时函数
     */
    typedef void (*pcf8575_isr_t)(void);

    // ==================== 核心API ====================

    /**
     * @brief 初始化 PCF8575（自动检测I2C是否已初始化，不带中断）
     * @param dev 设备句柄指针
     * @return ESP_OK 成功
     * @return ESP_FAIL 失败
     */
    esp_err_t pcf8575_init(pcf8575_dev_t *dev);

    /**
     * @brief 初始化 PCF8575（带中断功能，中断引脚使用预设宏定义）
     * @param dev 设备句柄指针
     * @param isr_callback 中断回调函数（设为 NULL 表示不使用中断）
     * @return ESP_OK 成功
     * @return ESP_FAIL 失败
     * @note 中断引脚由 PCF8575_INT_GPIO 宏定义预设
     */
    esp_err_t pcf8575_init_with_isr(pcf8575_dev_t *dev, pcf8575_isr_t isr_callback);

    /**
     * @brief 反初始化 PCF8575
     * @param dev 设备句柄指针
     * @return ESP_OK 成功
     */
    esp_err_t pcf8575_deinit(pcf8575_dev_t *dev);

    /**
     * @brief 配置引脚方向（使用16位数配置）
     * @param dev 设备句柄指针
     * @param dir_mask 方向掩码（1=输出, 0=输入，bit0=P0, bit15=P15）
     * @note 示例：0xFFFF 表示所有引脚为输出，0x0000 表示所有引脚为输入
     *       0x00FF 表示 P0-P7 输出，P8-P15 输入
     * @return ESP_OK 成功
     */
    esp_err_t pcf8575_config_dir(pcf8575_dev_t *dev, uint16_t dir_mask);

    /**
     * @brief 设置输出引脚的电平（仅对配置为输出的引脚有效）
     * @param dev 设备句柄指针
     * @param level_mask 电平掩码（1=高电平, 0=低电平，bit0=P0, bit15=P15）
     * @return ESP_OK 成功
     */
    esp_err_t pcf8575_set_output(pcf8575_dev_t *dev, uint16_t level_mask);

    /**
     * @brief 设置单个引脚输出电平
     * @param dev 设备句柄指针
     * @param pin 引脚号 (0-15)
     * @param level 0=低电平, 1=高电平
     * @return ESP_OK 成功
     * @return ESP_ERR_INVALID_ARG 引脚号无效或引脚未配置为输出
     */
    esp_err_t pcf8575_set_pin(pcf8575_dev_t *dev, uint8_t pin, bool level);

    /**
     * @brief 通过外部引脚名设置单个引脚输出电平（直观操作）
     * @param dev 设备句柄指针
     * @param pin_name 外部引脚名 ("0"-"7", "10"-"17")
     * @param level 0=低电平, 1=高电平
     * @return ESP_OK 成功
     * @return ESP_ERR_INVALID_ARG 引脚名无效或引脚未配置为输出
     * @note 示例: pcf8575_set_pin_by_name(dev, "11", 1) → 控制外部引脚P11
     */
    esp_err_t pcf8575_set_pin_by_name(pcf8575_dev_t *dev, const char *pin_name, bool level);

    /**
     * @brief 读取所有引脚状态（包括输入和输出）
     * @param dev 设备句柄指针
     * @param value 输出参数，读取到的16位值
     * @return ESP_OK 成功
     */
    esp_err_t pcf8575_read_all(pcf8575_dev_t *dev, uint16_t *value);

    /**
     * @brief 读取单个引脚状态
     * @param dev 设备句柄指针
     * @param pin 引脚号 (0-15)
     * @param level 输出参数，引脚电平 (0=低, 1=高)
     * @return ESP_OK 成功
     */
    esp_err_t pcf8575_read_pin(pcf8575_dev_t *dev, uint8_t pin, bool *level);

    /**
     * @brief 获取输入引脚中断触发状态（对比上次读取值）
     * @param dev 设备句柄指针
     * @param changed_pins 输出参数，发生变化的引脚掩码（1=有变化, 0=无变化）
     * @param current_value 输出参数，当前所有引脚的值
     * @return ESP_OK 成功
     * @note 此函数会保存当前状态，下次调用时对比检测变化
     */
    esp_err_t pcf8575_get_interrupt_pins(pcf8575_dev_t *dev, uint16_t *changed_pins, uint16_t *current_value);

    /**
     * @brief 获取所有变化的引脚（返回引脚名称数组）
     * @param dev 设备句柄指针
     * @param changed_pins 变化的引脚掩码
     * @param pin_names 输出参数，引脚名称数组（如 ["P02", "P15", ...]）
     * @param max_count 最大可存储的引脚名称数量
     * @return 实际变化的引脚数量
     * @example
     * uint16_t changed = 0x0404; // P02 和 P10 变化
     * char names[16][4]; // 最多16个引脚，每个名称最多3字符
     * int count = pcf8575_get_changed_pin_names(changed, names, 16);
     * // count = 2, names[0] = "P02", names[1] = "P10"
     */
    int pcf8575_get_changed_pin_names(uint16_t changed_pins, char (*pin_names)[4], int max_count);

    /**
     * @brief 检测引脚电平变化（上升沿或下降沿）
     * @param dev 设备句柄指针
     * @param pin 要检测的引脚号 (0-15)
     * @param edge_type 边沿类型：PCF8575_EDGE_ANY=任意, PCF8575_EDGE_RISING=上升, PCF8575_EDGE_FALLING=下降
     * @param current_value 当前读取的引脚值（从 pcf8575_get_interrupt_pins 获取）
     * @return true 检测到指定边沿
     * @return false 未检测到
     * @note 使用方法: 先调用 pcf8575_get_interrupt_pins 获取 current_value，再调用此函数
     * @example
     * uint16_t changed, curr;
     * pcf8575_get_interrupt_pins(&dev, &changed, &curr);
     * if (pcf8575_detect_edge(&dev, 2, PCF8575_EDGE_RISING, curr)) {
     *     // P02 上升沿触发
     * }
     */
    bool pcf8575_detect_edge(pcf8575_dev_t *dev, uint8_t pin, uint8_t edge_type, uint16_t current_value);

// 边沿类型定义
#define PCF8575_EDGE_ANY 0     // 任意变化
#define PCF8575_EDGE_RISING 1  // 上升沿 (0->1)
#define PCF8575_EDGE_FALLING 2 // 下降沿 (1->0)

    /**
     * @brief 将内部索引转换为引脚名称字符串
     * @param pin_index 内部索引 (0-15)
     * @return 引脚名称字符串 (如 "0", "1", ..., "7", "10", "11", ..., "17")
     * @note 映射关系:
     *       - 0-7 → "0"~"7" (对应 P00~P07)
     *       - 8-15 → "10"~"17" (对应 P10~P17)
     */
    const char *pcf8575_pin_to_name(uint8_t pin_index);

    /**
     * @brief 将引脚名称转换为内部索引
     * @param pin_name 引脚名称 (如 "0"~"7" 或 "10"~"17")
     * @return 内部索引 (0-15)，如果无效则返回 0xFF
     * @note 支持 "0"~"7" 和 "10"~"17" 格式
     */
    uint8_t pcf8575_name_to_pin(const char *pin_name);

    /**
     * @brief 获取引脚状态变化描述
     * @param changed_pins 变化的引脚掩码
     * @param prev_value 上次值
     * @param curr_value 当前值
     * @param pin 输出参数，变化的引脚号 (0-15)
     * @param is_rising_edge 输出参数，true=上升沿，false=下降沿
     * @return ESP_OK 成功
     * @return ESP_ERR_NOT_FOUND 没有变化的引脚
     */
    esp_err_t pcf8575_get_first_changed_pin(uint16_t changed_pins, uint16_t prev_value, uint16_t curr_value,
                                            uint8_t *pin, bool *is_rising_edge);

    /**
     * @brief 获取指定边沿类型的引脚变化
     * @param changed_pins 变化的引脚掩码
     * @param prev_value 上次值
     * @param curr_value 当前值
     * @param edge_type 边沿类型：PCF8575_EDGE_ANY=任意, PCF8575_EDGE_RISING=上升, PCF8575_EDGE_FALLING=下降
     * @param pin 输出参数，变化的引脚号 (0-15)
     * @return ESP_OK 成功
     * @return ESP_ERR_NOT_FOUND 没有符合条件的引脚
     * @note 此函数会从 changed_pins 中清除已处理的引脚
     * @example
     * // 只检测下降沿（按键按下，假设按键接上拉电阻）
     * while (pcf8575_get_first_edge_pin(&changed, prev, curr, PCF8575_EDGE_FALLING, &pin) == ESP_OK) {
     *     printf("按键按下: %s\n", pcf8575_pin_to_name(pin));
     * }
     */
    esp_err_t pcf8575_get_first_edge_pin(uint16_t *changed_pins, uint16_t prev_value, uint16_t curr_value,
                                         uint8_t edge_type, uint8_t *pin);

#ifdef __cplusplus
}
#endif

#endif // PCF8575_USER_H
