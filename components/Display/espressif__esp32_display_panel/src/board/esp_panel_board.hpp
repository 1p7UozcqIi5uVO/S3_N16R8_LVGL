/*
 * SPDX-FileCopyrightText: 2023-2025 Espressif Systems (Shanghai) CO LTD
 *
 * SPDX-License-Identifier: Apache-2.0
 */

/**
 * @file esp_panel_board.hpp
 * @brief ESP 开发板的面板设备类
 *
 * 此文件定义了 Board 类，用于统一管理 ESP 开发板上的显示面板系统。
 * 它集成了 LCD、触摸、背光等独立驱动，提供简化的初始化和配置接口。
 *
 * 主要功能：
 * - 自动管理设备的初始化顺序
 * - 支持多种预配置的开发板
 * - 提供统一的设备访问接口
 * - 支持自定义配置
 */
#pragma once

#include <memory>
#include <string>
#include "esp_panel_types.h"
#include "utils/esp_panel_utils_cxx.hpp"
#include "esp_panel_board_conf_internal.h"
#include "esp_panel_board_config.hpp"

namespace esp_panel::board {

/**
 * @brief ESP 开发板的面板设备类
 *
 * 此类为开发板集成了 LCD、触摸、背光等独立驱动。
 * 它负责管理整个显示面板系统的生命周期，包括设备的创建、初始化、启动和删除。
 *
 * 使用示例：
 * @code
 * // 使用默认配置（需要通过 menuconfig 或头文件配置默认开发板）
 * esp_panel::board::Board board;
 * board.init();
 * board.begin();
 *
 * // 获取设备并使用
 * auto lcd = board.getLCD();
 * lcd->colorBarTest();
 * @endcode
 */
class Board {
public:
    /**
     * @brief 开发板状态枚举
     */
    enum class State : uint8_t {
        DEINIT = 0,    /*!< 开发板未初始化 */
        INIT,          /*!< 开发板已初始化（设备对象已创建） */
        BEGIN,         /*!< 开发板已启动（设备已配置并就绪） */
    };

    /**
     * @brief 默认构造函数，使用默认配置初始化开发板
     *
     * 如果没有提供默认配置，调用 `init()` 或 `begin()` 时会打印错误信息。
     * 提供默认配置有三种方式：
     * 1. 使用 `esp_panel_board_supported_conf.h` 文件启用支持的开发板
     * 2. 使用 `esp_panel_board_custom_conf.h` 文件定义自定义开发板
     * 3. 使用 menuconfig 启用支持的开发板或定义自定义开发板
     *
     * @note 默认配置通过编译时选项确定，需要在编译前配置
     */
    Board();

    /**
     * @brief 使用配置构造
     *
     * @param[in] config 开发板配置结构
     *
     * @note 此构造函数允许直接传入配置，不依赖默认配置
     */
    Board(const BoardConfig &config): _config(config) {}

    /**
     * @brief 析构函数
     *
     * 自动释放所有设备资源
     */
    ~Board();

    /**
     * @brief 从外部配置 IO 扩展器
     *
     * 允许在开发板配置之外，手动配置一个 IO 扩展器实例。
     * 这在使用外部 IO 扩展器或需要特殊配置时很有用。
     *
     * @param[in] expander IO 扩展器实例指针
     * @return 如果成功则返回 `true`，否则返回 `false`
     * @note 此函数应在 `init()` 之前调用
     * @note 传入的 IO 扩展器实例将在开发板删除时一起释放
     */
    bool configIO_Expander(drivers::IO_Expander *expander);

    /**
     * @brief 为特定阶段配置回调函数
     *
     * 允许在初始化和启动的各个阶段执行自定义代码。
     * 可用于执行额外的初始化、日志记录等操作。
     *
     * @param[in] type 回调类型（如初始化前、初始化后等）
     * @param[in] callback 回调函数
     * @return 如果成功则返回 `true`，否则返回 `false`
     *
     * @note 回调函数将在指定阶段被自动调用
     */
    bool configCallback(board::BoardConfig::StageCallbackType type, BoardConfig::FunctionStageCallback callback);

