#ifndef ARM_DRIVER_H
#define ARM_DRIVER_H

#include <stdint.h>
#include <stdbool.h>
#include "esp_err.h"
#include "NOW_User.h"

#ifdef __cplusplus
extern "C"
{
#endif
// 3c:0f:02:d8:08:60
#define ARM_MAC_ADDR {0x3c, 0x0f, 0x02, 0xd8, 0x08, 0x60}
    // ==================== 机械臂命令定义 ====================
    typedef enum
    {
        ARM_CMD_HOME = 0x01,       // 回零
        ARM_CMD_MOVE_JOINT = 0x02, // 单关节移动
        ARM_CMD_GRIPPER = 0x04,    // 夹爪控制
        ARM_CMD_SPEED = 0x05,      // 速度设置
        ARM_CMD_QUERY = 0x10,      // 查询状态
        ARM_CMD_STOP = 0x11,       // 紧急停止
    } arm_cmd_t;

    // ==================== 舵机ID定义 ====================
    typedef enum
    {
        ARM_SERVO_BASE = 1,     // 1号舵机: 旋转底座
        ARM_SERVO_SHOULDER = 2, // 2号舵机: 俯仰关节1
        ARM_SERVO_ELBOW = 3,    // 3号舵机: 俯仰关节2
        ARM_SERVO_WRIST = 4,    // 4号舵机: 俯仰关节3
        ARM_SERVO_GRIPPER = 5,  // 5号舵机: 夹爪
        ARM_SERVO_COUNT = 5,    // 舵机总数
    } arm_servo_id_t;

    // ==================== 关节别名定义 (向后兼容) ====================
    typedef enum
    {
        ARM_JOINT_BASE = ARM_SERVO_BASE - 1, // 底座关节 (旧API兼容)
        ARM_JOINT_SHOULDER = ARM_SERVO_SHOULDER - 1,
        ARM_JOINT_ELBOW = ARM_SERVO_ELBOW - 1,
        ARM_JOINT_WRIST = ARM_SERVO_WRIST - 1,
        ARM_JOINT_COUNT = ARM_SERVO_COUNT - 1,
    } arm_joint_t;

    // ==================== 机械臂状态 ====================
    typedef struct
    {
        int16_t servo_angles[ARM_SERVO_COUNT]; // 各舵机角度 (-9000 到 9000, 单位0.01度)
        bool gripper_open;                     // 夹爪状态 (true=开, false=闭)
        uint16_t speed;                        // 运动速度 (0-100)
        bool is_moving;                        // 是否正在运动
        bool is_emergency_stop;                // 紧急停止状态
    } arm_state_t;

    // ==================== 主机端API ====================

    /**
     * @brief 初始化机械臂Master端
     * @param[in] target_mac 目标从设备MAC地址
     * @return ESP_OK 成功
     */
    esp_err_t arm_master_init(const uint8_t *target_mac);

    /**
     * @brief 设置目标MAC地址
     * @param[in] mac 目标MAC地址
     */
    void arm_set_target_mac(const uint8_t *mac);

    /**
     * @brief 移动单个舵机
     * @param[in] servo_id 舵机ID (1-5, 1=底座, 5=夹爪)
     * @param[in] angle 角度 (-90.0 到 90.0 度)
     * @return ESP_OK 成功
     */
    esp_err_t arm_move_servo(uint8_t servo_id, float angle);

    /**
     * @brief 移动单个关节 (旧API, 向后兼容)
     * @param[in] joint_id 关节ID (0-3)
     * @param[in] angle 角度 (-90.0 到 90.0 度)
     * @return ESP_OK 成功
     */
    esp_err_t arm_move_joint(uint8_t joint_id, float angle);

    /**
     * @brief 控制夹爪
     * @param[in] open true=打开, false=关闭
     * @return ESP_OK 成功
     */
    esp_err_t arm_gripper_control(bool open);

    /**
     * @brief 设置运动速度
     * @param[in] speed 速度 (0-100)
     * @return ESP_OK 成功
     */
    esp_err_t arm_set_speed(uint8_t speed);

    /**
     * @brief 机械臂回零
     * @return ESP_OK 成功
     */
    esp_err_t arm_home(void);

    /**
     * @brief 紧急停止
     * @return ESP_OK 成功
     */
    esp_err_t arm_emergency_stop(void);

    /**
     * @brief 查询机械臂状态
     * @param[out] state 输出状态
     * @return ESP_OK 成功
     */
    esp_err_t arm_query_state(arm_state_t *state);

    // ==================== 被控端API ====================

    /**
     * @brief 初始化机械臂Slave端
     * @return ESP_OK 成功
     */
    esp_err_t arm_slave_init(void);

    /**
     * @brief 设置舵机角度回调函数
     * @param[in] callback 舵机角度回调
     */
    void arm_set_servo_callback(void (*callback)(uint8_t servo_id, float angle));

    /**
     * @brief 设置关节角度回调函数 (旧API, 向后兼容)
     * @param[in] callback 关节角度回调
     */
    void arm_set_joint_callback(void (*callback)(uint8_t joint_id, float angle));

    /**
     * @brief 设置夹爪控制回调函数
     * @param[in] callback 夹爪控制回调
     */
    void arm_set_gripper_callback(void (*callback)(bool open));

    /**
     * @brief 设置紧急停止回调函数
     * @param[in] callback 紧急停止回调
     */
    void arm_set_stop_callback(void (*callback)(void));

    /**
     * @brief 获取当前机械臂状态
     * @return 状态结构体指针
     */
    arm_state_t *arm_get_state(void);

    // ==================== 坐标转换工具函数 ====================

    /**
     * @brief 角度转换为协议格式
     * @param[in] angle 角度 (-90.0 到 90.0 度)
     * @return 协议格式角度 (-9000 到 9000)
     */
    static inline int16_t arm_angle_to_proto(float angle)
    {
        if (angle > 90.0f)
            angle = 90.0f;
        if (angle < -90.0f)
            angle = -90.0f;
        return (int16_t)(angle * 100.0f);
    }

    /**
     * @brief 协议格式转换为角度
     * @param[in] proto 协议格式角度 (-9000 到 9000)
     * @return 角度 (-90.0 到 90.0 度)
     */
    static inline float arm_proto_to_angle(int16_t proto)
    {
        return (float)proto / 100.0f;
    }

#ifdef __cplusplus
}
#endif

#endif // ARM_DRIVER_H
