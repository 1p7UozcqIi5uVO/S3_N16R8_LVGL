#include <stdio.h>
#include <string.h>
#include "NOW_User.h"
#include "esp_log.h"
#include "esp_wifi.h"
#include "esp_netif.h"
#include "esp_event.h"
#include "esp_crc.h"
#include "freertos/FreeRTOS.h"
#include "freertos/semphr.h"
#include "freertos/task.h"
#include "esp_timer.h"
#include "esp_mac.h"
#include "esp_system.h"

#define TAG "NOW_User"

// ==================== 全局变量 ====================
static bool s_now_initialized = false;
static now_mode_t s_now_mode;
static bool s_wifi_initialized_flag = false;
static SemaphoreHandle_t s_device_mutex = NULL;
static now_frame_handler_t s_handlers[8] = {NULL}; // 按设备类型索引 (dev_type-1)

// 设备列表
static now_device_t s_devices[NOW_MAX_DEVICES];
static int s_device_count = 0;

// ==================== 心跳功能全局变量 ====================
static SemaphoreHandle_t s_heartbeat_sem = NULL;
static volatile bool s_heartbeat_received = false;
static volatile int8_t s_heartbeat_rssi = 0;
static now_heartbeat_cb_t s_heartbeat_cb = NULL;
static bool s_auto_heartbeat = false; // Slave端自动响应开关

// ==================== 心跳响应队列 ====================
typedef struct
{
    uint8_t mac[6];
    uint8_t dev_type;
} heartbeat_resp_req_t;

static QueueHandle_t s_heartbeat_queue = NULL;
static TaskHandle_t s_heartbeat_task_handle = NULL;

// ==================== 信道扫描全局变量 ====================
static TaskHandle_t s_channel_scan_task_handle = NULL;
static volatile bool s_channel_found = false; // 是否找到主控设备
static volatile uint8_t s_found_channel = 0;  // 找到的主控信道
static volatile uint8_t s_rx_channel = 0;     // 接收到的数据包所在信道

// ==================== 内部函数声明 ====================
static void now_send_cb(const uint8_t *mac_addr, esp_now_send_status_t status);
static void now_recv_cb(const esp_now_recv_info_t *recv_info, const uint8_t *data, int len);
static esp_err_t now_wifi_base_init(void);
static void now_heartbeat_task(void *pvParameters);
static void now_channel_scan_task(void *pvParameters);

// ==================== CRC16计算 ====================
uint16_t now_protocol_crc16(const uint8_t *data, size_t len)
{
    return esp_crc16_be(~0, data, len);
}

// ==================== WiFi自动检测与初始化 ====================

/**
 * @brief 检查WiFi是否已初始化
 * @return true 已初始化
 * @return false 未初始化
 */
bool now_is_wifi_initialized(void)
{
    // 方法1：检查WiFi是否已启动
    wifi_mode_t mode;
    if (esp_wifi_get_mode(&mode) == ESP_OK)
    {
        if (mode != WIFI_MODE_NULL)
        {
            ESP_LOGI(TAG, "WiFi已初始化, mode=%d", mode);
            s_wifi_initialized_flag = true;
            return true;
        }
    }

    // 方法2：检查netif是否已创建
    esp_netif_t *netif = esp_netif_get_handle_from_ifkey("WIFI_STA_DEF");
    if (netif != NULL)
    {
        ESP_LOGI(TAG, "WiFi netif已创建");
        s_wifi_initialized_flag = true;
        return true;
    }

    s_wifi_initialized_flag = false;
    return false;
}

/**
 * @brief 基础WiFi初始化（支持连接AP或固定信道）
 * @note ESP-NOW必须与对端使用相同信道
 */
