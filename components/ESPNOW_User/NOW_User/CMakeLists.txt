idf_component_register(
    SRCS "NOW_User.c"
    INCLUDE_DIRS "include"
    REQUIRES "driver" "esp_wifi" "esp_timer" "ARM_Driver"
)
