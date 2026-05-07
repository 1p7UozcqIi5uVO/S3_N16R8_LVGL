#include <stdio.h>
#include <string.h>
#include "WIFI_User.h"
#include "esp_system.h"
#include "esp_log.h"
#include "esp_wifi.h"
#include "esp_event.h"
#include "esp_sntp.h"
#include "esp_now.h"
#include "nvs_flash.h"
#include "freertos/FreeRTOS.h"
#include "freertos/event_groups.h"
#include "freertos/queue.h"
#include "freertos/semphr.h"
#include "esp_timer.h"
#include "esp_rom_sys.h"
#include "esp_crc.h"
#include "lwip/err.h"
#include "lwip/sys.h"
#include <time.h>
#include <sys/time.h>
#include "esp_mac.h"
#define TAG "WIFI_SNTP"

// WiFi 配置列表（请在这里添加你的 WiFi 信息）
typedef struct
{
    const char *ssid;
    const char *password;
} wifi_cred_t;

static const wifi_cred_t s_wifi_list[] = {
    {"OY-WiFi_2.4G", "poiuytrewq"},
    {"88888888", "0987654321"},

};

#define WIFI_LIST_COUNT (sizeof(s_wifi_list) / sizeof(s_wifi_list[0]))

// 事件组位定义
#define WIFI_CONNECTED_BIT BIT0
#define WIFI_FAIL_BIT BIT1
#define SNTP_SYNCED_BIT BIT2

// 全局事件组
static EventGroupHandle_t s_wifi_event_group;

// 重试次数
static int s_retry_num = 0;
#define MAX_RETRY 5

// 当前尝试的 WiFi 索引
static int s_current_wifi_index = 0;

// WiFi 事件处理
static void event_handler(void *arg, esp_event_base_t event_base,
                          int32_t event_id, void *event_data)
{
    if (event_base == WIFI_EVENT && event_id == WIFI_EVENT_STA_START)
    {
        esp_wifi_connect();
    }
    else if (event_base == WIFI_EVENT && event_id == WIFI_EVENT_STA_DISCONNECTED)
    {
        if (s_retry_num < MAX_RETRY)
        {
            esp_wifi_connect();
            s_retry_num++;
            ESP_LOGI(TAG, "重连 WiFi (%d/%d)", s_retry_num, MAX_RETRY);
        }
        else
        {
            // 当前 WiFi 重试失败，切换到下一个 WiFi
            s_retry_num = 0;
            s_current_wifi_index = (s_current_wifi_index + 1) % WIFI_LIST_COUNT;

            // 配置新的 WiFi
            wifi_config_t wifi_config = {0};
            strncpy((char *)wifi_config.sta.ssid, s_wifi_list[s_current_wifi_index].ssid, sizeof(wifi_config.sta.ssid) - 1);
            strncpy((char *)wifi_config.sta.password, s_wifi_list[s_current_wifi_index].password, sizeof(wifi_config.sta.password) - 1);
            wifi_config.sta.threshold.authmode = WIFI_AUTH_WPA2_PSK;

            esp_err_t ret = esp_wifi_set_config(WIFI_IF_STA, &wifi_config);
            if (ret == ESP_OK)
            {
                ESP_LOGI(TAG, "切换到 WiFi: %s (%d/%d)", s_wifi_list[s_current_wifi_index].ssid, s_current_wifi_index + 1, WIFI_LIST_COUNT);
                esp_wifi_connect();
            }
            else
            {
                ESP_LOGE(TAG, "配置 WiFi 失败，继续重试");
                xEventGroupSetBits(s_wifi_event_group, WIFI_FAIL_BIT);
            }
        }
    }
    else if (event_base == IP_EVENT && event_id == IP_EVENT_STA_GOT_IP)
    {
        ip_event_got_ip_t *event = (ip_event_got_ip_t *)event_data;
        ESP_LOGI(TAG, "WiFi 已连接，IP: " IPSTR, IP2STR(&event->ip_info.ip));
        s_retry_num = 0;
        xEventGroupSetBits(s_wifi_event_group, WIFI_CONNECTED_BIT);
    }
}