static esp_err_t now_wifi_base_init(void)
{
    ESP_LOGI(TAG, "初始化基础WiFi...");

    // 初始化TCP/IP栈（如果未初始化）
    esp_err_t ret = esp_netif_init();
    if (ret != ESP_OK && ret != ESP_ERR_INVALID_STATE)
    {
        ESP_LOGE(TAG, "esp_netif_init失败: %s", esp_err_to_name(ret));
        return ret;
    }

    // 创建事件循环（如果未创建）
    ret = esp_event_loop_create_default();
    if (ret != ESP_OK && ret != ESP_ERR_INVALID_STATE)
    {
        ESP_LOGE(TAG, "esp_event_loop_create_default失败: %s", esp_err_to_name(ret));
        return ret;
    }

    // 创建WiFi station接口
    esp_netif_create_default_wifi_sta();

    // 初始化WiFi
    wifi_init_config_t cfg = WIFI_INIT_CONFIG_DEFAULT();
    ret = esp_wifi_init(&cfg);
    if (ret != ESP_OK)
    {
        ESP_LOGE(TAG, "esp_wifi_init失败: %s", esp_err_to_name(ret));
        return ret;
    }

    // 设置为Station模式
    ret = esp_wifi_set_mode(WIFI_MODE_STA);
    if (ret != ESP_OK)
    {
        ESP_LOGE(TAG, "esp_wifi_set_mode失败: %s", esp_err_to_name(ret));
        return ret;
    }

    // 启动WiFi
    ret = esp_wifi_start();
    if (ret != ESP_OK)
    {
        ESP_LOGE(TAG, "esp_wifi_start失败: %s", esp_err_to_name(ret));
        return ret;
    }

    // 检查WiFi是否已连接AP
    wifi_ap_record_t ap_info;
    ret = esp_wifi_sta_get_ap_info(&ap_info);
    if (ret == ESP_OK)
    {
        // 已连接AP，使用AP的信道
        ESP_LOGI(TAG, "已连接AP，信道: %d", ap_info.primary);
    }
    else
    {
        // 未连接AP，设置固定信道供ESP-NOW使用
        ret = esp_wifi_set_channel(NOW_WIFI_CHANNEL, WIFI_SECOND_CHAN_NONE);
        if (ret != ESP_OK)
        {
            ESP_LOGE(TAG, "esp_wifi_set_channel失败: %s", esp_err_to_name(ret));
            return ret;
        }
        ESP_LOGI(TAG, "未连接AP，WiFi信道已设置为: %d", NOW_WIFI_CHANNEL);
    }

    // 打印当前实际使用的信道
    uint8_t primary_channel = 0, second_channel = 0;
    esp_wifi_get_channel(&primary_channel, &second_channel);
    ESP_LOGI(TAG, "当前WiFi信道: %d (次要: %d)", primary_channel, second_channel);

    s_wifi_initialized_flag = true;
    ESP_LOGI(TAG, "基础WiFi初始化完成");
    return ESP_OK;
}

// ==================== ESP-NOW回调函数 ====================

/**
 * @brief ESP-NOW发送回调
 */
static void now_send_cb(const uint8_t *mac_addr, esp_now_send_status_t status)
{
    if (status != ESP_NOW_SEND_SUCCESS)
    {
        ESP_LOGW(TAG, "发送失败: " MACSTR, MAC2STR(mac_addr));
    }
}

// ==================== 心跳功能实现 ====================

/**
 * @brief 处理心跳请求和响应
 */
static void now_handle_heartbeat(const uint8_t *src_mac, const now_protocol_frame_t *frame, int8_t rssi)
{
    if (frame->command == NOW_CMD_HEARTBEAT_REQ)
    {
        // 收到心跳请求 (Slave端)
        ESP_LOGI(TAG, "收到心跳请求 from " MACSTR, MAC2STR(src_mac));

        // Slave端：锁定当前信道（接收回调中已经设置s_rx_channel）
        if (!s_channel_found && NOW_CHANNEL_SCAN_ENABLE)
        {
            s_channel_found = true;
            s_found_channel = s_rx_channel;
            ESP_LOGI(TAG, "已锁定主控信道: %d", s_rx_channel);
        }

        if (s_auto_heartbeat && s_heartbeat_queue != NULL)
        {
            // 将回复请求放入队列，由任务延迟发送
            heartbeat_resp_req_t req;
            memcpy(req.mac, src_mac, 6);
            req.dev_type = frame->dev_type;

            BaseType_t ret = xQueueSend(s_heartbeat_queue, &req, 0);
            if (ret == pdTRUE)
            {
                ESP_LOGI(TAG, "心跳响应请求已加入队列");
            }
            else
            {
                ESP_LOGW(TAG, "心跳响应队列已满");
            }
        }
    }
    else if (frame->command == NOW_CMD_HEARTBEAT_RESP)
    {
        // 收到心跳响应 (Master端)
        ESP_LOGI(TAG, "收到心跳响应 from " MACSTR ", RSSI=%d", MAC2STR(src_mac), rssi);

        s_heartbeat_received = true;
        s_heartbeat_rssi = rssi;

        // 释放信号量，通知等待的线程
        if (s_heartbeat_sem != NULL)
        {
            xSemaphoreGive(s_heartbeat_sem);
        }

        // 调用用户回调
        if (s_heartbeat_cb != NULL)
        {
            s_heartbeat_cb(src_mac, true, rssi);
        }
    }
}