    /**
     * @brief 初始化面板设备
     *
     * 根据配置创建 LCD、触摸、背光等设备对象。
     * 创建顺序为：`LCD -> 触摸 -> 背光 -> IO 扩展器`
     *
     * 此阶段仅创建设备对象，不进行实际的硬件初始化。
     *
     * @return 如果成功则返回 `true`，否则返回 `false`
     *
     * @note 必须在调用 `begin()` 之前调用此函数
     * @note 如果设备创建失败，会打印错误信息并返回 false
     */
    bool init();

    /**
     * @brief 启动面板设备
     *
     * 按以下顺序初始化并配置所有启用的设备：`IO 扩展器 -> LCD -> 触摸 -> 背光`
     *
     * 此阶段执行实际的硬件初始化和配置。
     *
     * @return 如果成功则返回 `true`，否则返回 `false`
     * @note 如果尚未初始化，将自动调用 `init()`
     * @note 启动完成后，所有设备将处于就绪状态，可以正常使用
     */
    bool begin();

    /**
     * @brief 删除面板设备并释放资源
     *
     * 按以下顺序释放所有设备实例：`背光 -> LCD -> 触摸 -> IO 扩展器`
     *
     * @return 如果成功则返回 `true`，否则返回 `false`
     * @note 调用此函数后，开发板返回到未初始化状态
     * @note 此函数会安全地释放所有资源，即使某些设备初始化失败
     */
    bool del();

    /**
     * @brief 检查当前状态是否大于或等于给定状态
     *
     * 用于判断开发板是否已达到特定的初始化阶段。
     *
     * @param[in] state 要比较的状态
     * @return 如果当前状态 >= 给定状态则返回 `true`
     *
     * 示例：
     * @code
     * if (board.isOverState(Board::State::BEGIN)) {
     *     // 开发板已完全启动
     * }
     * @endcode
     */
    bool isOverState(State state)
    {
        return (this->_state >= state);
    }

    /**
     * @brief 获取 LCD 驱动实例
     *
     * @return LCD 驱动实例指针，如果 LCD 未启用或未初始化则返回 `nullptr`
     *
     * @note 返回的指针在开发板生命周期内始终有效
     * @note 可以通过此指针访问 LCD 的所有功能
     */
    drivers::LCD *getLCD()
    {
        return _lcd_device.get();
    }

    /**
     * @brief 获取触摸驱动实例
     *
     * @return 触摸驱动实例指针，如果触摸未启用或未初始化则返回 `nullptr`
     *
     * @note 返回的指针在开发板生命周期内始终有效
     * @note 可以通过此指针读取触摸事件和坐标
     */
    drivers::Touch *getTouch()
    {
        return _touch_device.get();
    }

    /**
     * @brief 获取背光驱动实例
     *
     * @return 背光驱动实例指针，如果背光未启用或未初始化则返回 `nullptr`
     *
     * @note 返回的指针在开发板生命周期内始终有效
     * @note 可以通过此指针控制背光亮度和开关
     */
    drivers::Backlight *getBacklight()
    {
        return _backlight.get();
    }

    /**
     * @brief 获取 IO 扩展器驱动实例
     *
     * @return IO 扩展器驱动实例指针，如果 IO 扩展器未启用或未初始化则返回 `nullptr`
     *
     * @note 返回的指针在开发板生命周期内始终有效
     * @note 可以通过此指针控制 IO 扩展器的 GPIO
     */
    drivers::IO_Expander *getIO_Expander()
    {
        return _io_expander.get();
    }

    /**
     * @brief 获取当前开发板配置
     *
     * @return 当前开发板配置的引用
     *
     * @note 可以通过此引用读取开发板的完整配置信息
     */
    const BoardConfig &getConfig() const
    {
        return _config;
    }

