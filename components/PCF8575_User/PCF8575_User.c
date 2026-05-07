#include "PCF8575_User.h"
#include "esp_log.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include <string.h>
#include <stdlib.h>

static const char *TAG = "PCF8575";

// ==================== I2C检测函数 ====================
static bool pcf8575_is_i2c_initialized(i2c_port_t port)
{
    // 尝试配置 I2C 参数来检测是否已初始化
    // ESP_ERR_INVALID_STATE 表示驱动已安装，其他错误表示未初始化
    i2c_config_t conf = {
        .mode = I2C_MODE_MASTER,
        .sda_io_num = GPIO_NUM_NC,
        .scl_io_num = GPIO_NUM_NC,
        .sda_pullup_en = GPIO_PULLUP_ENABLE,
        .scl_pullup_en = GPIO_PULLUP_ENABLE,
        .master.clk_speed = 100000,
    };

    esp_err_t ret = i2c_param_config(port, &conf);

    if (ret == ESP_ERR_INVALID_STATE)
    {
        ESP_LOGD(TAG, "I2C%d 已初始化", port);
        return true;
    }

    ESP_LOGD(TAG, "I2C%d 未初始化", port);
    return false;
}

// ==================== I2C初始化函数（内部） ====================
static esp_err_t pcf8575_i2c_init(i2c_port_t port, gpio_num_t sda_gpio, gpio_num_t scl_gpio, uint32_t freq_hz)
{
    i2c_config_t conf = {
        .mode = I2C_MODE_MASTER,
        .sda_io_num = sda_gpio,
        .scl_io_num = scl_gpio,
        .sda_pullup_en = GPIO_PULLUP_ENABLE,
        .scl_pullup_en = GPIO_PULLUP_ENABLE,
        .master.clk_speed = freq_hz,
    };

    esp_err_t ret = i2c_param_config(port, &conf);
    if (ret != ESP_OK)
    {
        ESP_LOGE(TAG, "I2C 参数配置失败: %s", esp_err_to_name(ret));
        return ret;
    }

    ret = i2c_driver_install(port, conf.mode, 0, 0, 0);
    if (ret != ESP_OK)
    {
        ESP_LOGE(TAG, "I2C 驱动安装失败: %s", esp_err_to_name(ret));
        return ret;
    }

    ESP_LOGI(TAG, "I2C%d 初始化成功 (SDA=%d, SCL=%d, %lu Hz)",
             port, sda_gpio, scl_gpio, freq_hz);
    return ESP_OK;
}

// ==================== I2C读写函数（内部） ====================
static esp_err_t pcf8575_i2c_write(pcf8575_dev_t *dev, uint16_t data)
{
    uint8_t buf[2] = {data & 0xFF, (data >> 8) & 0xFF}; // 低字节在前

    i2c_cmd_handle_t cmd = i2c_cmd_link_create();
    i2c_master_start(cmd);
    i2c_master_write_byte(cmd, (dev->addr << 1) | I2C_MASTER_WRITE, true);
    i2c_master_write(cmd, buf, 2, true);
    i2c_master_stop(cmd);

    esp_err_t ret = i2c_master_cmd_begin(PCF8575_I2C_PORT, cmd, pdMS_TO_TICKS(1000));
    i2c_cmd_link_delete(cmd);

    if (ret != ESP_OK)
    {
        ESP_LOGE(TAG, "I2C 写入失败: %s", esp_err_to_name(ret));
    }

    return ret;
}

