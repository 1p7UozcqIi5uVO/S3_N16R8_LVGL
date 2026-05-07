#include <stdio.h>
#include "UART_User.h"

// 定义接收缓冲区大小
#define UART_RX_BUF_SIZE 256
#define UART_TX_BUF_SIZE 256

/**
 * @brief 初始化UART串口通信
 *
 * 该函数配置并初始化UART0串口，设置波特率、数据位、校验位等参数，
 * 安装UART驱动程序并设置默认引脚配置。
 *
 * @return esp_err_t 返回操作结果
 *   - ESP_OK: 初始化成功
 *   - 其他错误码: 初始化失败，具体错误码参考ESP-IDF文档
 */
esp_err_t Uart_init()
{
    esp_err_t ret;
    /* 配置UART参数结构体 */
    uart_config_t cfg = {
        .baud_rate = 115200,                  // 波特率设置为115200
        .data_bits = UART_DATA_8_BITS,        // 8位数据位
        .parity = UART_PARITY_DISABLE,        // 无校验位
        .stop_bits = UART_STOP_BITS_1,        // 1位停止位
        .flow_ctrl = UART_HW_FLOWCTRL_DISABLE // 禁用硬件流控
    };

    /* 应用UART参数配置并设置引脚 */
    ret = uart_param_config(UART_NUM_user, &cfg);
    ESP_ERROR_CHECK(ret);
    if (ret != ESP_OK)
    {
        ESP_LOGE("UART init", "UART0配置失败");
        return ret;
    }
    else
    {
        ESP_LOGI("UART init", "UART0配置成功");
    }
    ret = uart_set_pin(UART_NUM_user, tx_io_user, rx_io_user, rts_io_user, cts_io_user);
    ESP_ERROR_CHECK(ret);
    if (ret != ESP_OK)
    {
        ESP_LOGE("UART init", "UART0引脚配置失败");

        return ret;
    }
    else
    {
        ESP_LOGI("UART init", "UART0引脚配置成功");
    }

    /* 安装UART驱动程序并返回结果 */
    ret = uart_driver_install(UART_NUM_user, UART_RX_BUF_SIZE, UART_TX_BUF_SIZE, 0, NULL, 0);

    if (ret != ESP_OK)
    {
        ESP_LOGE("UART init", "UART0驱动安装失败");
        return ret;
    }
    else
    {
        ESP_LOGI("UART init", "UART0驱动安装成功");
    }
    return ret;
}

/**
 * @brief 初始化用户自定义UART端口
 *
 * 该函数用于初始化ESP32的UART端口，支持指定端口号和收发引脚。
 * 可以使用默认配置或自定义引脚配置。
 *
 * @param port UART端口号，-1表示使用默认UART0，有效范围[0, UART_NUM_MAX)
 * @param rx 接收引脚号，-1表示使用默认引脚，必须与tx同时配置或同时使用默认值
 * @param tx 发送引脚号，-1表示使用默认引脚，必须与rx同时配置或同时使用默认值
 *
 * @return esp_err_t 返回操作结果
 *         - ESP_OK: 初始化成功
 *         - ESP_ERR_INVALID_ARG: 参数无效（端口号超出范围或引脚配置不当）
 *         - 其他: UART配置或安装过程中的错误码
 */
