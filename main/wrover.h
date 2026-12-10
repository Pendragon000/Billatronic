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
/// Structure pour aider à gérer la LED allumée.
///
typedef struct {
    /// La LED allumée.
    led_t * led;
    /// Le moment (en microsecondes depuis le démarrage) où la LED doit être éteinte.
    int64_t end;
} timer_helper_t;

///
/// Le point d'entrée pour le ESP WROVER
/// Le ESP WROVER reçoit et décrypte le packet envoyée par le ESP WROOM
/// Ensuite, allume la led selon si la réponse est celle attendu
///
void wrover_main(void);
#endif //BILLATRONIC_WROVER_H
