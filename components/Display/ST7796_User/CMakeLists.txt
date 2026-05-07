idf_component_register(
    SRCS "ST7796_User.cpp"
    INCLUDE_DIRS "include"
    REQUIRES "espressif__esp32_display_panel" "driver"
)

# 设置 C++ 标准
target_compile_options(${COMPONENT_LIB}
    PRIVATE
        $<$<COMPILE_LANGUAGE:CXX>:-std=gnu++17>
)