/**
 * @brief ESP-NOW接收回调
 */
static void now_recv_cb(const esp_now_recv_info_t *recv_info, const uint8_t *data, int len)
{
    const uint8_t *src_mac = recv_info->src_addr;
    int8_t rssi = recv_info->rx_ctrl->rssi;
    uint8_t rx_channel = recv_info->rx_ctrl->channel; // 获取接收信道

    // 保存接收到的信道（供信道扫描任务使用）
    s_rx_channel = rx_channel;

    // 打印接收到的信道（调试用）
    ESP_LOGI(TAG, "收到数据，信道: %d, RSSI: %d", rx_channel, rssi);

    // 自动添加 Peer
    if (!esp_now_is_peer_exist(src_mac))
    {
        esp_now_peer_info_t peer_info = {0};
        memcpy(peer_info.peer_addr, src_mac, 6);
        peer_info.channel = rx_channel; // 使用接收到的信道
        peer_info.ifidx = WIFI_IF_STA;
        peer_info.encrypt = false;

        esp_err_t ret = esp_now_add_peer(&peer_info);
        if (ret == ESP_OK)
        {
            ESP_LOGI(TAG, "收到数据时自动添加Peer: " MACSTR " 信道:%d", MAC2STR(src_mac), rx_channel);
        }
    }

    // 校验最小包长
    if (len < NOW_MIN_PACKET_LEN)
    {
        ESP_LOGW(TAG, "数据长度不足: %d < %d", len, NOW_MIN_PACKET_LEN);
        return;
    }

    // 转换数据格式
    now_protocol_frame_t *frame = (now_protocol_frame_t *)data;

    // 校验协议帧
    if (!now_protocol_verify_frame(frame))
    {
        return;
    }

    ESP_LOGI(TAG, "收到协议帧: dev_type=0x%02X, cmd=0x%02X, MAC=" MACSTR,
             frame->dev_type, frame->command, MAC2STR(src_mac));

    // ========== 处理心跳命令 ==========
    if (frame->command == NOW_CMD_HEARTBEAT_REQ || frame->command == NOW_CMD_HEARTBEAT_RESP)
    {
        now_handle_heartbeat(src_mac, frame, rssi);
        return; // 心跳命令不传递给设备处理器
    }

    // 更新或添加设备信息
    xSemaphoreTake(s_device_mutex, portMAX_DELAY);
    bool found = false;
    for (int i = 0; i < s_device_count; i++)
    {
        if (memcmp(s_devices[i].mac, src_mac, 6) == 0)
        {
            s_devices[i].online = true;
            s_devices[i].last_seen = esp_timer_get_time() / 1000;
            s_devices[i].rssi = rssi;
            s_devices[i].dev_type = frame->dev_type;
            found = true;
            break;
        }
    }

    // 如果是新设备且有空位，添加到列表
    if (!found && s_device_count < NOW_MAX_DEVICES)
    {
        memcpy(s_devices[s_device_count].mac, src_mac, 6);
        s_devices[s_device_count].dev_type = frame->dev_type;
        s_devices[s_device_count].online = true;
        s_devices[s_device_count].last_seen = esp_timer_get_time() / 1000;
        s_devices[s_device_count].rssi = rssi;

        // 设置设备名称
        const char *type_name = "Unknown";
        switch (frame->dev_type)
        {
        case NOW_DEV_TYPE_ARM:
            type_name = "ARM";
            break;
        case NOW_DEV_TYPE_CAR:
            type_name = "CAR";
            break;
        case NOW_DEV_TYPE_SENSOR:
            type_name = "SENSOR";
            break;
        case NOW_DEV_TYPE_LED:
            type_name = "LED";
            break;
        case NOW_DEV_TYPE_CAMERA:
            type_name = "CAMERA";
            break;
        case NOW_DEV_TYPE_CUSTOM:
            type_name = "CUSTOM";
            break;
        }
        snprintf(s_devices[s_device_count].name,
                 sizeof(s_devices[s_device_count].name),
                 "%s_%d", type_name, s_device_count + 1);

        s_device_count++;
        ESP_LOGI(TAG, "发现新设备: %s [" MACSTR "]",
                 s_devices[s_device_count - 1].name, MAC2STR(src_mac));
    }
    xSemaphoreGive(s_device_mutex);

    // 路由到对应的设备驱动处理器
    uint8_t dev_type_idx = frame->dev_type - 1;
    if (dev_type_idx < 8 && s_handlers[dev_type_idx] != NULL)
    {
        s_handlers[dev_type_idx](src_mac, frame);
    }
    else
    {
        ESP_LOGW(TAG, "未注册的设备类型: 0x%02X", frame->dev_type);
    }
}

