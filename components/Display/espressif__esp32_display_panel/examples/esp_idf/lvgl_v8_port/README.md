
以下是该 README.md 文件的中文翻译：

---

| 支持的 ESP SoC | ESP32 | ESP32-C3 | ESP32-C6 | ESP32-H2 | ESP32-S2 | ESP32-S3 | ESP32-P4 |
| -------------- | ----- | -------- | -------- | -------- | -------- | -------- | -------- |

# LVGL (v8) 移植示例

## 概述

本示例演示如何移植 `LVGL v8`。它运行 LVGL 的内置演示，包括 `音乐播放器`、`组件`、`压力测试` 和 `性能基准测试`。

本示例还展示了在使用 `RGB/MIPI-DSI` 接口 LCD 时避免撕裂效果的三种方法。它基于 LVGL **缓冲模式** 使用两个或更多帧缓冲。有关更多信息，请参考 [LVGL 文档](https://docs.lvgl.io/8.4/porting/display.html?highlight=buffering%20mode#buffering-modes)。

## 如何使用

### ESP-IDF 要求

* 使用此示例需要 ESP-IDF TAG `v5.1` 或更高版本。对于使用 ESP-IDF 分支，推荐使用最新的 `release/v5.3` 分支。对于使用 ESP-IDF 标签，推荐使用 `v5.3.2` 或更高版本的标签。
* 请遵循 [ESP-IDF 编程指南](https://docs.espressif.com/projects/esp-idf/en/latest/esp32s3/get-started/index.html) 设置开发环境。

### 硬件要求

* 一块带有[支持的 LCD](../../../docs/drivers/lcd.md)（或[支持的触摸](../../../docs/drivers/touch.md)屏幕）的开发板

### 配置

- 运行 `idf.py menuconfig`
- 进入 `Example Configurations`：

  - `Avoid Tearing Mode`：选择你想要使用的避免撕裂模式。仅对 `RGB/MIPI-DSI` 接口 LCD 有效。
  - `Rotation Degree`：选择你想要使用的旋转角度。仅当 `Avoid Tearing Mode` 不为 `None` 时有效。

- 进入 `ESP Display Panel Configurations`：

  - 详见 [配置指南](../../../docs/envs/use_with_idf.md#configuration-guide)。

### 构建和烧录

运行 `idf.py -p <PORT> build flash monitor` 来构建、烧录和监控项目。

（要退出串口监控器，输入 `Ctrl-]`。）

请参阅 [入门指南](https://docs.espressif.com/projects/esp-idf/en/latest/get-started/index.html) 了解配置和使用 ESP-IDF 构建项目的完整步骤。

## 示例输出

以下动画显示了在 ESP32-S3-LCD-EV-Board 和 ESP32-S3-LCD-EV-Board-2 开发板上运行的示例。

![lvgl_demos_480_480](https://dl.espressif.com/AE/esp-dev-kits/s3-lcd-ev-board_examples_lvgl_demos_480_480_2.gif)

![lvgl_demos_800_480](https://dl.espressif.com/AE/esp-dev-kits/s3-lcd-ev-board_examples_lvgl_demos_800_480.gif)

## 故障排除

请先检查 [FAQ](../../../docs/envs/use_with_idf.md#faq) 看是否存在相同的问题。如果没有，请创建一个 [Github Issue](https://github.com/esp-arduino-libs/ESP32_Display_Panel/issues)。我们会尽快回复你。

| Supported ESP SoCs | ESP32 | ESP32-C3 | ESP32-C6 | ESP32-H2 | ESP32-S2 | ESP32-S3 | ESP32-P4 |
| ------------------ | ----- | -------- | -------- | -------- | -------- | -------- | -------- |

# LVGL (v8) Porting Example

## Overview

This example demonstrates how to port `LVGL v8`. And it runs LVGL's internal demos include `Music Player`, `Widgets`, `Stress` and `Benchmark`.

This example also shows three methods to avoid tearing effect when using `RGB/MIPI-DSI` interface LCD. It uses two or more frame buffers based on LVGL **buffering modes**. For more information about this, please refer to [LVGL documents](https://docs.lvgl.io/8.4/porting/display.html?highlight=buffering%20mode#buffering-modes).

## How to use

### ESP-IDF Required

* The ESP-IDF TAG `v5.1` or later is required to use this example. For using the branch of ESP-IDF, the latest branch `release/v5.3` is recommended. For using the tag of ESP-IDF, the tag `v5.3.2` or later is recommended.
* Please follow the [ESP-IDF Programming Guide](https://docs.espressif.com/projects/esp-idf/en/latest/esp32s3/get-started/index.html) to set up the development environment.

### Hardware Required

* An development board with [supported LCD](../../../docs/drivers/lcd.md) (or [supported touch](../../../docs/drivers/touch.md) screen)

### Configurations

- Run `idf.py menuconfig`
- Go to `Example Configurations`:

  - `Avoid Tearing Mode`: Select the avoid tearing mode you want to use. Only valid for `RGB/MIPI-DSI` interface LCDs.
  - `Rotation Degree`: Select the rotation degree you want to use. Only valid when `Avoid Tearing Mode` is not `None`.

- Go to `ESP Display Panel Configurations`:

  - See [Configuration Guide](../../../docs/envs/use_with_idf.md#configuration-guide) for more details.

### Build and Flash

Run `idf.py -p <PORT> build flash monitor` to build, flash and monitor the project.

(To exit the serial monitor, type `Ctrl-]`.)

See the [Getting Started Guide](https://docs.espressif.com/projects/esp-idf/en/latest/get-started/index.html) for full steps to configure and use ESP-IDF to build projects.

## Example Output

The following animations show the example running on the ESP32-S3-LCD-EV-Board & ESP32-S3-LCD-EV-Board-2 development boards.

![lvgl_demos_480_480](https://dl.espressif.com/AE/esp-dev-kits/s3-lcd-ev-board_examples_lvgl_demos_480_480_2.gif)

![lvgl_demos_800_480](https://dl.espressif.com/AE/esp-dev-kits/s3-lcd-ev-board_examples_lvgl_demos_800_480.gif)

## Troubleshooting

Please check the [FAQ](../../../docs/envs/use_with_idf.md#faq) first to see if the same question exists. If not, please create a [Github Issue](https://github.com/esp-arduino-libs/ESP32_Display_Panel/issues). We will get back to you as soon as possible.
