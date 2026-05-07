#include <stdio.h>
#include <string.h>
#include "ARM_Driver.h"
#include "NOW_User.h"
#include "esp_log.h"
#include "esp_mac.h"

#define TAG "ARM_Driver"

// ==================== Master端全局变量 ====================
static uint8_t s_target_mac[6] = {0};
static bool s_master_initialized = false;

// ==================== Slave端全局变量 ====================
static bool s_slave_initialized = false;
static arm_state_t s_arm_state = {0};
static void (*s_servo_cb)(uint8_t servo_id, float angle) = NULL;
static void (*s_gripper_cb)(bool open) = NULL;
static void (*s_stop_cb)(void) = NULL;

// ==================== Master端实现 ====================

esp_err_t arm_master_init(const uint8_t *target_mac)
{
    if (target_mac == NULL)
    {
        ESP_LOGE(TAG, "目标MAC地址为空");
        return ESP_ERR_INVALID_ARG;
    }

    // 保存目标MAC地址
    memcpy(s_target_mac, target_mac, 6);
    s_master_initialized = true;

    ESP_LOGI(TAG, "ARM Master初始化完成, 目标MAC: " MACSTR, MAC2STR(s_target_mac));
    return ESP_OK;
}

void arm_set_target_mac(const uint8_t *mac)
{
    if (mac != NULL)
    {
        memcpy(s_target_mac, mac, 6);
    }
}

static esp_err_t arm_send_cmd(uint8_t cmd, int16_t param1, int16_t param2, uint8_t param3)
{
    if (!s_master_initialized)
    {
        ESP_LOGE(TAG, "ARM Master未初始化");
        return ESP_ERR_INVALID_STATE;
    }

    // 构造协议帧
    now_protocol_frame_t frame;
    uint8_t data[5];

    // 打包参数到数据域
    data[0] = (uint8_t)(param1 >> 8);
    data[1] = (uint8_t)(param1 & 0xFF);
    data[2] = (uint8_t)(param2 >> 8);
    data[3] = (uint8_t)(param2 & 0xFF);
    data[4] = param3;

    esp_err_t ret = now_protocol_build_frame(&frame, NOW_DEV_TYPE_ARM, cmd,
                                              NOW_DIR_REQ, false, data, 5);
    if (ret != ESP_OK)
    {
        return ret;
    }

    return now_send_frame(s_target_mac, &frame);
}

esp_err_t arm_move_servo(uint8_t servo_id, float angle)
{
    if (servo_id < 1 || servo_id > ARM_SERVO_COUNT)
    {
        ESP_LOGE(TAG, "无效的舵机ID: %d (范围: 1-5)", servo_id);
        return ESP_ERR_INVALID_ARG;
    }

    int16_t angle_proto = arm_angle_to_proto(angle);
    ESP_LOGI(TAG, "移动舵机 %d 到 %.2f 度", servo_id, angle);

    return arm_send_cmd(ARM_CMD_MOVE_JOINT, servo_id, angle_proto, 0);
}

esp_err_t arm_move_joint(uint8_t joint_id, float angle)
{
    // 旧API兼容: 关节ID (0-3) -> 舵机ID (1-4)
    uint8_t servo_id = joint_id + 1;
    return arm_move_servo(servo_id, angle);
}

esp_err_t arm_gripper_control(bool open)
{
    ESP_LOGI(TAG, "夹爪控制: %s", open ? "打开" : "关闭");
    return arm_send_cmd(ARM_CMD_GRIPPER, open ? 1 : 0, 0, 0);
}

esp_err_t arm_set_speed(uint8_t speed)
{
    if (speed > 100)
    {
        speed = 100;
    }
    ESP_LOGI(TAG, "设置速度: %d%%", speed);
    return arm_send_cmd(ARM_CMD_SPEED, speed, 0, 0);
}

esp_err_t arm_home(void)
{
    ESP_LOGI(TAG, "机械臂回零");
    return arm_send_cmd(ARM_CMD_HOME, 0, 0, 0);
}

esp_err_t arm_emergency_stop(void)
{
    ESP_LOGW(TAG, "紧急停止!");
    return arm_send_cmd(ARM_CMD_STOP, 0, 0, 0);
}

esp_err_t arm_query_state(arm_state_t *state)
{
    ESP_LOGI(TAG, "查询机械臂状态");
    return arm_send_cmd(ARM_CMD_QUERY, 0, 0, 0);
}

// ==================== Slave端实现 ====================

/**
 * @brief 机械臽数据接收处理函数
 */