// ==================== NOW_User公共API ====================

/**
 * @brief 初始化ESP-NOW底层通信
 */
esp_err_t now_init(now_mode_t mode)
{
    if (s_now_initialized)
    {
        ESP_LOGW(TAG, "ESP-NOW已初始化");
        return ESP_OK;
    }

    s_now_mode = mode;

    ESP_LOGI(TAG, "初始化ESP-NOW... mode=%s",
             (mode == NOW_MODE_MASTER) ? "MASTER" : "SLAVE");

    // 自动检测并初始化WiFi（如果需要）
    if (!now_is_wifi_initialized())
    {
        ESP_LOGI(TAG, "WiFi未初始化，自动初始化基础WiFi...");
        esp_err_t ret = now_wifi_base_init();
        if (ret != ESP_OK)
        {
            ESP_LOGE(TAG, "基础WiFi初始化失败");
            return ret;
        }
    }
    else
    {
        // WiFi已初始化，打印当前信道
        uint8_t primary_channel = 0, second_channel = 0;
        wifi_ap_record_t ap_info;
        esp_err_t ret = esp_wifi_sta_get_ap_info(&ap_info);
        if (ret == ESP_OK)
        {
            ESP_LOGI(TAG, "已连接AP，信道: %d", ap_info.primary);
        }
        else
        {
            esp_wifi_get_channel(&primary_channel, &second_channel);
            ESP_LOGI(TAG, "未连接AP，当前信道: %d (次要: %d)", primary_channel, second_channel);
        }
    }

    // 创建互斥锁
    s_device_mutex = xSemaphoreCreateMutex();
    if (s_device_mutex == NULL)
    {
        ESP_LOGE(TAG, "创建互斥锁失败");
        return ESP_FAIL;
    }

    // 初始化设备列表
    memset(s_devices, 0, sizeof(s_devices));
    s_device_count = 0;
    memset(s_handlers, 0, sizeof(s_handlers));

    // 初始化ESP-NOW
    esp_err_t ret = esp_now_init();
    if (ret != ESP_OK)
    {
        ESP_LOGE(TAG, "ESP-NOW初始化失败: %s", esp_err_to_name(ret));
        vSemaphoreDelete(s_device_mutex);
        return ret;
    }

    // 注册回调
    ret = esp_now_register_send_cb(now_send_cb);
    if (ret != ESP_OK)
    {
        ESP_LOGE(TAG, "注册发送回调失败: %s", esp_err_to_name(ret));
        esp_now_deinit();
        vSemaphoreDelete(s_device_mutex);
        return ret;
    }

    ret = esp_now_register_recv_cb(now_recv_cb);
    if (ret != ESP_OK)
    {
        ESP_LOGE(TAG, "注册接收回调失败: %s", esp_err_to_name(ret));
        esp_now_unregister_send_cb();
        esp_now_deinit();
        vSemaphoreDelete(s_device_mutex);
        return ret;
    }

    s_now_initialized = true;
    ESP_LOGI(TAG, "ESP-NOW初始化成功");

    // Slave模式：启动信道扫描任务
    if (mode == NOW_MODE_SLAVE && NOW_CHANNEL_SCAN_ENABLE)
    {
        s_channel_found = false;
        s_found_channel = 0;
        xTaskCreate(now_channel_scan_task, "channel_scan", 1024 * 5, NULL, 4, &s_channel_scan_task_handle);
        ESP_LOGI(TAG, "信道扫描任务已启动");
    }

    return ESP_OK;
}

/**
 * @brief 注册设备类型接收回调
 */
esp_err_t now_register_frame_handler(uint8_t dev_type, now_frame_handler_t handler)
{
    if (dev_type == 0 || dev_type > 8)
    {
        ESP_LOGE(TAG, "无效的设备类型: 0x%02X", dev_type);
        return ESP_ERR_INVALID_ARG;
    }

    uint8_t idx = dev_type - 1;
    s_handlers[idx] = handler;

    ESP_LOGI(TAG, "注册设备处理器: dev_type=0x%02X", dev_type);
    return ESP_OK;
}

/**
 * @brief 发送协议帧
 */