    /**
     * @brief 向后兼容的别名
     * @deprecated 请使用 `configIO_Expander()`
     */
    [[deprecated("Use `configIO_Expander()` instead")]]
    bool configExpander(drivers::IO_Expander *expander)
    {
        return configIO_Expander(expander);
    }

    /**
     * @brief 向后兼容的别名
     * @deprecated 请使用 `getLCD()`
     */
    [[deprecated("Use `getLCD()` instead")]]
    drivers::LCD *getLcd()
    {
        return getLCD();
    }

    /**
     * @brief 向后兼容的别名
     * @deprecated 请使用 `getIO_Expander()->getBase()`
     */
    [[deprecated("Use `getIO_Expander()->getBase()` instead")]]
    esp_expander::Base *getExpander()
    {
        return (getIO_Expander() == nullptr) ? nullptr : getIO_Expander()->getBase();
    }

    /**
     * @brief 向后兼容的别名
     * @deprecated 请使用 `getLCD()->getFrameWidth()`
     */
    [[deprecated("Use `getLCD()->getFrameWidth()` instead")]]
    int getLcdWidth()
    {
        return (getLCD() != nullptr) ? getLCD()->getFrameWidth() : -1;
    }

    /**
     * @brief 向后兼容的别名
     * @deprecated 请使用 `getLCD()->getFrameHeight()`
     */
    [[deprecated("Use `getLCD()->getFrameHeight()` instead")]]
    int getLcdHeight()
    {
        return (getLCD() != nullptr) ? getLCD()->getFrameHeight() : -1;
    }

private:
    /**
     * @brief 设置当前开发板状态
     *
     * @param[in] state 要设置的新状态
     */
    void setState(State state)
    {
        _state = state;
    }

    /**
     * @brief 检查是否使用 LCD
     *
     * @return 如果使用 LCD 则返回 `true`，否则返回 `false`
     *
     * @note 通过检查配置中是否包含 LCD 配置来判断
     */
    bool isLCD_Used()
    {
        return _config.lcd.has_value();
    }

    /**
     * @brief 检查是否使用触摸
     *
     * @return 如果使用触摸则返回 `true`，否则返回 `false`
     *
     * @note 通过检查配置中是否包含触摸配置来判断
     */
    bool isTouchUsed()
    {
        return _config.touch.has_value();
    }

    /**
     * @brief 检查是否使用背光
     *
     * @return 如果使用背光则返回 `true`，否则返回 `false`
     *
     * @note 通过检查配置中是否包含背光配置来判断
     */
    bool isBacklightUsed()
    {
        return _config.backlight.has_value();
    }

    /**
     * @brief 检查是否使用 IO 扩展器
     *
     * @return 如果使用 IO 扩展器则返回 `true`，否则返回 `false`
     *
     * @note 通过检查配置中是否包含 IO 扩展器配置来判断
     */
    bool isIO_ExpanderUsed()
    {
        return _config.io_expander.has_value();
    }

    BoardConfig _config = {};                /*!< 开发板配置 */
    bool _use_default_config = false;       /*!< 是否使用默认配置标志 */
    State _state = State::DEINIT;          /*!< 当前开发板状态 */
    std::shared_ptr<drivers::Bus> _lcd_bus = nullptr;      /*!< LCD 总线实例 */
    std::shared_ptr<drivers::LCD> _lcd_device = nullptr;    /*!< LCD 设备实例 */
    std::shared_ptr<drivers::Backlight> _backlight = nullptr; /*!< 背光设备实例 */
    std::shared_ptr<drivers::Bus> _touch_bus = nullptr;    /*!< 触摸总线实例 */
    std::shared_ptr<drivers::Touch> _touch_device = nullptr;  /*!< 触摸设备实例 */
    std::shared_ptr<drivers::IO_Expander> _io_expander = nullptr; /*!< IO 扩展器实例 */
};

} // namespace esp_panel

/**
 * @brief 向后兼容的别名
 * @deprecated 请使用 `esp_panel::board::Board`
 */
using ESP_Panel [[deprecated("Use `esp_panel::board::Board` instead")]] = esp_panel::board::Board;