// SNTP 时间同步回调
static void time_sync_notification_cb(struct timeval *tv)
{
    ESP_LOGI(TAG, "时间同步成功");
    xEventGroupSetBits(s_wifi_event_group, SNTP_SYNCED_BIT);
}

// 初始化 WiFi（内部函数）
static esp_err_t wifi_init(void)
{
    // 初始化 NVS
    esp_err_t ret = nvs_flash_init();
    if (ret == ESP_ERR_NVS_NO_FREE_PAGES || ret == ESP_ERR_NVS_NEW_VERSION_FOUND)
    {
        ESP_ERROR_CHECK(nvs_flash_erase());
        ret = nvs_flash_init();
    }
    ESP_ERROR_CHECK(ret);

    // 创建事件组
    s_wifi_event_group = xEventGroupCreate();

    // 初始化 TCP/IP 栈
    ESP_ERROR_CHECK(esp_netif_init());
    ESP_ERROR_CHECK(esp_event_loop_create_default());

    // 创建 WiFi station 接口
    esp_netif_create_default_wifi_sta();

    // 初始化 WiFi
    wifi_init_config_t cfg = WIFI_INIT_CONFIG_DEFAULT();
    ESP_ERROR_CHECK(esp_wifi_init(&cfg));

    // 注册事件处理
    ESP_ERROR_CHECK(esp_event_handler_instance_register(WIFI_EVENT,
                                                        ESP_EVENT_ANY_ID,
                                                        &event_handler,
                                                        NULL,
                                                        NULL));
    ESP_ERROR_CHECK(esp_event_handler_instance_register(IP_EVENT,
                                                        IP_EVENT_STA_GOT_IP,
                                                        &event_handler,
                                                        NULL,
                                                        NULL));

    // 配置 WiFi 为 station 模式
    wifi_config_t wifi_config = {
        .sta = {
            .threshold.authmode = WIFI_AUTH_WPA2_PSK,
        },
    };

    // 使用第一个 WiFi 配置
    strncpy((char *)wifi_config.sta.ssid, s_wifi_list[s_current_wifi_index].ssid, sizeof(wifi_config.sta.ssid) - 1);
    strncpy((char *)wifi_config.sta.password, s_wifi_list[s_current_wifi_index].password, sizeof(wifi_config.sta.password) - 1);

    ESP_ERROR_CHECK(esp_wifi_set_mode(WIFI_MODE_STA));
    ESP_ERROR_CHECK(esp_wifi_set_config(WIFI_IF_STA, &wifi_config));
    ESP_ERROR_CHECK(esp_wifi_start());

    ESP_LOGI(TAG, "WiFi 初始化完成，SSID: %s (%d/%d)", s_wifi_list[s_current_wifi_index].ssid, s_current_wifi_index + 1, WIFI_LIST_COUNT);

    // 等待连接结果
    EventBits_t bits = xEventGroupWaitBits(s_wifi_event_group,
                                           WIFI_CONNECTED_BIT | WIFI_FAIL_BIT,
                                           pdFALSE,
                                           pdFALSE,
                                           pdMS_TO_TICKS(10000)); // 10秒超时

    if (bits & WIFI_CONNECTED_BIT)
    {
        ESP_LOGI(TAG, "WiFi 连接成功");
        return ESP_OK;
    }
    else if (bits & WIFI_FAIL_BIT)
    {
        ESP_LOGE(TAG, "WiFi 连接失败");
        return ESP_FAIL;
    }
    else
    {
        ESP_LOGE(TAG, "WiFi 连接超时");
        return ESP_ERR_TIMEOUT;
    }
}

// 初始化 SNTP（内部函数）
static void init_sntp(void)
{
    ESP_LOGI(TAG, "初始化 SNTP");

    // 设置时区为 UTC+8（中国标准时间）
    setenv("TZ", "CST-8", 1);
    tzset();

    // 设置 SNTP 操作模式
    esp_sntp_setoperatingmode(ESP_SNTP_OPMODE_POLL);

    // 设置 NTP 服务器（使用阿里云 NTP）
    esp_sntp_setservername(0, "ntp.aliyun.com");
    esp_sntp_setservername(1, "cn.ntp.org.cn");

    // 设置时间同步回调
    esp_sntp_set_time_sync_notification_cb(time_sync_notification_cb);

    // 启动 SNTP
    esp_sntp_init();
    ESP_LOGI(TAG, "SNTP 已启动，等待时间同步...");
}