esp_err_t now_send_frame(const uint8_t *mac, const now_protocol_frame_t *frame)
{
    if (!s_now_initialized || frame == NULL || mac == NULL)
    {
        ESP_LOGE(TAG, "ESP-NOW未初始化或参数为空");
        return ESP_ERR_INVALID_STATE;
    }

    // 校验协议帧
    if (!now_protocol_verify_frame(frame))
    {
        ESP_LOGE(TAG, "协议帧校验失败");
        return ESP_ERR_INVALID_ARG;
    }

    // 自动添加 Peer（如果不存在）
    if (!esp_now_is_peer_exist(mac))
    {
        esp_now_peer_info_t peer_info = {0};
        memcpy(peer_info.peer_addr, mac, 6);
        peer_info.channel = 0; // 0 = 使用当前WiFi信道（自动适配连接AP或固定信道）
        peer_info.ifidx = WIFI_IF_STA;
        peer_info.encrypt = false; // 不加密

        esp_err_t ret = esp_now_add_peer(&peer_info);
        if (ret != ESP_OK)
        {
            ESP_LOGE(TAG, "添加Peer失败: " MACSTR " -> %s", MAC2STR(mac), esp_err_to_name(ret));
            return ret;
        }
        ESP_LOGI(TAG, "已添加Peer: " MACSTR, MAC2STR(mac));
    }

    // 获取实际帧长度
    uint16_t frame_len = now_protocol_get_frame_len(frame);

    // 打印发送数据（前20字节）
    ESP_LOGI(TAG, "发送数据 to " MACSTR " len=%d, footer=0x%04X", MAC2STR(mac), frame_len, frame->frame_footer);
    printf("发送原始数据: ");
    for (int i = 0; i < frame_len && i < 20; i++)
    {
        printf("%02X ", ((uint8_t *)frame)[i]);
    }
    printf("\n");

    // 发送数据
    esp_err_t ret = esp_now_send(mac, (const uint8_t *)frame, frame_len);
    if (ret != ESP_OK)
    {
        ESP_LOGE(TAG, "发送失败: %s", esp_err_to_name(ret));
    }

    return ret;
}

/**
 * @brief 获取设备列表
 */
int now_get_devices(now_device_t *devices, int max_count)
{
    if (!s_now_initialized || devices == NULL)
    {
        return -1;
    }

    xSemaphoreTake(s_device_mutex, portMAX_DELAY);
    int count = (s_device_count < max_count) ? s_device_count : max_count;
    if (count > 0)
    {
        memcpy(devices, s_devices, count * sizeof(now_device_t));
    }
    xSemaphoreGive(s_device_mutex);

    return count;
}

/**
 * @brief 根据设备类型获取设备MAC
 */
esp_err_t now_get_device_mac(uint8_t dev_type, int index, uint8_t *mac)
{
    if (!s_now_initialized || mac == NULL)
    {
        return ESP_ERR_INVALID_STATE;
    }

    xSemaphoreTake(s_device_mutex, portMAX_DELAY);
    int found_count = 0;
    esp_err_t ret = ESP_FAIL;

    for (int i = 0; i < s_device_count; i++)
    {
        if (s_devices[i].dev_type == dev_type)
        {
            if (found_count == index)
            {
                memcpy(mac, s_devices[i].mac, 6);
                ret = ESP_OK;
                break;
            }
            found_count++;
        }
    }
    xSemaphoreGive(s_device_mutex);

    return ret;
}

/**
 * @brief 反初始化ESP-NOW
 */
void now_deinit(void)
{
    if (!s_now_initialized)
    {
        return;
    }

    esp_now_unregister_recv_cb();
    esp_now_unregister_send_cb();
    esp_now_deinit();

    if (s_device_mutex != NULL)
    {
        vSemaphoreDelete(s_device_mutex);
        s_device_mutex = NULL;
    }

    s_now_initialized = false;
    ESP_LOGI(TAG, "ESP-NOW已反初始化");
}

/**
 * @brief 获取本机MAC地址
 */
esp_err_t now_get_local_mac(uint8_t *mac)
{
    if (mac == NULL)
    {
        return ESP_ERR_INVALID_ARG;
    }

    esp_err_t ret = esp_read_mac(mac, ESP_MAC_WIFI_STA);
    if (ret == ESP_OK)
    {
        ESP_LOGI(TAG, "本机MAC地址: " MACSTR, MAC2STR(mac));
    }
    else
    {
        ESP_LOGE(TAG, "获取本机MAC失败: %s", esp_err_to_name(ret));
    }

    return ret;
}

