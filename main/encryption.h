//
// Created by isaaf on 10/9/2026.
//

#ifndef ENCRYPTION_H
#define ENCRYPTION_H
#include <stdint.h>
#define MAX_MESSAGE_LENGTH 52
///
/// will increment the counter before each package are encrypted
///
static void increment_counter();

///
/// This generates a new seed using the original seed and the package counter.
/// This uses a simple hash algorithm to do so.
///
/// @return The new generated seed
uint32_t derive_seed_hmac(const uint8_t key[16], uint32_t counter);

///
/// Allows to decrypt the message using the homemade encryption algorythm
///
/// @param in The encrypted package
/// @param out The decrypted string
void decrypt(uint8_t in[64], uint8_t out[]);

///
/// Encrypts any message using the homemade encryption algorythm
///
/// @param in The unencrypted message
/// @param out The encrypted package
void encrypt(uint8_t in[MAX_MESSAGE_LENGTH], uint8_t out[64]);
#endif //ENCRYPTION_H

