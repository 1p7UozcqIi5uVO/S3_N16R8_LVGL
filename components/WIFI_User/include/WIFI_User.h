#ifndef WIFI_USER_H
#define WIFI_USER_H

#include <stdbool.h>
#include <time.h>
#include <stdint.h>
#include "esp_now.h"

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief 初始化 WiFi 和 SNTP
 *        启动 WiFi 连接并配置 SNTP 服务器
 */
void wifi_sntp_init(void);

/**
 * @brief 获取网络时间（按需获取，不等待）
 *        如果已同步，立即返回时间；否则触发同步并返回 false
 *
 * @param[out] hour 时
 * @param[out] min 分
 * @param[out] sec 秒
 * @return true 成功获取到时间
 * @return false 时间未同步，稍后重试
 */
bool get_network_time(int *hour, int *min, int *sec);

/**
 * @brief 检查时间是否已同步
 * @return true 已同步
 * @return false 未同步
 */
bool is_time_synced(void);

// ==================== ESP-NOW 接口 ====================

#define ESPNOW_MAX_SLAVES 5
#define ESPNOW_MAX_DATA_LEN 250
#define ESPNOW_TIMEOUT_MS 1000

/**
 * @brief ESP-NOW 命令类型
 */
typedef enum {
    ESPNOW_CMD_POWER = 0x01,       // 开关
    ESPNOW_CMD_BRIGHTNESS = 0x02,  // 亮度
    ESPNOW_CMD_COLOR = 0x03,       // 颜色
    ESPNOW_CMD_MODE = 0x04,        // 模式
    ESPNOW_CMD_SPEED = 0x05,       // 速度
    ESPNOW_CMD_QUERY = 0x10,       // 查询状态
    ESPNOW_CMD_SYNC = 0x20,         // 同步配置
} espnow_cmd_type_t;

/**
 * @brief ESP-NOW 数据包格式
 */
typedef struct __attribute__((packed)) {
    uint8_t cmd;                    // 命令类型
    uint8_t param1;                // 参数1 (开关/亮度/模式等)
    uint8_t param2;                // 参数2 (R/速度等)
    uint8_t param3;                // 参数3 (G等)
    uint8_t param4;                // 参数4 (B等)
    uint16_t crc;                  // CRC16 校验
} espnow_data_t;

/**
 * @brief 从设备信息
 */
typedef struct {
    uint8_t mac[6];                // MAC 地址
    char name[16];                 // 设备名称
    bool online;                   // 在线状态
    int8_t rssi;                   // 信号强度
    uint32_t last_seen;            // 最后通信时间 (ms)
} espnow_slave_t;

/**
 * @brief ESP-NOW 接收回调函数类型
 *        当收到从设备数据时调用
 * @param[in] src_mac 源 MAC 地址
 * @param[in] data 接收到的数据
 * @param[in] len 数据长度
 */
typedef void (*espnow_recv_callback_t)(const uint8_t *src_mac, const espnow_data_t *data, int len);

/**
 * @brief 初始化 ESP-NOW 主控端
 * @note 必须在 wifi_sntp_init() 之后调用
 * @return ESP_OK 成功
 * @return ESP_FAIL 失败
 */
esp_err_t espnow_master_init(void);

/**
 * @brief 注册数据接收回调
 * @param[in] callback 回调函数指针
 * @return ESP_OK 成功
 */
esp_err_t espnow_register_recv_cb(espnow_recv_callback_t callback);

/**
 * @brief 扫描在线从设备
 *        广播查询命令，收集响应
 * @param[in] timeout_ms 扫描超时时间 (毫秒)
 * @return 扫描到的设备数量
 */
int espnow_scan_slaves(int timeout_ms);

/**
 * @brief 获取从设备列表
 * @param[out] slaves 从设备数组
 * @param[in] max_count 数组最大容量
 * @return 实际设备数量
 */
int espnow_get_slaves(espnow_slave_t *slaves, int max_count);

/**
 * @brief 获取从设备数量
 * @return 设备数量
 */
int espnow_get_slave_count(void);

/**
 * @brief 发送命令到指定从设备
 * @param[in] mac 目标设备 MAC 地址
 * @param[in] data 数据包
 * @param[in] wait_ack 是否等待 ACK
 * @param[in] timeout_ms 等待超时时间 (毫秒)
 * @return ESP_OK 发送成功
 * @return ESP_ERR_TIMEOUT 超时
 * @return ESP_FAIL 发送失败
 */
esp_err_t espnow_send_command(const uint8_t *mac, const espnow_data_t *data, bool wait_ack, int timeout_ms);

/**
 * @brief 广播命令到所有从设备
 * @param[in] data 数据包
 * @return ESP_OK 发送成功
 * @return ESP_FAIL 发送失败
 */
esp_err_t espnow_broadcast_command(const espnow_data_t *data);

/**
 * @brief 检查从设备是否在线
 * @param[in] index 设备索引
 * @return true 在线
 * @return false 离线
 */
bool espnow_is_slave_online(int index);

/**
 * @brief 反初始化 ESP-NOW
 */
void espnow_deinit(void);

#ifdef __cplusplus
}
#endif

#endif // WIFI_USER_H
