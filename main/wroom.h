//
// Created by isaak on 2026-12-09.
//

#ifndef BILLATRONIC_WROOM_H
#define BILLATRONIC_WROOM_H
#include "keypad.h"

///
/// The app_main for the WROOM board.
/// The WROOM board polls the membrane keyboard and get the pressed char.
/// After it sends the encrypted string that was pressed out by the user.
///
void app_main(void);

///
/// This initializes the keyboard for the WROOM board by giving the wiring specification for the struct.
///
/// @param init The keypad we want to initalize for the WROOM board
void keypad_config(keypad_t *init);
#endif //BILLATRONIC_WROOM_H
