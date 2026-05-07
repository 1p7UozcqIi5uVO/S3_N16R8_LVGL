idf_component_register(SRCS "WIFI_User.c"
                    INCLUDE_DIRS "include"
                    REQUIRES "driver" "esp_wifi" "esp_netif" "lwip" "freertos" "esp_event" "esp_system" "nvs_flash" "esp_timer")