static esp_err_t pcf8575_i2c_read(pcf8575_dev_t *dev, uint16_t *data)
{
    uint8_t buf[2] = {0};

    i2c_cmd_handle_t cmd = i2c_cmd_link_create();
    i2c_master_start(cmd);
    i2c_master_write_byte(cmd, (dev->addr << 1) | I2C_MASTER_READ, true);
    i2c_master_read(cmd, buf, 2, I2C_MASTER_LAST_NACK);
    i2c_master_stop(cmd);

    esp_err_t ret = i2c_master_cmd_begin(PCF8575_I2C_PORT, cmd, pdMS_TO_TICKS(1000));
    i2c_cmd_link_delete(cmd);

    if (ret == ESP_OK)
    {
        *data = (buf[1] << 8) | buf[0]; // 高字节在后
    }
    else
    {
        ESP_LOGE(TAG, "I2C 读取失败: %s", esp_err_to_name(ret));
    }

    return ret;
}

// ==================== GPIO中断处理 ====================
static void IRAM_ATTR pcf8575_isr_handler(void *arg)
{
    pcf8575_isr_t user_isr = (pcf8575_isr_t)arg;
    if (user_isr != NULL)
    {
        user_isr();
    }
}

// ==================== 核心API实现 ====================

esp_err_t pcf8575_init(pcf8575_dev_t *dev)
{
    return pcf8575_init_with_isr(dev, NULL);
}

esp_err_t pcf8575_init_with_isr(pcf8575_dev_t *dev, pcf8575_isr_t isr_callback)
{
    if (dev == NULL)
    {
        ESP_LOGE(TAG, "设备句柄为空");
        return ESP_ERR_INVALID_ARG;
    }

    // 检测 I2C 是否已初始化
    bool i2c_ready = pcf8575_is_i2c_initialized(PCF8575_I2C_PORT);

    // 如果 I2C 未初始化，则初始化
    if (!i2c_ready)
    {
        esp_err_t ret = pcf8575_i2c_init(PCF8575_I2C_PORT, PCF8575_SDA_GPIO, PCF8575_SCL_GPIO, PCF8575_I2C_FREQ);
        if (ret != ESP_OK)
        {
            return ret;
        }
        dev->i2c_initialized = true;
        ESP_LOGI(TAG, "I2C 由 PCF8575 组件初始化");
    }
    else
    {
        dev->i2c_initialized = false;
        ESP_LOGI(TAG, "I2C 已由其他组件初始化，跳过初始化");
    }

    // 初始化设备结构体
    dev->addr = PCF8575_I2C_ADDR;
    dev->pin_state = 0x0000;        // 初始所有引脚为低电平
    dev->pin_dir = 0x0000;         // 初始所有引脚为输入
    dev->int_gpio = PCF8575_INT_GPIO;
    dev->int_enabled = (PCF8575_INT_GPIO != GPIO_NUM_NC && isr_callback != NULL);
    dev->last_input_state = 0xFFFF; // 初始化输入状态（假设初始全高）

    // 配置中断引脚（如果启用）
    if (dev->int_enabled)
    {
        gpio_config_t io_conf = {
            .pin_bit_mask = (1ULL << PCF8575_INT_GPIO),
            .mode = GPIO_MODE_INPUT,
            .pull_up_en = GPIO_PULLUP_ENABLE,
            .pull_down_en = GPIO_PULLDOWN_DISABLE,
            .intr_type = GPIO_INTR_NEGEDGE, // 下降沿触发
        };

        esp_err_t ret = gpio_config(&io_conf);
        if (ret != ESP_OK)
        {
            ESP_LOGE(TAG, "GPIO 配置失败: %s", esp_err_to_name(ret));
            return ret;
        }

        ret = gpio_install_isr_service(0);
        if (ret != ESP_OK && ret != ESP_ERR_INVALID_STATE)
        {
            ESP_LOGE(TAG, "GPIO ISR 服务安装失败: %s", esp_err_to_name(ret));
            return ret;
        }

        ret = gpio_isr_handler_add(PCF8575_INT_GPIO, pcf8575_isr_handler, (void *)isr_callback);
        if (ret != ESP_OK)
        {
            ESP_LOGE(TAG, "GPIO ISR 处理器添加失败: %s", esp_err_to_name(ret));
            return ret;
        }

        ESP_LOGI(TAG, "中断已启用 (GPIO %d)", PCF8575_INT_GPIO);
    }

    // 初始写入所有引脚为低电平
    esp_err_t ret = pcf8575_i2c_write(dev, dev->pin_state);
    if (ret != ESP_OK)
    {
        ESP_LOGE(TAG, "PCF8575 初始化写入失败");
        return ret;
    }

    ESP_LOGI(TAG, "PCF8575 初始化成功 (地址: 0x%02X)", PCF8575_I2C_ADDR);
    return ESP_OK;
}

