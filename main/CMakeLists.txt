
set(srcs "main.c"
        "gap_svc.c"
        "gatt_svc.c")

set(include_dirs ".")

if(CONFIG_APP_LED_V1)
    list(APPEND include_dirs "./led-v1")
    file(GLOB led_files "./led-v1/*.c")
    list(APPEND srcs "${led_files}")
endif()

if(CONFIG_APP_LED_V2)
    list(APPEND include_dirs "./led-v2")
    file(GLOB led_files "./led-v2/*.c")
    list(APPEND srcs "${led_files}")
endif()

if(CONFIG_APP_HEART_RATE)
    list(APPEND include_dirs "./heart_rate")
    file(GLOB heart_rate_files "./heart_rate/*.c")
    list(APPEND srcs "${heart_rate_files}")
endif()

idf_component_register(SRCS "${srcs}"
                       PRIV_REQUIRES bt nvs_flash esp_driver_gpio
                       INCLUDE_DIRS "${include_dirs}"
                    )