void wifi_sntp_init(void)
{
    esp_err_t ret = wifi_init();
    if (ret == ESP_OK)
    {
        init_sntp();
    }
}

bool get_network_time(int *hour, int *min, int *sec)
{
    if (hour == NULL || min == NULL || sec == NULL)
    {
        return false;
    }

    // 检查时间是否已同步
    if (!is_time_synced())
    {
        ESP_LOGW(TAG, "时间未同步，稍后重试");
        return false;
    }

    // 获取当前时间
    struct tm timeinfo;
    time_t now;
    time(&now);
    localtime_r(&now, &timeinfo);

    *hour = timeinfo.tm_hour;
    *min = timeinfo.tm_min;
    *sec = timeinfo.tm_sec;

    return true;
}

bool is_time_synced(void)
{
    // 检查是否已同步
    return (xEventGroupGetBits(s_wifi_event_group) & SNTP_SYNCED_BIT) != 0;
}

// ==================== ESP-NOW 实现 ====================

// ESP-NOW 全局变量
static bool s_espnow_initialized = false;
static espnow_slave_t s_slaves[ESPNOW_MAX_SLAVES];
static int s_slave_count = 0;
static SemaphoreHandle_t s_slave_mutex = NULL;
static QueueHandle_t s_ack_queue = NULL;
static espnow_recv_callback_t s_user_recv_cb = NULL;

// ACK 消息结构
typedef struct
{
    uint8_t src_mac[6];
    espnow_data_t data;
} espnow_ack_msg_t;

// 时间单位：毫秒

// CRC16 计算
static uint16_t espnow_crc16(const uint8_t *data, size_t len)
{
    return esp_crc16_be(~0, data, len);
}

// ESP-NOW 发送回调
static void espnow_send_cb(const uint8_t *mac_addr, esp_now_send_status_t status)
{
    if (status != ESP_NOW_SEND_SUCCESS)
    {
        ESP_LOGW(TAG, "ESP-NOW send failed: " MACSTR, MAC2STR(mac_addr));
    }
}

// ESP-NOW 接收回调
static void espnow_recv_cb(const esp_now_recv_info_t *recv_info, const uint8_t *data, int len)
{
    const uint8_t *src_mac = recv_info->src_addr;

    ESP_LOGI(TAG, "Received ESP-NOW data: " MACSTR " len=%d", MAC2STR(src_mac), len);

    // 校验数据长度
    if (len < (int)sizeof(espnow_data_t))
    {
        ESP_LOGW(TAG, "Data length insufficient");
        return;
    }

    // 转换数据格式
    espnow_data_t *rx_data = (espnow_data_t *)data;

    // CRC 校验
    uint16_t calc_crc = espnow_crc16((uint8_t *)rx_data, sizeof(espnow_data_t) - 2);
    if (calc_crc != rx_data->crc)
    {
        ESP_LOGW(TAG, "CRC check failed: calc=0x%04X, recv=0x%04X", calc_crc, rx_data->crc);
        return;
    }

    // 更新从设备信息
    xSemaphoreTake(s_slave_mutex, portMAX_DELAY);
    bool found = false;
    for (int i = 0; i < s_slave_count; i++)
    {
        if (memcmp(s_slaves[i].mac, src_mac, 6) == 0)
        {
            s_slaves[i].online = true;
            s_slaves[i].last_seen = esp_timer_get_time() / 1000; // 微秒转毫秒
            s_slaves[i].rssi = recv_info->rx_ctrl->rssi;
            found = true;
            break;
        }
    }
    // 如果是新设备且有空位，添加到列表
    if (!found && s_slave_count < ESPNOW_MAX_SLAVES)
    {
        memcpy(s_slaves[s_slave_count].mac, src_mac, 6);
        snprintf(s_slaves[s_slave_count].name, sizeof(s_slaves[s_slave_count].name), "Device_%u", s_slave_count + 1);
        s_slaves[s_slave_count].online = true;
        s_slaves[s_slave_count].last_seen = esp_timer_get_time() / 1000; // 微秒转毫秒
        s_slaves[s_slave_count].rssi = recv_info->rx_ctrl->rssi;
        s_slave_count++;
        ESP_LOGI(TAG, "Found new device: %s [" MACSTR "]", s_slaves[s_slave_count - 1].name, MAC2STR(src_mac));
    }
    xSemaphoreGive(s_slave_mutex);

    // 发送到 ACK 队列
    espnow_ack_msg_t ack_msg;
    memcpy(ack_msg.src_mac, src_mac, 6);
    memcpy(&ack_msg.data, rx_data, sizeof(espnow_data_t));
    xQueueSend(s_ack_queue, &ack_msg, 0);

    // 调用用户回调
    if (s_user_recv_cb != NULL)
    {
        s_user_recv_cb(src_mac, rx_data, len);
    }
}

