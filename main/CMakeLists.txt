idf_component_register(
        SRCS "Billatronic.c" "encryption.c" "encryption.h" "wroom.c" "wroom.h" "wrover.c" "wrover.h"
        INCLUDE_DIRS "."
        REQUIRES driver esp_driver_gpio esp_driver_spi ism3 Keypad led mbedtls)