esp_err_t Uart_init_user(int port, int rx, int tx)
{
    // 参数验证和默认值处理
    uart_port_t uart_port;
    if (port == -1)
    {
        uart_port = UART_NUM_0; // 默认使用UART0
        ESP_LOGI("UART init", "使用默认UART0配置");
    }
    else if (port >= 0 && port < UART_NUM_MAX)
    {
        uart_port = (uart_port_t)port;
    }
    else
    {
        ESP_LOGE("UART init", "无效的UART端口号: %d", port);
        return ESP_ERR_INVALID_ARG;
    }

    // 检查引脚配置逻辑
    if (rx == -1 && tx == -1)
    {
        // 使用默认引脚配置
        ESP_LOGI("UART init", "使用UART%d默认引脚配置", uart_port);
    }
    else if (rx == -1 || tx == -1)
    {
        // 只配置了RX或TX中的一个，返回错误
        ESP_LOGE("UART init", "必须同时配置RX和TX引脚,或都不配置(使用-1)");
        return ESP_ERR_INVALID_ARG;
    }
    else if (rx < 0 || tx < 0)
    {
        // 引脚号为负值但不是-1
        ESP_LOGE("UART init", "引脚号必须>=0或使用-1表示默认值");
        return ESP_ERR_INVALID_ARG;
    }

    esp_err_t ret;
    /* 配置UART参数结构体 */
    uart_config_t cfg = {
        .baud_rate = 115200,                  // 波特率设置为115200
        .data_bits = UART_DATA_8_BITS,        // 8位数据位
        .parity = UART_PARITY_DISABLE,        // 无校验位
        .stop_bits = UART_STOP_BITS_1,        // 1位停止位
        .flow_ctrl = UART_HW_FLOWCTRL_DISABLE // 禁用硬件流控
    };

    ret = uart_param_config(uart_port, &cfg);
    if (ret != ESP_OK)
    {
        ESP_LOGE("UART init", "UART%d参数配置失败", uart_port);
        return ret;
    }
    ESP_LOGI("UART init", "UART%d参数配置成功", uart_port);

    // 使用-1表示默认引脚，否则使用指定引脚
    ret = uart_set_pin(uart_port,
                       tx == -1 ? UART_PIN_NO_CHANGE : tx,
                       rx == -1 ? UART_PIN_NO_CHANGE : rx,
                       UART_PIN_NO_CHANGE,
                       UART_PIN_NO_CHANGE);
    if (ret != ESP_OK)
    {
        ESP_LOGE("UART init", "UART%d引脚配置失败", uart_port);
        return ret;
    }
    ESP_LOGI("UART init", "UART%d引脚配置成功", uart_port);

    /* 安装UART驱动程序并返回结果 */
    ret = uart_driver_install(uart_port, UART_RX_BUF_SIZE, UART_TX_BUF_SIZE, 0, NULL, 0);
    if (ret != ESP_OK)
    {
        ESP_LOGE("UART init", "UART%d驱动安装失败", uart_port);
        return ret;
    }
    ESP_LOGI("UART init", "UART%d驱动安装成功", uart_port);

    return ret;
}

/**
 * @brief 通用UART数据发送函数
 *
 * 该函数不关心数据类型，直接转发数据到UART接口
 *
 * @param data 要发送的数据指针(可以是任意类型)
 * @param len 要发送的数据长度(字节数)
 * @return int 实际发送的字节数，失败返回负值
 */
int uart_send_data(const void *data, size_t len)
{
    return uart_write_bytes(UART_NUM_user, data, len);
}

/**
 * @brief 增强型UART数据接收函数
 *
 * 该函数同时提供字符缓冲区(字符串)和原始数据缓冲区(二进制)两种形式的数据
 *
 * @param data_buf 原始数据接收缓冲区
 * @param data_size 原始数据缓冲区大小
 * @param str_buf 字符串接收缓冲区(可选)
 * @param str_size 字符串缓冲区大小(如果str_buf不为NULL则必须提供)
 * @return int
 *   - >0: 实际接收的数据字节数(原始数据长度)
 *   - <=0: 接收失败的错误码
 */
int uart_receive_enhanced(int prot, void *data_buf, size_t data_size,
                          char *str_buf, size_t str_size)
{
    // 获取当前缓冲区内已有数据长度
    size_t buffered_len = 0;
    esp_err_t err = uart_get_buffered_data_len(prot, &buffered_len);

    if (err != ESP_OK)
    {
        ESP_LOGE("UART", "获取缓冲数据长度失败: %d", err);
        return -1;
    }

    // 如果没有数据可读，直接返回0
    if (buffered_len == 0)
    {
        if (str_buf != NULL)
        {
            str_buf[0] = '\0'; // 清空字符串缓冲区
        }
        return 0;
    }

    // 确保不超过data_size
    size_t read_len = buffered_len > data_size ? data_size : buffered_len;

    // 读取数据
    int len = uart_read_bytes(prot, data_buf, read_len, portMAX_DELAY); // 0表示不等待

    if (len <= 0)
    {
        ESP_LOGE("UART", "读取数据失败: %d", len);
        return len;
    }

    // 如果提供了字符串缓冲区，则尝试转换为字符串
    if (str_buf != NULL && str_size > 0)
    {
        // 确保字符串缓冲区足够容纳数据+终止符
        size_t copy_len = len < str_size - 1 ? len : str_size - 1;

        // 尝试判断是否为可打印字符
        bool is_string = true;
        uint8_t *data = (uint8_t *)data_buf;

        for (int i = 0; i < copy_len; i++)
        {
            // 如果有非ASCII可打印字符(除换行回车外)，则不是字符串
            if (data[i] < 32 && data[i] != '\n' && data[i] != '\r')
            {
                is_string = false;
                break;
            }
        }

        // 如果是字符串，复制到字符串缓冲区并添加终止符
        if (is_string)
        {
            memcpy(str_buf, data_buf, copy_len);
            str_buf[copy_len] = '\0';
        }
        else
        {
            str_buf[0] = '\0'; // 不是字符串则清空字符串缓冲区
        }
    }

    return len;
}
