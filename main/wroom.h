//
// Created by isaak on 2026-12-09.
//

#ifndef BILLATRONIC_WROOM_H
#define BILLATRONIC_WROOM_H
#include "keypad.h"

///
/// Le point d'entré pour le ESP WROOM.
/// Le ESP "poll" le clavier à membrane et garde les pesées dans une string
/// Après le ESP encrypte le message et l'envoye au ESP WROVER
///
void wroom_main(void);

///
/// Initialise le clavier à membrane avec le GPIO choisie pour le ESP WROOM.
///
/// @param init Le clavier à membrane qu'on veux initialisé
void keypad_config(keypad_t *init);

///
/// Réinitialize la string générée par les entrées du clavier
///
/// @param str La string créer à partir du clavier à membrane
/// @param index Le pointeur de l'index utilisée pour générer la string
/// @param len La longueur de la string
void clear_string(uint8_t *str, uint8_t * index,size_t len);
#endif //BILLATRONIC_WROOM_H
