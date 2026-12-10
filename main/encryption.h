//
// Created by isaaf on 10/9/2026.
//

#ifndef ENCRYPTION_H
#define ENCRYPTION_H
#include <stdint.h>
#define MAX_MESSAGE_LENGTH 52
#define MAC_LEN        8
#define MAC_INPUT_LEN  56
#define MAC_ALG PSA_ALG_TRUNCATED_MAC(PSA_ALG_HMAC(PSA_ALG_SHA_256), MAC_LEN)

///
/// Incrémente le compteur de paquets avant la génération d'un nouveau paquet.
///
static void increment_counter();

///
/// Génère une nouvelle graine de chiffrement à partir d'une clé statique et du compteur.
/// La graine est calculée avec un HMAC-SHA256, dont on garde les 4 premiers octets.
///
/// @param key La clé statique que les deux côtés se partagent (16 octets)
/// @param counter Le compteur de paquets qui change à chaque message
/// @return La graine de chiffrement nouvellement générée, ou 0 en cas d'erreur
uint32_t derive_seed_hmac(const uint8_t key[16], uint32_t counter);

///
/// Déchiffre un paquet de 64 octets.
/// Format du paquet : compteur (4 octets), message chiffré (52 octets), signature (8 octets).
///
/// @param in Le paquet chiffré de 64 octets
/// @param out Le message déchiffré (MAX_MESSAGE_LENGTH octets)
void decrypt(uint8_t in[64], uint8_t out[MAX_MESSAGE_LENGTH]);

///
/// Chiffre le message en un paquet de 64 octets.
/// Format du paquet : compteur (4 octets), message chiffré (52 octets), signature (8 octets).
///
/// @param in Le message à chiffrer (MAX_MESSAGE_LENGTH octets)
/// @param out Le paquet chiffré de 64 octets
void encrypt(uint8_t in[MAX_MESSAGE_LENGTH], uint8_t out[64]);

///
/// Génère la signature MAC d'un paquet.
///
/// @param data Le paquet à signer (seuls les MAC_INPUT_LEN premiers octets sont lus)
/// @param mac Le tampon où écrire le MAC (MAC_LEN octets)
/// @return true en cas de succès, false en cas d'erreur
static bool mac_compute(const uint8_t *data, uint8_t mac[MAC_LEN]);

///
/// Vérifie la signature MAC d'un paquet reçu.
///
/// @param data Le paquet reçu (seuls les MAC_INPUT_LEN premiers octets sont lus)
/// @param mac Le MAC reçu à comparer (MAC_LEN octets)
/// @return true si le MAC est valide, false sinon
static bool mac_verify(const uint8_t *data, const uint8_t mac[MAC_LEN]);
#endif //ENCRYPTION_H