// ==================== 心跳/在线确认API ====================

/**
 * @brief 发送心跳请求
 */
esp_err_t now_send_heartbeat(const uint8_t *mac, uint32_t timeout_ms, int8_t *rssi)
{
    if (!s_now_initialized || mac == NULL)
    {
        return ESP_ERR_INVALID_STATE;
    }

    // 创建信号量（首次调用时）
    if (s_heartbeat_sem == NULL)
    {
        s_heartbeat_sem = xSemaphoreCreateBinary();
        if (s_heartbeat_sem == NULL)
        {
            return ESP_FAIL;
        }
    }

    // 重置状态
    s_heartbeat_received = false;
    s_heartbeat_rssi = 0;

    // 构建心跳请求帧
    now_protocol_frame_t frame;
    uint8_t req_data = 0x00; // 请求数据

    esp_err_t ret = now_protocol_build_frame(&frame,
                                             NOW_DEV_TYPE_CUSTOM, // 使用通用类型
                                             NOW_CMD_HEARTBEAT_REQ,
                                             NOW_DIR_REQ,
                                             false,
                                             &req_data,
                                             1);
    if (ret != ESP_OK)
    {
        return ret;
    }

    // 发送请求
    ret = now_send_frame(mac, &frame);
    if (ret != ESP_OK)
    {
        return ret;
    }

    ESP_LOGI(TAG, "发送心跳请求 to " MACSTR ", 等待 %ld ms", MAC2STR(mac), timeout_ms);

    // 等待响应
    if (xSemaphoreTake(s_heartbeat_sem, pdMS_TO_TICKS(timeout_ms)) == pdTRUE)
    {
        // 收到响应
        if (rssi != NULL)
        {
            *rssi = s_heartbeat_rssi;
        }
        return ESP_OK;
    }
    else
    {
        // 超时
        ESP_LOGW(TAG, "心跳请求超时");
        if (s_heartbeat_cb != NULL)
        {
            s_heartbeat_cb(mac, false, 0);
        }
        return ESP_ERR_TIMEOUT;
    }
}

/**
 * @brief 注册心跳回调
 */
void now_register_heartbeat_cb(now_heartbeat_cb_t callback)
{
    s_heartbeat_cb = callback;
}

/**
 * @brief 心跳响应任务 - 延迟发送心跳响应
 */
static void now_heartbeat_task(void *pvParameters)
{
    ESP_LOGI(TAG, "心跳响应任务启动");

    heartbeat_resp_req_t req;
    while (1)
    {
        // 等待队列中的回复请求
        if (xQueueReceive(s_heartbeat_queue, &req, portMAX_DELAY) == pdTRUE)
        {
            // 延迟一小段时间，确保接收回调完成
            vTaskDelay(pdMS_TO_TICKS(10));

            // 构建并发送心跳响应
            now_protocol_frame_t resp_frame;
            uint8_t resp_data = 0x01; // 在线状态

            esp_err_t ret = now_protocol_build_frame(&resp_frame,
                                                     req.dev_type,
                                                     NOW_CMD_HEARTBEAT_RESP,
                                                     NOW_DIR_RESP,
                                                     false,
                                                     &resp_data,
                                                     1);
            if (ret == ESP_OK)
            {
                ret = now_send_frame(req.mac, &resp_frame);
                if (ret == ESP_OK)
                {
                    ESP_LOGI(TAG, "已回复心跳响应 to " MACSTR, MAC2STR(req.mac));
                }
                else
                {
                    ESP_LOGW(TAG, "回复心跳响应失败 to " MACSTR, MAC2STR(req.mac));
                }
            }
        }
    }
}

/**
 * @brief 信道扫描任务 - Slave端自动扫描并锁定主控信道
 * @note 第一次心跳连接后永久锁定信道，不进行超时重新扫描
 */
