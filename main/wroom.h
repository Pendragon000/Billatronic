//
// Created by isaak on 2026-12-09.
//

#ifndef BILLATRONIC_WROOM_H
#define BILLATRONIC_WROOM_H
#include "keypad.h"

///
/// Le point d'entrée pour l'ESP WROOM.
/// L'ESP sonde le clavier à membrane et garde les touches pressées dans une chaîne de caractères.
/// Ensuite, il chiffre le message et l'envoie à l'ESP WROVER.
///
void wroom_main(void);

///
/// Initialise le clavier à membrane avec les GPIO choisis pour l'ESP WROOM.
///
/// @param init Le clavier à membrane qu'on veut initialiser
void keypad_config(keypad_t *init);

///
/// Réinitialise la chaîne de caractères générée par les entrées du clavier.
///
/// @param str La chaîne créée à partir du clavier à membrane
/// @param index Le pointeur vers l'index utilisé pour générer la chaîne
/// @param len La longueur de la chaîne
void clear_string(uint8_t *str, uint8_t * index,size_t len);
#endif //BILLATRONIC_WROOM_H