esp_err_t espnow_master_init(void)
{
    if (s_espnow_initialized)
    {
        ESP_LOGW(TAG, "ESP-NOW already initialized");
        return ESP_OK;
    }

    ESP_LOGI(TAG, "Initializing ESP-NOW master...");

    // 创建互斥锁和队列
    s_slave_mutex = xSemaphoreCreateMutex();
    if (s_slave_mutex == NULL)
    {
        ESP_LOGE(TAG, "创建互斥锁失败");
        return ESP_FAIL;
    }

    s_ack_queue = xQueueCreate(ESPNOW_MAX_SLAVES, sizeof(espnow_ack_msg_t));
    if (s_ack_queue == NULL)
    {
        ESP_LOGE(TAG, "创建队列失败");
        vSemaphoreDelete(s_slave_mutex);
        return ESP_FAIL;
    }

    // 初始化从设备数组
    memset(s_slaves, 0, sizeof(s_slaves));
    s_slave_count = 0;

    // 初始化 ESP-NOW
    esp_err_t ret = esp_now_init();
    if (ret != ESP_OK)
    {
        ESP_LOGE(TAG, "ESP-NOW init failed: %s", esp_err_to_name(ret));
        vQueueDelete(s_ack_queue);
        vSemaphoreDelete(s_slave_mutex);
        return ret;
    }

    // 注册回调
    ret = esp_now_register_send_cb(espnow_send_cb);
    if (ret != ESP_OK)
    {
        ESP_LOGE(TAG, "Register send callback failed: %s", esp_err_to_name(ret));
        esp_now_deinit();
        vQueueDelete(s_ack_queue);
        vSemaphoreDelete(s_slave_mutex);
        return ret;
    }

    ret = esp_now_register_recv_cb(espnow_recv_cb);
    if (ret != ESP_OK)
    {
        ESP_LOGE(TAG, "Register recv callback failed: %s", esp_err_to_name(ret));
        esp_now_unregister_send_cb();
        esp_now_deinit();
        vQueueDelete(s_ack_queue);
        vSemaphoreDelete(s_slave_mutex);
        return ret;
    }

    s_espnow_initialized = true;
    ESP_LOGI(TAG, "ESP-NOW initialized successfully");
    return ESP_OK;
}

esp_err_t espnow_register_recv_cb(espnow_recv_callback_t callback)
{
    if (callback == NULL)
    {
        return ESP_ERR_INVALID_ARG;
    }
    s_user_recv_cb = callback;
    return ESP_OK;
}

int espnow_scan_slaves(int timeout_ms)
{
    if (!s_espnow_initialized)
    {
        ESP_LOGE(TAG, "ESP-NOW not initialized");
        return -1;
    }

    ESP_LOGI(TAG, "Scanning slave devices...");

    // 清空旧设备
    xSemaphoreTake(s_slave_mutex, portMAX_DELAY);
    memset(s_slaves, 0, sizeof(s_slaves));
    s_slave_count = 0;
    xSemaphoreGive(s_slave_mutex);

    // 广播查询命令
    espnow_data_t query_cmd = {
        .cmd = ESPNOW_CMD_QUERY,
        .param1 = 0,
        .param2 = 0,
        .param3 = 0,
        .param4 = 0,
        .crc = 0};
    query_cmd.crc = espnow_crc16((uint8_t *)&query_cmd, sizeof(espnow_data_t) - 2);

    esp_now_send(NULL, (const uint8_t *)&query_cmd, sizeof(espnow_data_t));

    // 等待响应
    vTaskDelay(pdMS_TO_TICKS(timeout_ms));

    // 标记超时设备为离线
    uint32_t now = esp_timer_get_time() / 1000;
    xSemaphoreTake(s_slave_mutex, portMAX_DELAY);
    for (int i = 0; i < s_slave_count; i++)
    {
        if ((now - s_slaves[i].last_seen) > timeout_ms)
        {
            s_slaves[i].online = false;
        }
    }
    int count = s_slave_count;
    xSemaphoreGive(s_slave_mutex);

    ESP_LOGI(TAG, "Scan completed, found %d devices", count);
    return count;
}

