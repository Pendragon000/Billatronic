#include "encryption.h"
#include "ism3.h"
#include "keypad.h"
#include "esp_log.h"
#include "led.h"
#include "encryption.h"
#define TAG "billatronic"
#define MDP "1234"
#define GREEN_LED_PIN GPIO_NUM_4
#define RED_LED_PIN GPIO_NUM_15

static ism3_t ism3;

static keypad_t keypad;

void keypad_config(keypad_t *init);

void start_ism3(char esp_type[]);

void app_main_wrover(void) {
    // Set up
    start_ism3("WROVER");

    led_t green = led_init(GREEN_LED_PIN);
    led_set(&green, false);

    led_t red = led_init(RED_LED_PIN);
    led_set(&red, false);

    // Recieve loop
    ESP_LOGI( TAG, "Listening..." );

    ism3_rx_start(&ism3);
    uint32_t ok = 0, disc = 0;
    uint8_t rx_buf[ ISM3_PACKET_LEN + 1 ] = { 0 };   // +1 for a guaranteed terminator
    uint8_t rx_len = 0;
    while (1) {
        uint8_t n = 0; uint32_t irq = 0;
        err_t result = ism3_poll_packet( &ism3, rx_buf, &n, &irq );
        if ( ISM3_OK == result )
        {
            rx_buf[ rx_len ] = '\0';
            ESP_LOGI( TAG, "Received: %s", (char *) rx_buf );
            char *msg = decrypt((char *) rx_buf);
            if (strcmp((char *)rx_buf, MDP) == 0) {
                led_set(&green, true);
                // TODO: speaker sound with light
                vTaskDelay( 1500 / portTICK_PERIOD_MS );
                led_set(&green, false);
            }
            else {
                led_set(&red, true);
                // TODO: speaker sound with light
                vTaskDelay( 1500 / portTICK_PERIOD_MS );
                led_set(&red, false);
            }
        }
        else if (ISM3_ERROR == result) {
            disc++;
            ESP_LOGW( TAG, "DISC irq=0x%08lx (ok=%lu disc=%lu)", irq, ok, disc );
        }
        vTaskDelay( 100 / portTICK_PERIOD_MS );
    }

}
void app_main_wroom(void) {
    start_ism3("WROOM");
    keypad_config(&keypad);
    // Transmit loop
    uint8_t msg[ ISM3_PACKET_LEN ] = "1234";

    while ( 1 )
    {
        char c = keypad_read(&keypad);
        ESP_LOGI( TAG, "Char detecter sur le keypad : %c", c );

        ESP_LOGI(TAG, "Transmitting msg");
        err_t r = ism3_transmit_packet( &ism3, msg, sizeof(msg) );
        ESP_LOGI( TAG, "TX result=%d", r );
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

void start_ism3(char esp_type[]) {
    ism3_cfg_t cfg;
    ism3_cfg_setup(&cfg, esp_type);

    if ( ISM3_OK != ism3_init( &ism3, &cfg ) ) { ESP_LOGE( TAG, "init failed\n"); return; }
    if ( ISM3_OK != ism3_default_cfg( &ism3 ) ) { ESP_LOGE( TAG, "radio config failed\n"); return; }
    if ( ISM3_OK != ism3_check_communication( &ism3 ) ) { ESP_LOGE( TAG, "Chip not responding over SPI!" ); return;}
}
char * trim(char * str) {
    char * result = "";
    for ( int i = 0; i < strlen(str); i++ ) {

    }
    return result;
}
void keypad_config(keypad_t *init) {
    init->rows[0] = GPIO_NUM_4;
    init->rows[1] = GPIO_NUM_16;
    init->rows[2] = GPIO_NUM_17;
    init->rows[3] = GPIO_NUM_21;

    init->cols[0] = GPIO_NUM_4;    // was 5
    init->cols[1] = GPIO_NUM_16;   // was 18
    init->cols[2] = GPIO_NUM_17;
    init->cols[3] = GPIO_NUM_21;
    keypad_init(&keypad);
}
