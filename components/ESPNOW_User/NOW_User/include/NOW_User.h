#ifndef NOW_USER_H
#define NOW_USER_H

#include <stdint.h>
#include <stdbool.h>
#include "esp_err.h"
#include "esp_now.h"
#include "esp_mac.h"

#include "ARM_Driver.h"

#ifdef __cplusplus
extern "C"
{
#endif
    // 主控MAC
    // 94:a9:90:28:5a:c4
    // 定义主控设备的 MAC 地址
    static const uint8_t NOW_MAC_ADDR[6] = {0x12, 0x34, 0x56, 0x78, 0x9A, 0xBC};
// ==================== 协议配置参数 ====================
#define NOW_MAX_DEVICES 5
#define NOW_TIMEOUT_MS 1000
#define NOW_WIFI_SSID ""                  // 可选：用于ESP-NOW的WiFi SSID
#define NOW_WIFI_PASSWORD ""              // 可选：用于ESP-NOW的WiFi密码
#define NOW_WIFI_CHANNEL 5                // ESP-NOW固定信道 (1-14，建议使用1/6/11)
#define NOW_CHANNEL_SCAN_ENABLE false     // Slave端是否启用信道扫描
#define NOW_CHANNEL_SCAN_INTERVAL_MS 5000 // 信道扫描间隔(ms)
#define NOW_CHANNEL_LOCK_TIMEOUT_MS 60000 // 信道锁定超时时间(ms)，超时后重新扫描

// ==================== 协议版本 ====================
#define NOW_PROTOCOL_VERSION 0x01

// ==================== 帧头帧尾定义 ====================
#define NOW_FRAME_HEADER 0xAA55
#define NOW_FRAME_FOOTER 0x55AA

// ==================== 协议参数 ====================
#define NOW_MAX_DATA_LEN 200  // 最大数据长度
#define NOW_MIN_PACKET_LEN 12 // 最小包长: 帧头(2)+版本(1)+设备类型(1)+命令(1)+flags(1)+长度(1)+数据(0)+CRC(2)+帧尾(2)

    // ==================== 设备类型定义 ====================
    typedef enum
    {
        NOW_DEV_TYPE_ARM = 0x01,    // 机械臂
        NOW_DEV_TYPE_CAR = 0x02,    // 小车
        NOW_DEV_TYPE_SENSOR = 0x03, // 传感器
        NOW_DEV_TYPE_LED = 0x04,    // LED灯
        NOW_DEV_TYPE_CAMERA = 0x05, // 摄像头
        NOW_DEV_TYPE_CUSTOM = 0xFF, // 自定义设备
    } now_dev_type_t;

    // ==================== 通信方向 ====================
    typedef enum
    {
        NOW_DIR_REQ = 0,  // 请求 (Master -> Slave)
        NOW_DIR_RESP = 1, // 响应 (Slave -> Master)
    } now_direction_t;

    // ==================== 工作模式定义 ====================
    typedef enum
    {
        NOW_MODE_MASTER = 0, // 主控模式：发送控制命令
        NOW_MODE_SLAVE = 1,  // 从设备模式：接收并执行命令
    } now_mode_t;

    // ==================== 协议帧格式 ====================
    typedef struct __attribute__((packed))
    {
        // =========== 帧头 ===========
        uint16_t frame_header; // 帧头: 0xAA55 (固定)

        // =========== 基本信息 ===========
        uint8_t protocol_version; // 协议版本: 0x01
        uint8_t dev_type;         // 设备类型 (now_dev_type_t)
        uint8_t command;          // 命令字节
        uint8_t direction : 1;    // 通信方向: 0=请求, 1=响应
        uint8_t need_ack : 1;     // 是否需要应答: 0=不需要, 1=需要
        uint8_t reserved : 6;     // 保留位

        // =========== 数据域 ===========
        uint8_t data_len; // 数据长度 (0-200)

        // =========== 校验 ===========
        uint16_t frame_crc; // CRC16校验 (帧头到data_len，不含data)

        // =========== 帧尾 ===========
        uint16_t frame_footer; // 帧尾: 0x55AA (固定)

        // =========== 数据载荷 ===========
        uint8_t data[NOW_MAX_DATA_LEN]; // 数据载荷（放在最后）
    } now_protocol_frame_t;

    // ==================== 设备信息 ====================
    typedef struct
    {
        uint8_t mac[6];     // MAC地址
        uint8_t dev_type;   // 设备类型
        bool online;        // 在线状态
        int8_t rssi;        // 信号强度
        uint32_t last_seen; // 最后通信时间(ms)
        char name[32];      // 设备名称
    } now_device_t;

// ==================== 心跳/在线确认命令 ====================
#define NOW_CMD_HEARTBEAT_REQ 0xF0  // 心跳请求 (Master -> Slave)
#define NOW_CMD_HEARTBEAT_RESP 0xF1 // 心跳响应 (Slave -> Master)

    // ==================== 心跳回调函数类型 ====================
    /**
     * @brief 心跳响应回调函数类型
     * @param[in] mac 响应设备的MAC地址
     * @param[in] online true=在线, false=超时
     * @param[in] rssi 信号强度 (仅在online=true时有效)
     */
    typedef void (*now_heartbeat_cb_t)(const uint8_t *mac, bool online, int8_t rssi);

    // ==================== 回调函数类型 ====================
    /**
     * @brief 协议帧接收回调函数类型
     * @param[in] src_mac 源MAC地址
     * @param[in] frame 接收到的协议帧
     */
    typedef void (*now_frame_handler_t)(const uint8_t *src_mac, const now_protocol_frame_t *frame);

    // ==================== NOW_User核心API ====================

    /**
     * @brief 初始化ESP-NOW底层通信
     * @param[in] mode 工作模式 (MASTER/SLAVE)
     * @note 自动检测并初始化WiFi（如果需要）
     * @return ESP_OK 成功
     * @return ESP_FAIL 失败
     */
    esp_err_t now_init(now_mode_t mode);

    /**
     * @brief 注册设备类型接收回调
     * @param[in] dev_type 设备类型
     * @param[in] handler 回调函数
     * @return ESP_OK 成功
     * @return ESP_FAIL 失败
     */
    esp_err_t now_register_frame_handler(uint8_t dev_type, now_frame_handler_t handler);

    /**
     * @brief 发送协议帧
     * @param[in] mac 目标设备MAC地址 (NULL表示广播)
     * @param[in] frame 协议帧
     * @return ESP_OK 成功
     * @return ESP_FAIL 失败
     */
    esp_err_t now_send_frame(const uint8_t *mac, const now_protocol_frame_t *frame);

    /**
     * @brief 获取设备列表
     * @param[out] devices 设备数组
     * @param[in] max_count 数组最大容量
     * @return 实际设备数量
     */
    int now_get_devices(now_device_t *devices, int max_count);

    /**
     * @brief 根据设备类型获取设备MAC
     * @param[in] dev_type 设备类型
     * @param[in] index 索引（同一类型可能有多个设备）
     * @param[out] mac 输出MAC地址
     * @return ESP_OK 找到设备
     * @return ESP_FAIL 未找到
     */
    esp_err_t now_get_device_mac(uint8_t dev_type, int index, uint8_t *mac);

    /**
     * @brief 检查WiFi是否已初始化
     * @return true 已初始化
     * @return false 未初始化
     */
    bool now_is_wifi_initialized(void);

    /**
     * @brief 获取本机MAC地址
     * @param[out] mac 输出本机MAC地址 (6字节)
     * @return ESP_OK 成功
     * @return ESP_FAIL 失败
     */
    esp_err_t now_get_local_mac(uint8_t *mac);

    /**
     * @brief 反初始化ESP-NOW
     */
    void now_deinit(void);

    // ==================== 心跳/在线确认API ====================

    /**
     * @brief 发送心跳请求，确认设备是否在线
     * @param[in] mac 目标设备MAC地址
     * @param[in] timeout_ms 等待响应的超时时间(毫秒)
     * @param[out] rssi 输出信号强度 (可为NULL)
     * @return ESP_OK 设备在线
     * @return ESP_ERR_TIMEOUT 设备无响应
     * @return 其他 发送失败
     *
     * @note 阻塞函数，会等待响应或超时
     * @example
     *      int8_t rssi;
     *      esp_err_t ret = now_send_heartbeat(arm_mac, 500, &rssi);
     *      if (ret == ESP_OK) {
     *          ESP_LOGI("MAIN", "机械臂在线，信号强度: %d dBm", rssi);
     *      } else {
     *          ESP_LOGW("MAIN", "机械臂离线");
     *      }
     */
    esp_err_t now_send_heartbeat(const uint8_t *mac, uint32_t timeout_ms, int8_t *rssi);

    /**
     * @brief 注册心跳响应回调 (Master端使用)
     * @param[in] callback 回调函数，收到心跳响应时调用
     * @note 如果不注册回调，now_send_heartbeat 也能正常工作，只是无法异步接收
     */
    void now_register_heartbeat_cb(now_heartbeat_cb_t callback);

    /**
     * @brief 启用自动心跳响应 (Slave端使用)
     * @param[in] enable true=启用自动响应, false=禁用
     * @note Slave端调用此函数后，收到心跳请求会自动回复
     */
    void now_enable_auto_heartbeat(bool enable);

    // ==================== 协议工具函数 ====================

    /**
     * @brief 计算CRC16校验
     * @param data 数据指针
     * @param len 数据长度
     * @return CRC16值
     */
    uint16_t now_protocol_crc16(const uint8_t *data, size_t len);

    /**
     * @brief 构造协议帧
     * @param frame 输出的协议帧
     * @param dev_type 设备类型
     * @param command 命令
     * @param direction 通信方向
     * @param need_ack 是否需要应答
     * @param data 数据载荷
     * @param data_len 数据长度
     * @return ESP_OK 成功
     */
    esp_err_t now_protocol_build_frame(now_protocol_frame_t *frame,
                                       uint8_t dev_type,
                                       uint8_t command,
                                       now_direction_t direction,
                                       bool need_ack,
                                       const uint8_t *data,
                                       uint8_t data_len);

    /**
     * @brief 校验协议帧
     * @param frame 协议帧
     * @return true 校验通过
     * @return false 校验失败
     */
    bool now_protocol_verify_frame(const now_protocol_frame_t *frame);

    /**
     * @brief 获取协议帧实际长度
     * @param frame 协议帧
     * @return 协议帧总长度 (包含数据域)
     */
    uint16_t now_protocol_get_frame_len(const now_protocol_frame_t *frame);

    /**
     * @brief 打印协议帧信息 (调试用)
     * @param frame 协议帧
     */
    void now_protocol_print_frame(const now_protocol_frame_t *frame);

#ifdef __cplusplus
}
#endif

#endif // NOW_USER_H
