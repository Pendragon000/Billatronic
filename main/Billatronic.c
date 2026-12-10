#include "encryption.h"
#include "ism3.h"
#include "keypad.h"
#include "esp_log.h"
#include "led.h"
#define TAG "billatronic"
#define MDP "45131914"
#define GREEN_LED_PIN GPIO_NUM_4
#define RED_LED_PIN GPIO_NUM_15
#define LED_ON_MS 5000000
static ism3_t ism3;

static keypad_t keypad;

typedef struct {
    led_t * led;
    int64_t end;
} timer_helper_t;

void keypad_config(keypad_t *init);

void app_main_wrover(void) {
    // Set up
    start_ism3("WROVER", &ism3);
    timer_helper_t timer = {
        NULL,
        0
    };

    // TODO: Speaker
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
            ESP_LOGI( TAG, "Received decrypted msg: %s", decrypted_msg );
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
void app_main_wroom(void) {
    start_ism3("WROOM", &ism3);
    keypad_config(&keypad);
    // Transmit loop
    uint8_t msg[ MAX_MESSAGE_LENGTH ];

    char old = '\0';
    uint8_t i = 0;

    while ( 1 )
    {
        char c = keypad_read(&keypad);

        if (c != '\0' && c != old) {
            ESP_LOGI( TAG, "Char detecter sur le keypad : %c", c );
            switch ( c ) {
                case '*':

                    ESP_LOGI(TAG, "Resseting string");

                    i = 0;
                    break;
                case '#':

                    ESP_LOGI(TAG, "Transmitting msg");
                    uint8_t encrypted_msg[64];
                    encrypt( msg, encrypted_msg);
                    ESP_LOG_BUFFER_HEX(TAG, encrypted_msg, 64);
                    err_t r = ism3_transmit_packet( &ism3, encrypted_msg, 64 );

                    ESP_LOGI( TAG, "TX result=%d", r );

                    i = 0;
                    break;
                default:
                    if (MAX_MESSAGE_LENGTH - 1 <= i) {
                        i = 0;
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

void start_esp(char type[]) {
    if (strcmp(type, "WROVER") == 0) {
        app_main_wrover();
    }
    else if (strcmp(type, "WROOM") == 0) {
        app_main_wroom();
    }
}

void app_main(void)
{
    start_esp("WROVER");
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