static void now_channel_scan_task(void *pvParameters)
{
    ESP_LOGI(TAG, "信道扫描任务已启动");

    // 扫描信道列表（所有可能的信道1-14）
    uint8_t scan_channels[] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14};
    int num_channels = sizeof(scan_channels) / sizeof(scan_channels[0]);
    int current_idx = 0;

    while (1)
    {
        if (s_channel_found)
        {
            // 已找到主控信道，永久锁定在该信道
            ESP_LOGI(TAG, "信道已锁定: %d，不再扫描", s_found_channel);
            vTaskDelay(pdMS_TO_TICKS(60000)); // 每分钟打印一次日志
            continue;
        }

        // 切换到下一个信道
        uint8_t target_channel = scan_channels[current_idx];
        esp_err_t ret = esp_wifi_set_channel(target_channel, WIFI_SECOND_CHAN_NONE);
        if (ret == ESP_OK)
        {
            ESP_LOGI(TAG, "切换到信道 %d，等待主控设备...", target_channel);
        }

        // 在当前信道等待一段时间
        vTaskDelay(pdMS_TO_TICKS(NOW_CHANNEL_SCAN_INTERVAL_MS));

        // 检查是否已锁定信道
        if (s_channel_found)
        {
            ESP_LOGI(TAG, "已锁定主控信道: %d (永久锁定)", s_found_channel);
        }
        else
        {
            // 切换到下一个信道
            current_idx = (current_idx + 1) % num_channels;
        }
    }
}

/**
 * @brief 启用自动心跳响应
 */
void now_enable_auto_heartbeat(bool enable)
{
    s_auto_heartbeat = enable;
    ESP_LOGI(TAG, "自动心跳响应: %s", enable ? "启用" : "禁用");

    // 首次启用时，创建队列和任务
    if (enable && s_heartbeat_queue == NULL)
    {
        s_heartbeat_queue = xQueueCreate(10, sizeof(heartbeat_resp_req_t));
        if (s_heartbeat_queue == NULL)
        {
            ESP_LOGE(TAG, "创建心跳队列失败");
            return;
        }

        BaseType_t ret = xTaskCreate(now_heartbeat_task, "heartbeat_task", 4096, NULL, 5, &s_heartbeat_task_handle);
        if (ret != pdPASS)
        {
            ESP_LOGE(TAG, "创建心跳任务失败");
            vQueueDelete(s_heartbeat_queue);
            s_heartbeat_queue = NULL;
        }
        else
        {
            ESP_LOGI(TAG, "心跳响应任务已创建");
        }
    }
}

// ==================== 协议工具函数 ====================

/**
 * @brief 构造协议帧
 */
esp_err_t now_protocol_build_frame(now_protocol_frame_t *frame,
                                   uint8_t dev_type,
                                   uint8_t command,
                                   now_direction_t direction,
                                   bool need_ack,
                                   const uint8_t *data,
                                   uint8_t data_len)
{
    if (frame == NULL)
    {
        ESP_LOGE(TAG, "frame指针为空");
        return ESP_ERR_INVALID_ARG;
    }

    if (data_len > NOW_MAX_DATA_LEN)
    {
        ESP_LOGE(TAG, "数据长度超限: %d > %d", data_len, NOW_MAX_DATA_LEN);
        return ESP_ERR_INVALID_ARG;
    }

    // 清空结构体
    memset(frame, 0, sizeof(now_protocol_frame_t));

    // =========== 帧头 ===========
    frame->frame_header = NOW_FRAME_HEADER;

    // =========== 基本信息 ===========
    frame->protocol_version = NOW_PROTOCOL_VERSION;
    frame->dev_type = dev_type;
    frame->command = command;
    frame->direction = direction;
    frame->need_ack = need_ack;
    frame->reserved = 0;

    // =========== 数据域 ===========
    frame->data_len = data_len;
    if (data_len > 0 && data != NULL)
    {
        memcpy(frame->data, data, data_len);
    }

    // =========== CRC校验 ===========
    // 计算从frame_header到data_len的CRC
    uint16_t calc_crc = now_protocol_crc16((uint8_t *)frame,
                                           sizeof(uint16_t) +    // frame_header
                                               sizeof(uint8_t) + // protocol_version
                                               sizeof(uint8_t) + // dev_type
                                               sizeof(uint8_t) + // command
                                               sizeof(uint8_t) + // direction+need_ack+reserved
                                               sizeof(uint8_t)); // data_len
    frame->frame_crc = calc_crc;

    // =========== 帧尾 ===========
    frame->frame_footer = NOW_FRAME_FOOTER;

    ESP_LOGI(TAG, "构建帧: header=0x%04X, footer=0x%04X, crc=0x%04X",
             frame->frame_header, frame->frame_footer, frame->frame_crc);

    return ESP_OK;
}

/**
 * @brief 校验协议帧
 */