static void arm_recv_handler(const uint8_t *src_mac, const now_protocol_frame_t *frame)
{
    ESP_LOGI(TAG, "收到机械臂命令: cmd=0x%02X, data_len=%d", frame->command, frame->data_len);
    ESP_LOG_BUFFER_HEX(TAG, frame->data, frame->data_len);

    // 解包参数: data[0:1]=param1, data[2:3]=param2, data[4]=param3
    int16_t param1 = (int16_t)((frame->data[0] << 8) | frame->data[1]);
    int16_t param2 = (int16_t)((frame->data[2] << 8) | frame->data[3]);
    uint8_t param3 = frame->data[4];

    switch (frame->command)
    {
    case ARM_CMD_HOME:
    {
        // 回零命令
        ESP_LOGI(TAG, "执行回零");
        // 回零后设置所有舵机为0度
        for (int i = 0; i < ARM_SERVO_COUNT; i++)
        {
            s_arm_state.servo_angles[i] = 0;
        }
        s_arm_state.is_moving = false;
        s_arm_state.is_emergency_stop = false;
        s_arm_state.gripper_open = true; // 回零时打开夹爪
        break;
    }

    case ARM_CMD_MOVE_JOINT:
    {
        // 单舵机移动: data[0]=servo_id(1-5), data[1:2]=角度(0-180)
        if (frame->data_len >= 3)
        {
            uint8_t servo_id = frame->data[0];
            uint16_t angle = (uint16_t)((frame->data[1] << 8) | frame->data[2]);

            if (servo_id >= 1 && servo_id <= ARM_SERVO_COUNT)
            {
                s_arm_state.servo_angles[servo_id - 1] = (int16_t)angle;
                s_arm_state.is_moving = true;
                ESP_LOGI(TAG, "舵机 %d 移动到 %d 度", servo_id, angle);

                // 更新夹爪状态
                if (servo_id == ARM_SERVO_GRIPPER)
                {
                    s_arm_state.gripper_open = (angle > 90);
                }

                // 调用回调函数 (传递角度值0-180)
                if (s_servo_cb != NULL)
                {
                    s_servo_cb(servo_id, (float)angle);
                }
            }
            else
            {
                ESP_LOGW(TAG, "无效的舵机ID: %d", servo_id);
            }
        }
        else
        {
            ESP_LOGW(TAG, "MOVE_JOINT数据长度不足: %d", frame->data_len);
        }
        break;
    }

    case ARM_CMD_GRIPPER:
    {
        // 夹爪控制: param1=1(开) / 0(闭)
        bool open = (param1 != 0);
        s_arm_state.gripper_open = open;
        ESP_LOGI(TAG, "夹爪 %s", open ? "打开" : "关闭");

        // 更新5号舵机角度
        s_arm_state.servo_angles[ARM_SERVO_GRIPPER - 1] = open ? 4500 : -4500; // 45度 / -45度

        // 调用回调函数
        if (s_gripper_cb != NULL)
        {
            s_gripper_cb(open);
        }

        // 同时调用舵机回调
        if (s_servo_cb != NULL)
        {
            s_servo_cb(ARM_SERVO_GRIPPER, open ? 45.0f : -45.0f);
        }
        break;
    }

    case ARM_CMD_SPEED:
    {
        // 速度设置: param1=速度(0-100)
        s_arm_state.speed = (uint16_t)param1;
        ESP_LOGI(TAG, "速度设置为: %d%%", s_arm_state.speed);
        break;
    }

    case ARM_CMD_STOP:
    {
        // 紧急停止
        ESP_LOGW(TAG, "紧急停止!");
        s_arm_state.is_moving = false;
        s_arm_state.is_emergency_stop = true;

        // 调用停止回调
        if (s_stop_cb != NULL)
        {
            s_stop_cb();
        }
        break;
    }

    case ARM_CMD_QUERY:
    {
        // 查询状态
        ESP_LOGI(TAG, "查询状态: 舵机角度 [%.1f, %.1f, %.1f, %.1f, %.1f], 夹爪=%s, 速度=%d%%",
                 arm_proto_to_angle(s_arm_state.servo_angles[0]),
                 arm_proto_to_angle(s_arm_state.servo_angles[1]),
                 arm_proto_to_angle(s_arm_state.servo_angles[2]),
                 arm_proto_to_angle(s_arm_state.servo_angles[3]),
                 arm_proto_to_angle(s_arm_state.servo_angles[4]),
                 s_arm_state.gripper_open ? "开" : "闭",
                 s_arm_state.speed);
        break;
    }

    default:
        ESP_LOGW(TAG, "未知命令: 0x%02X", frame->command);
        break;
    }
}

esp_err_t arm_slave_init(void)
{
    if (s_slave_initialized)
    {
        ESP_LOGW(TAG, "ARM Slave已初始化");
        return ESP_OK;
    }

    // 初始化状态
    memset(&s_arm_state, 0, sizeof(arm_state_t));
    s_arm_state.speed = 50; // 默认速度50%

    // 注册接收处理器
    esp_err_t ret = now_register_frame_handler(NOW_DEV_TYPE_ARM, arm_recv_handler);
    if (ret != ESP_OK)
    {
        ESP_LOGE(TAG, "注册ARM处理器失败: %s", esp_err_to_name(ret));
        return ret;
    }

    s_slave_initialized = true;
    ESP_LOGI(TAG, "ARM Slave初始化完成");
    return ESP_OK;
}

void arm_set_servo_callback(void (*callback)(uint8_t servo_id, float angle))
{
    s_servo_cb = callback;
}

void arm_set_joint_callback(void (*callback)(uint8_t joint_id, float angle))
{
    // 旧API兼容: 关节ID (0-3) -> 舵机ID (1-4)
    s_servo_cb = callback;
}

void arm_set_gripper_callback(void (*callback)(bool open))
{
    s_gripper_cb = callback;
}

void arm_set_stop_callback(void (*callback)(void))
{
    s_stop_cb = callback;
}

arm_state_t *arm_get_state(void)
{
    return &s_arm_state;
}
