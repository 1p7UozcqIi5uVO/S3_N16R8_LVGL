# ESPNOW_User 组件说明

## 目录结构

```
ESPNOW_User/
├── NOW_User/           # ESP-NOW底层通信层
│   ├── NOW_User.h
│   ├── NOW_User.c
│   └── CMakeLists.txt
├── ARM_Driver/         # 机械臂设备驱动
│   ├── include/
│   │   └── ARM_Driver.h
│   ├── ARM_Driver.c
│   └── CMakeLists.txt
├── Led_Driver/         # LED设备驱动
│   ├── include/
│   │   └── Led_Driver.h
│   ├── Led_Driver.c
│   └── CMakeLists.txt
└── example/            # 示例代码
    ├── now_master_example.c   # Master端示例
    └── now_slave_example.c    # Slave端示例
```

## 功能特性

### NOW_User（底层通信层）
- 统一的8字节数据包格式（dev_type + cmd + 3参数 + CRC）
- Master/Slave双模式支持
- 自动检测并初始化WiFi（如需要）
- 设备自动发现和在线状态管理
- 按设备类型路由数据包

### ARM_Driver（机械臂驱动）
- 支持5个舵机控制（1号底座旋转、2-4号俯仰关节、5号夹爪）
- 单舵机移动和全联动移动
- 坐标移动（逆向运动学）
- 夹爪控制
- 速度调节（0-100%）
- 回零功能
- 紧急停止

### Led_Driver（LED驱动）
- 电源开关
- 亮度调节（0-100%）
- RGB颜色设置
- 多种光效（呼吸、彩虹、跑马灯、闪烁）
- 光效速度调节

## 数据包格式

```c
typedef struct {
    uint8_t dev_type;      // 设备类型: 0x01=ARM, 0x02=CAR, 0x03=SENSOR, 0x04=LED
    uint8_t cmd;           // 命令: 具体由各驱动定义
    int16_t param1;        // 参数1（带符号）
    int16_t param2;        // 参数2（带符号）
    uint8_t param3;        // 参数3
    uint16_t crc;          // CRC16校验
} now_packet_t;
```

## 使用方法

### 1. Master端使用（主控设备）

```c
#include "NOW_User.h"
#include "ARM_Driver.h"
#include "Led_Driver.h"

void app_main(void)
{
    // 初始化NOW（Master模式）
    now_init(NOW_MODE_MASTER);

    // 等待设备发现
    vTaskDelay(pdMS_TO_TICKS(2000));

    // 获取设备列表
    now_device_t devices[5];
    int count = now_get_devices(devices, 5);

    // 获取机械臂MAC
    uint8_t arm_mac[6];
    now_get_device_mac(NOW_DEV_TYPE_ARM, 0, arm_mac);

    // 初始化机械臂控制
    arm_master_init(arm_mac);

    // 控制机械臂
    arm_home();                         // 回零
    arm_move_servo(ARM_SERVO_BASE, 45.0f);    // 1号底座旋转45度
    arm_move_servo(ARM_SERVO_SHOULDER, 30.0f); // 2号肩关节30度
    arm_move_servo(ARM_SERVO_GRIPPER, 45.0f);  // 5号夹爪打开

    // 联动控制
    float angles[5] = {0, 30, -45, 60, 45};
    arm_move_all(angles, 5);

    // 控制LED
    uint8_t led_mac[6];
    now_get_device_mac(NOW_DEV_TYPE_LED, 0, led_mac);
    led_master_init(led_mac);
    led_set_color(255, 0, 0);
    led_set_effect(LED_EFFECT_BREATH);
}
```

### 2. Slave端使用（从设备）

```c
#include "NOW_User.h"
#include "ARM_Driver.h"

// 舵机移动回调
void arm_servo_callback(uint8_t servo_id, float angle)
{
    // servo_id: 1-底座, 2-肩, 3-肘, 4-腕, 5-夹爪
    servo_set_angle(servo[servo_id - 1], angle);
}

// 夹爪控制回调
void arm_gripper_callback(bool open)
{
    if (open) {
        servo_set_angle(servo[4], 45.0f);
    } else {
        servo_set_angle(servo[4], -45.0f);
    }
}

// 紧急停止回调
void arm_stop_callback(void)
{
    for (int i = 0; i < 5; i++) {
        servo_stop(servo[i]);
    }
}

void app_main(void)
{
    // 初始化NOW（Slave模式）
    now_init(NOW_MODE_SLAVE);

    // 初始化机械臂Slave端
    arm_slave_init();

    // 注册回调函数
    arm_set_servo_callback(arm_servo_callback);
    arm_set_gripper_callback(arm_gripper_callback);
    arm_set_stop_callback(arm_stop_callback);

    // 等待接收命令（NOW_User自动处理）
    while (1) {
        vTaskDelay(pdMS_TO_TICKS(1000));
    }
}
```

## WiFi自动检测机制

NOW_User组件会自动检测WiFi状态：

1. **WiFi已初始化**：直接使用现有WiFi
2. **WiFi未初始化**：自动初始化基础WiFi（不连接AP）

这样做的优点：
- 可与WIFI_User组件共存
- 无需担心WiFi重复初始化
- ESP-NOW只需要射频，不需要网络连接

## 移植步骤

将从设备代码移植到新的ESP32时：

1. **复制整个`ESPNOW_User`组件**到新项目
2. **复制设备驱动**（ARM_Driver或Led_Driver）
3. **复制示例代码**或创建新的Slave端程序
4. **修改硬件相关代码**（GPIO引脚、舵机驱动等）
5. **编译烧录**

## 设备类型扩展

如需添加新的设备类型：

1. 在`NOW_User.h`中添加设备类型枚举
2. 创建新的设备驱动文件夹（如`SENSOR_Driver`）
3. 参考ARM_Driver或Led_Driver实现
4. 注册到NOW_User的handler数组

## 注意事项

1. **MAC地址**：首次运行时需要先扫描获取从设备MAC地址
2. **CRC校验**：自动进行，无需手动处理
3. **WiFi冲突**：自动检测避免冲突
4. **设备数量**：最多支持5个设备
5. **数据包大小**：固定8字节，适合ESP-NOW快速传输

## 编译

确保主项目的`CMakeLists.txt`中包含组件依赖：

```cmake
# main/CMakeLists.txt
idf_component_register(SRCS "main.cpp" INCLUDE_DIRS "." REQUIRES esp_driver ...)
```

或直接在代码中引用：

```c
#include "NOW_User.h"
#include "ARM_Driver.h"
#include "Led_Driver.h"
```

IDF会自动处理组件依赖关系。
