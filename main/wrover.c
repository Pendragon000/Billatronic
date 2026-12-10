//
// Created by isaak on 2026-12-09.
//

#include "wrover.h"
#include "encryption.h"
#include "esp_log.h"
#include "ism3.h"

static ism3_t ism3;
static char * TAG = "Wrover";

void wrover_main(void) {
    // Set up
    start_ism3("WROVER", &ism3);
    timer_helper_t timer = {
        NULL,
        0
    };

    led_t green = led_init(GREEN_LED_PIN);
    led_set(&green, false);

    led_t red = led_init(RED_LED_PIN);
    led_set(&red, false);

    // Recieve loop
    ESP_LOGI( TAG, "Listening..." );

    ism3_rx_start(&ism3);
    uint8_t rx_buf[ 64 ] = { 0 };
    while ( 1 )
    {
        uint8_t n = 0; uint32_t irq = 0;
        memset( rx_buf, 0, sizeof rx_buf );
        err_t r = ism3_poll_packet( &ism3, rx_buf, &n, &irq );
        if ( r == ISM3_OK && esp_timer_get_time() >= timer.end ) {
            ESP_LOG_BUFFER_HEX(TAG, rx_buf, n);
            rx_buf[ n ] = '\0';
            uint8_t decrypted_msg[64] = {};
            decrypt( rx_buf, decrypted_msg);
            ESP_LOGI( TAG, "Message déchiffré reçu : %s", decrypted_msg );
            if ( strcmp( (char *) decrypted_msg, MDP ) == 0 && timer.end == 0 ) {
                led_set( &green, true );
                timer.end = esp_timer_get_time() + LED_ON_MS;
                timer.led = &green;
            }
            else {
                led_set( &red, true );
                timer.end = esp_timer_get_time() + LED_ON_MS;
                timer.led = &red;
            }
        }

        if (timer.end <= esp_timer_get_time() && timer.end != 0) {
            led_set( timer.led, false );
            timer.end = 0;
        }
    }
}