int espnow_get_slaves(espnow_slave_t *slaves, int max_count)
{
    if (!s_espnow_initialized || slaves == NULL)
    {
        return -1;
    }

    xSemaphoreTake(s_slave_mutex, portMAX_DELAY);
    int count = (s_slave_count < max_count) ? s_slave_count : max_count;
    if (count > 0)
    {
        memcpy(slaves, s_slaves, count * sizeof(espnow_slave_t));
    }
    xSemaphoreGive(s_slave_mutex);

    return count;
}

int espnow_get_slave_count(void)
{
    if (!s_espnow_initialized)
    {
        return 0;
    }
    return s_slave_count;
}

esp_err_t espnow_send_command(const uint8_t *mac, const espnow_data_t *data, bool wait_ack, int timeout_ms)
{
    if (!s_espnow_initialized || mac == NULL || data == NULL)
    {
        return ESP_ERR_INVALID_ARG;
    }

    // 添加 CRC
    espnow_data_t send_data = *data;
    send_data.crc = espnow_crc16((uint8_t *)&send_data, sizeof(espnow_data_t) - 2);

    // 发送数据
    esp_err_t ret = esp_now_send(mac, (const uint8_t *)&send_data, sizeof(espnow_data_t));
    if (ret != ESP_OK)
    {
        ESP_LOGE(TAG, "Send failed: %s", esp_err_to_name(ret));
        return ret;
    }

    // 等待 ACK
    if (wait_ack)
    {
        espnow_ack_msg_t ack_msg;
        TickType_t timeout = pdMS_TO_TICKS(timeout_ms);
        if (xQueueReceive(s_ack_queue, &ack_msg, timeout) == pdTRUE)
        {
            ESP_LOGI(TAG, "Received ACK from " MACSTR, MAC2STR(ack_msg.src_mac));
            return ESP_OK;
        }
        else
        {
            ESP_LOGW(TAG, "ACK timeout");
            return ESP_ERR_TIMEOUT;
        }
    }

    return ESP_OK;
}

esp_err_t espnow_broadcast_command(const espnow_data_t *data)
{
    if (!s_espnow_initialized || data == NULL)
    {
        return ESP_ERR_INVALID_ARG;
    }

    // 添加 CRC
    espnow_data_t send_data = *data;
    send_data.crc = espnow_crc16((uint8_t *)&send_data, sizeof(espnow_data_t) - 2);

    // 广播发送
    esp_err_t ret = esp_now_send(NULL, (const uint8_t *)&send_data, sizeof(espnow_data_t));
    if (ret != ESP_OK)
    {
        ESP_LOGE(TAG, "Broadcast failed: %s", esp_err_to_name(ret));
    }

    return ret;
}

bool espnow_is_slave_online(int index)
{
    if (!s_espnow_initialized || index < 0 || index >= s_slave_count)
    {
        return false;
    }

    bool online;
    xSemaphoreTake(s_slave_mutex, portMAX_DELAY);
    online = s_slaves[index].online;
    xSemaphoreGive(s_slave_mutex);

    return online;
}

void espnow_deinit(void)
{
    if (!s_espnow_initialized)
    {
        return;
    }

    esp_now_unregister_recv_cb();
    esp_now_unregister_send_cb();
    esp_now_deinit();

    if (s_ack_queue != NULL)
    {
        vQueueDelete(s_ack_queue);
        s_ack_queue = NULL;
    }
    if (s_slave_mutex != NULL)
    {
        vSemaphoreDelete(s_slave_mutex);
        s_slave_mutex = NULL;
    }

    s_espnow_initialized = false;
    ESP_LOGI(TAG, "ESP-NOW deinitialized");
}