bool now_protocol_verify_frame(const now_protocol_frame_t *frame)
{
    if (frame == NULL)
    {
        ESP_LOGE(TAG, "frame指针为空");
        return false;
    }

    // 校验帧头
    if (frame->frame_header != NOW_FRAME_HEADER)
    {
        ESP_LOGW(TAG, "帧头校验失败: 0x%04X", frame->frame_header);
        return false;
    }

    // 校验帧尾
    if (frame->frame_footer != NOW_FRAME_FOOTER)
    {
        ESP_LOGW(TAG, "帧尾校验失败: 0x%04X", frame->frame_footer);
        return false;
    }

    // 校验协议版本
    if (frame->protocol_version != NOW_PROTOCOL_VERSION)
    {
        ESP_LOGW(TAG, "协议版本不匹配: 0x%02X", frame->protocol_version);
        return false;
    }

    // 校验数据长度
    if (frame->data_len > NOW_MAX_DATA_LEN)
    {
        ESP_LOGW(TAG, "数据长度超限: %d", frame->data_len);
        return false;
    }

    // 校验CRC
    uint16_t calc_crc = now_protocol_crc16((uint8_t *)frame,
                                           sizeof(uint16_t) +    // frame_header
                                               sizeof(uint8_t) + // protocol_version
                                               sizeof(uint8_t) + // dev_type
                                               sizeof(uint8_t) + // command
                                               sizeof(uint8_t) + // direction+need_ack+reserved
                                               sizeof(uint8_t)); // data_len
    if (calc_crc != frame->frame_crc)
    {
        ESP_LOGW(TAG, "CRC校验失败: calc=0x%04X, recv=0x%04X", calc_crc, frame->frame_crc);
        return false;
    }

    return true;
}

/**
 * @brief 获取协议帧实际长度
 */
uint16_t now_protocol_get_frame_len(const now_protocol_frame_t *frame)
{
    if (frame == NULL)
    {
        return 0;
    }

    // 固定部分长度
    uint16_t fixed_len = sizeof(uint16_t) + // frame_header
                         sizeof(uint8_t) +  // protocol_version
                         sizeof(uint8_t) +  // dev_type
                         sizeof(uint8_t) +  // command
                         sizeof(uint8_t) +  // direction+need_ack+reserved
                         sizeof(uint8_t) +  // data_len
                         sizeof(uint16_t) + // frame_crc
                         sizeof(uint16_t);  // frame_footer

    // 加上数据长度
    return fixed_len + frame->data_len;
}

/**
 * @brief 打印协议帧信息 (调试用)
 */
void now_protocol_print_frame(const now_protocol_frame_t *frame)
{
    if (frame == NULL)
    {
        return;
    }

    const char *dev_name = "UNKNOWN";
    switch (frame->dev_type)
    {
    case NOW_DEV_TYPE_ARM:
        dev_name = "ARM";
        break;
    case NOW_DEV_TYPE_CAR:
        dev_name = "CAR";
        break;
    case NOW_DEV_TYPE_SENSOR:
        dev_name = "SENSOR";
        break;
    case NOW_DEV_TYPE_LED:
        dev_name = "LED";
        break;
    case NOW_DEV_TYPE_CAMERA:
        dev_name = "CAMERA";
        break;
    case NOW_DEV_TYPE_CUSTOM:
        dev_name = "CUSTOM";
        break;
    }

    ESP_LOGI(TAG, "========== 协议帧 ==========");
    ESP_LOGI(TAG, "帧头: 0x%04X", frame->frame_header);
    ESP_LOGI(TAG, "协议版本: 0x%02X", frame->protocol_version);
    ESP_LOGI(TAG, "设备类型: 0x%02X (%s)", frame->dev_type, dev_name);
    ESP_LOGI(TAG, "命令: 0x%02X", frame->command);
    ESP_LOGI(TAG, "方向: %s", frame->direction ? "RESP" : "REQ");
    ESP_LOGI(TAG, "需要应答: %s", frame->need_ack ? "是" : "否");
    ESP_LOGI(TAG, "数据长度: %d", frame->data_len);

    if (frame->data_len > 0)
    {
        ESP_LOGI(TAG, "数据内容:");
        for (int i = 0; i < frame->data_len && i < 32; i++)
        {
            printf("%02X ", frame->data[i]);
            if ((i + 1) % 16 == 0)
            {
                printf("\n                ");
            }
        }
        if (frame->data_len > 32)
        {
            printf("...");
        }
        printf("\n");
    }

    ESP_LOGI(TAG, "CRC16: 0x%04X", frame->frame_crc);
    ESP_LOGI(TAG, "帧尾: 0x%04X", frame->frame_footer);
    ESP_LOGI(TAG, "帧总长度: %d 字节", now_protocol_get_frame_len(frame));
    ESP_LOGI(TAG, "========================");
}