esp_err_t pcf8575_deinit(pcf8575_dev_t *dev)
{
    if (dev == NULL)
    {
        return ESP_ERR_INVALID_ARG;
    }

    // 移除中断处理器（如果已启用）
    if (dev->int_enabled && dev->int_gpio != GPIO_NUM_NC)
    {
        gpio_isr_handler_remove(dev->int_gpio);
        ESP_LOGI(TAG, "中断处理器已移除");
        dev->int_enabled = false;
    }

    // 如果 I2C 由本组件初始化，则反初始化
    if (dev->i2c_initialized)
    {
        esp_err_t ret = i2c_driver_delete(PCF8575_I2C_PORT);
        if (ret != ESP_OK)
        {
            ESP_LOGE(TAG, "I2C 驱动删除失败: %s", esp_err_to_name(ret));
            return ret;
        }
        ESP_LOGI(TAG, "I2C 由 PCF8575 组件反初始化");
        dev->i2c_initialized = false;
    }

    ESP_LOGI(TAG, "PCF8575 反初始化成功");
    return ESP_OK;
}

esp_err_t pcf8575_config_dir(pcf8575_dev_t *dev, uint16_t dir_mask)
{
    if (dev == NULL)
    {
        return ESP_ERR_INVALID_ARG;
    }

    dev->pin_dir = dir_mask;

    // PCF8575 特性：写入 1 表示输入（释放总线），写入 0 表示输出低电平
    // 对于输出引脚，保持当前输出电平；对于输入引脚，写入 1（释放）
    uint16_t write_val = dev->pin_state;
    for (int i = 0; i < 16; i++)
    {
        if ((dir_mask & (1 << i)) == 0)
        {
            // 输入：设置位为 1
            write_val |= (1 << i);
        }
        // 输出：保持原值（0 或 1）
    }

    esp_err_t ret = pcf8575_i2c_write(dev, write_val);
    if (ret == ESP_OK)
    {
        dev->pin_state = write_val;
        ESP_LOGD(TAG, "方向配置成功: 0x%04X", dir_mask);
    }

    return ret;
}

esp_err_t pcf8575_set_output(pcf8575_dev_t *dev, uint16_t level_mask)
{
    if (dev == NULL)
    {
        return ESP_ERR_INVALID_ARG;
    }

    // 只对配置为输出的引脚设置电平
    uint16_t write_val = dev->pin_state;
    for (int i = 0; i < 16; i++)
    {
        if (dev->pin_dir & (1 << i))
        {
            // 输出引脚：更新电平
            if (level_mask & (1 << i))
            {
                write_val |= (1 << i); // 设置为 1
            }
            else
            {
                write_val &= ~(1 << i); // 设置为 0
            }
        }
        // 输入引脚：保持为 1（释放总线）
    }

    esp_err_t ret = pcf8575_i2c_write(dev, write_val);
    if (ret == ESP_OK)
    {
        dev->pin_state = write_val;
        ESP_LOGD(TAG, "输出设置成功: 0x%04X", level_mask);
    }

    return ret;
}

