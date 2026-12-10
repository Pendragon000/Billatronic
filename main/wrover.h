//
// Created by isaak on 2026-12-09.
//

#ifndef BILLATRONIC_WROVER_H
#define BILLATRONIC_WROVER_H
#include <stdint.h>
#include "led.h"

#define MDP "45131914"
#define GREEN_LED_PIN GPIO_NUM_4
#define RED_LED_PIN GPIO_NUM_15
#define LED_ON_MS 5000000

///
/// Struct used to help with closing and opening led
///
typedef struct {
    /// The led that was turned ON
    led_t * led;
    /// The time in microseconds when the led needs to be closed
    int64_t end;
} timer_helper_t;

///
/// The main point of entry for the WROVER board
/// The WROVER board recieves and decrypts the message sent by the WROOM board
///
void wrover_main(void);
#endif //BILLATRONIC_WROVER_H
