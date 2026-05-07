# 注册组件，指定源文件和依赖关系
idf_component_register(SRCS "main.cpp"
                    INCLUDE_DIRS "."                          # 头文件搜索路径
                    REQUIRES
                    "driver"
                    "WS2812B"
                    "ST7796_User"
                    "lvgl_v8_port"
                    "espressif__esp32_display_panel"
                    "GUI_LVGL"
                    "app_logic"
                    "WIFI_User"
                    "SG90_User"
                    "ADC_User"
                    "NOW_User"
                    "PCF8575_User")              # 依赖自定义组件

# 禁用缺失字段初始化器的警告（LVGL 相关代码中可能存在此情况）
target_compile_options(${COMPONENT_LIB} PRIVATE -Wno-missing-field-initializers)