esp_err_t pcf8575_set_pin(pcf8575_dev_t *dev, uint8_t pin, bool level)
{
    if (dev == NULL || pin > 15)
    {
        return ESP_ERR_INVALID_ARG;
    }

    // 检查引脚是否配置为输出
    if (!(dev->pin_dir & (1 << pin)))
    {
        ESP_LOGE(TAG, "引脚 %d 未配置为输出", pin);
        return ESP_ERR_INVALID_ARG;
    }

    uint16_t write_val = dev->pin_state;
    if (level)
    {
        write_val |= (1 << pin);
    }
    else
    {
        write_val &= ~(1 << pin);
    }

    esp_err_t ret = pcf8575_i2c_write(dev, write_val);
    if (ret == ESP_OK)
    {
        dev->pin_state = write_val;
        ESP_LOGD(TAG, "引脚 %d 设置为 %d", pin, level);
    }

    return ret;
}

esp_err_t pcf8575_set_pin_by_name(pcf8575_dev_t *dev, const char *pin_name, bool level)
{
    if (dev == NULL || pin_name == NULL)
    {
        return ESP_ERR_INVALID_ARG;
    }

    // 将外部引脚名转换为内部索引
    uint8_t pin_index = pcf8575_name_to_pin(pin_name);
    if (pin_index == 0xFF)
    {
        ESP_LOGE(TAG, "无效的引脚名: %s", pin_name);
        return ESP_ERR_INVALID_ARG;
    }

    // 调用原始函数
    return pcf8575_set_pin(dev, pin_index, level);
}

esp_err_t pcf8575_read_all(pcf8575_dev_t *dev, uint16_t *value)
{
    if (dev == NULL || value == NULL)
    {
        return ESP_ERR_INVALID_ARG;
    }

    return pcf8575_i2c_read(dev, value);
}

esp_err_t pcf8575_read_pin(pcf8575_dev_t *dev, uint8_t pin, bool *level)
{
    if (dev == NULL || pin > 15 || level == NULL)
    {
        return ESP_ERR_INVALID_ARG;
    }

    uint16_t value;
    esp_err_t ret = pcf8575_read_all(dev, &value);
    if (ret == ESP_OK)
    {
        *level = (value >> pin) & 0x01;
    }

    return ret;
}

esp_err_t pcf8575_get_interrupt_pins(pcf8575_dev_t *dev, uint16_t *changed_pins, uint16_t *current_value)
{
    if (dev == NULL || changed_pins == NULL || current_value == NULL)
    {
        return ESP_ERR_INVALID_ARG;
    }

    // 读取当前所有引脚状态
    esp_err_t ret = pcf8575_read_all(dev, current_value);
    if (ret != ESP_OK)
    {
        return ret;
    }

    // 对比上次状态，找出变化的引脚
    *changed_pins = dev->last_input_state ^ (*current_value);

    // 保存当前状态供下次对比
    dev->last_input_state = *current_value;

    if (*changed_pins != 0)
    {
        ESP_LOGD(TAG, "检测到引脚变化: 0x%04X, 当前值: 0x%04X", *changed_pins, *current_value);
    }

    return ESP_OK;
}

// ==================== 引脚号转换函数 ====================

const char* pcf8575_pin_to_name(uint8_t pin_index)
{
    static const char* pin_names[] = {
        "0", "1", "2", "3", "4", "5", "6", "7",      // 0-7 (P00-P07)
        "10", "11", "12", "13", "14", "15", "16", "17"  // 8-15 (P10-P17)
    };

    if (pin_index < 16)
    {
        return pin_names[pin_index];
    }
    return "INVALID";
}

uint8_t pcf8575_name_to_pin(const char* pin_name)
{
    if (pin_name == NULL || strlen(pin_name) == 0)
    {
        return 0xFF; // 无效
    }

    // 解析格式: "0"~"7" 或 "10"~"17"
    int pin_num = atoi(pin_name);

    // 检查范围: 0-7 或 10-17
    if ((pin_num >= 0 && pin_num <= 7) || (pin_num >= 10 && pin_num <= 17))
    {
        // 转换为内部索引: 0-7→0-7, 10-17→8-15
        if (pin_num <= 7)
        {
            return pin_num;  // 0-7 → 0-7
        }
        else
        {
            return pin_num - 2;  // 10-17 → 8-15 (减去端口0的8位)
        }
    }

    return 0xFF; // 无效
}

