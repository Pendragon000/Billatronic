//
// Created by isaak on 2026-12-09.
//

#include "wroom.h"
#include <stdint.h>
#include "encryption.h"
#include "esp_log.h"
#include "esp_log_buffer.h"
#include "ism3.h"


static ism3_t ism3;
static keypad_t keypad;
static char * TAG = "Wroom";

void wroom_main(void) {
    start_ism3("WROOM", &ism3);
    keypad_config(&keypad);

    uint8_t msg[ MAX_MESSAGE_LENGTH ];
    char old = '\0';
    uint8_t i = 0;

    while ( 1 )
    {
        char c = keypad_read(&keypad);

        if (c != '\0' && c != old) {
            ESP_LOGI( TAG, "Char detecter sur le clavier : %c", c );
            switch ( c ) {
                case '*':

                    ESP_LOGI(TAG, "Réinitialize la string");
                    clear_string(msg, &i, MAX_MESSAGE_LENGTH);
                    break;
                case '#':

                    ESP_LOGI(TAG, "Encryption de la string : %s", msg);
                    uint8_t encrypted_msg[64];
                    encrypt( msg, encrypted_msg);

                    ESP_LOGI(TAG, "Transmission du packet encrypté :");
                    ESP_LOG_BUFFER_HEX(TAG, encrypted_msg, 64);
                    err_t r = ism3_transmit_packet( &ism3, encrypted_msg, 64 );
                    ESP_LOGI( TAG, "TX result=%d", r );

                    clear_string(msg, &i, MAX_MESSAGE_LENGTH);
                    break;
                default:
                    if (MAX_MESSAGE_LENGTH - 1 <= i) {

                        clear_string(msg, &i, MAX_MESSAGE_LENGTH);
                    }

                    msg[i] = c;
                    i++;
                    msg[i] = '\0';

                    ESP_LOGI( TAG, "Modifier la string: %s", msg );

                    break;
            }
        }

        old = c;

        vTaskDelay( 100 / portTICK_PERIOD_MS );
    }
}

void clear_string(uint8_t *str, uint8_t * index,size_t len) {
    memset(str,0,len);
    * index = 0;
}

void keypad_config(keypad_t *init) {
    init->cols[0] = GPIO_NUM_22;
    init->cols[1] = GPIO_NUM_23;
    init->cols[2] = GPIO_NUM_25;
    init->cols[3] = GPIO_NUM_26;

    init->rows[0] = GPIO_NUM_4;    // was 5
    init->rows[1] = GPIO_NUM_16;   // was 18
    init->rows[2] = GPIO_NUM_17;
    init->rows[3] = GPIO_NUM_21;
    keypad_init(&keypad);
}
