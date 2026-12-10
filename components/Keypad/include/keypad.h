//
// Created by isaaf on 9/25/2026.
//

#ifndef KEYPAD_H
#define KEYPAD_H
#include "driver/gpio.h"

/// La structure représentant les GPIO branchés au clavier.
typedef struct {
    /// Les GPIO connectés aux rangées.
    gpio_num_t rows[4];
    /// Les GPIO connectés aux colonnes.
    gpio_num_t cols[4];
} keypad_t;

///
/// Initialise le clavier à membrane : les rangés sont configurées en sortie et les colonnes en entrée.
///
///
/// @param keypad Le clavier à initialiser
void keypad_init(keypad_t *keypad);

///
/// Sonde le clavier pour déterminer quel caractère est pressé.
///
/// @param keypad Le clavier à sonder
/// @return Le caractère pressé, ou '\0' si aucune touche n'est pressée.
char keypad_read(keypad_t *keypad);
#endif //KEYPAD_H