bool pcf8575_detect_edge(pcf8575_dev_t *dev, uint8_t pin, uint8_t edge_type, uint16_t current_value)
{
    if (dev == NULL || pin > 15)
    {
        return false;
    }

    uint16_t pin_mask = (1 << pin);

    // edge_type: PCF8575_EDGE_ANY=任意, PCF8575_EDGE_RISING=上升, PCF8575_EDGE_FALLING=下降
    switch (edge_type)
    {
        case PCF8575_EDGE_RISING: // 上升沿 (0->1)
            return !(dev->last_input_state & pin_mask) && (current_value & pin_mask);

        case PCF8575_EDGE_FALLING: // 下降沿 (1->0)
            return (dev->last_input_state & pin_mask) && !(current_value & pin_mask);

        case PCF8575_EDGE_ANY: // 任意变化
        default:
            return (dev->last_input_state ^ current_value) & pin_mask;
    }
}

esp_err_t pcf8575_get_first_changed_pin(uint16_t changed_pins, uint16_t prev_value, uint16_t curr_value,
                                            uint8_t *pin, bool *is_rising_edge)
{
    if (pin == NULL || is_rising_edge == NULL)
    {
        return ESP_ERR_INVALID_ARG;
    }

    // 找到第一个变化的引脚
    for (uint8_t i = 0; i < 16; i++)
    {
        if (changed_pins & (1 << i))
        {
            *pin = i;
            *is_rising_edge = !(prev_value & (1 << i)) && (curr_value & (1 << i));
            ESP_LOGD(TAG, "变化的引脚: %s, %s沿", pcf8575_pin_to_name(i), *is_rising_edge ? "上升" : "下降");
            return ESP_OK;
        }
    }

    return ESP_ERR_NOT_FOUND;
}

esp_err_t pcf8575_get_first_edge_pin(uint16_t *changed_pins, uint16_t prev_value, uint16_t curr_value,
                                    uint8_t edge_type, uint8_t *pin)
{
    if (changed_pins == NULL || pin == NULL)
    {
        return ESP_ERR_INVALID_ARG;
    }

    // 根据边沿类型查找匹配的引脚
    for (uint8_t i = 0; i < 16; i++)
    {
        if (*changed_pins & (1 << i))
        {
            bool is_rising = !(prev_value & (1 << i)) && (curr_value & (1 << i));
            bool is_falling = (prev_value & (1 << i)) && !(curr_value & (1 << i));

            // 检查是否匹配指定的边沿类型
            if ((edge_type == PCF8575_EDGE_ANY) ||
                (edge_type == PCF8575_EDGE_RISING && is_rising) ||
                (edge_type == PCF8575_EDGE_FALLING && is_falling))
            {
                *pin = i;
                // 清除已处理的引脚
                *changed_pins &= ~(1 << i);

                const char* edge_str = (edge_type == PCF8575_EDGE_RISING) ? "上升" :
                                    (edge_type == PCF8575_EDGE_FALLING) ? "下降" :
                                    (is_rising ? "上升" : "下降");
                ESP_LOGD(TAG, "匹配的引脚: %s, %s沿", pcf8575_pin_to_name(i), edge_str);
                return ESP_OK;
            }
        }
    }

    return ESP_ERR_NOT_FOUND;
}

int pcf8575_get_changed_pin_names(uint16_t changed_pins, char (*pin_names)[4], int max_count)
{
    int count = 0;
    for (uint8_t i = 0; i < 16 && count < max_count; i++)
    {
        if (changed_pins & (1 << i))
        {
            strcpy(pin_names[count], pcf8575_pin_to_name(i));
            count++;
        }
    }
    return count;
}

