# 收集 GUI_LVGL 下的所有 .c 文件
file(GLOB GUI_LVGL_SOURCES "custom/*.c" "generated/*.c" "generated/guider_fonts/*.c" "generated/images/*.c")

idf_component_register(
    SRCS ${GUI_LVGL_SOURCES}
    INCLUDE_DIRS "." "generated" "generated/guider_fonts" "generated/images" "custom"
    REQUIRES
        "driver"
        "espressif__esp32_display_panel"
        "lvgl__lvgl"
        "lvgl_v8_port"
        "app_logic"
        "WIFI_User"
        "ST7796_User"
        "NOW_User"
)

# 定义宏,使 GUI Guider 生成的代码使用 #include "lvgl.h" 而不是 #include "lvgl/lvgl.h"
target_compile_definitions(${COMPONENT_LIB} PUBLIC LV_LVGL_H_INCLUDE_SIMPLE)

# 定义字体宏，确保字体被编译
target_compile_definitions(${COMPONENT_LIB} PUBLIC LV_FONT_SOURCEHANSERIFSC_REGULAR_18=1)

# 定义 LVGL 版本宏，确保字体结构体正确
target_compile_definitions(${COMPONENT_LIB} PUBLIC LVGL_VERSION_MAJOR=8)

# 禁用缺失字段初始化器的警告
target_compile_options(${COMPONENT_LIB} PRIVATE -Wno-missing-field-initializers)

# 禁用格式化字符串警告
target_compile_options(${COMPONENT_LIB} PRIVATE "-Wno-format")
