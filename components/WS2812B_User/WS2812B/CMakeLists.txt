idf_component_register(SRCS "WS2812B.c"
                    INCLUDE_DIRS "include"
                    REQUIRES
                    "driver"
                    "espressif__led_strip")
