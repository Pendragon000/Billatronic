//
// Created by isaaf on 10/9/2026.
//

#include "encryption.h"
#include <stdlib.h>
#include <string.h>
#include <time.h>

#include "esp_log.h"
#include "psa/crypto.h"

static char * TAG = "Encryption";
// SEED: Static seed used for encryption
static const uint8_t SEED[] = {
    0x31,0x92,0xdf,0x2e,0xa7,0x7a,0x7c,0x8f,
    0xf3,0x83,0x2c,0x2a,0x58,0x5d,0xfa,0x1b
};

// MAC_KEY : Clée utilisée pour créer la signature MAC qui empêche de modifier le paquet
static uint8_t MAC_KEY[] = {
    0xa7,0x54,0x2e,0x79,0x06,0x22,0xe8,0x44,
    0x0f,0x7d,0xfc,0x76,0x08,0xf5,0xb1,0xc6
};

// COUNTER: The counter that changes with every packet stopping simple replay attacks
static uint32_t COUNTER = 100;

static void bit_rolling(uint8_t in[], uint8_t out[], size_t len, uint32_t seed, bool is_encrypt);

static void xor(uint8_t in[], uint8_t out[], size_t len, uint32_t seed);

uint32_t derive_seed_hmac(const uint8_t key[16], uint32_t counter)
{
    static bool psa_ready = false;
    if (!psa_ready) {
        if (psa_crypto_init() != PSA_SUCCESS) return 0;
        psa_ready = true;
    }

    uint8_t msg[4] = { counter >> 24, counter >> 16, counter >> 8, counter };
    uint8_t mac[PSA_HMAC_MAX_HASH_BLOCK_SIZE > 32 ? 32 : 32];
    size_t mac_len = 0;

    psa_key_attributes_t attr = PSA_KEY_ATTRIBUTES_INIT;
    psa_set_key_type(&attr, PSA_KEY_TYPE_HMAC);
    psa_set_key_usage_flags(&attr, PSA_KEY_USAGE_SIGN_MESSAGE);
    psa_set_key_algorithm(&attr, PSA_ALG_HMAC(PSA_ALG_SHA_256));

    psa_key_id_t id;
    if (psa_import_key(&attr, key, 16, &id) != PSA_SUCCESS) return 0;

    psa_status_t st = psa_mac_compute(id, PSA_ALG_HMAC(PSA_ALG_SHA_256),
                                      msg, sizeof msg, mac, sizeof mac, &mac_len);
    psa_destroy_key(id);
    if (st != PSA_SUCCESS || mac_len < 4) return 0;

    return ((uint32_t)mac[0] << 24) | ((uint32_t)mac[1] << 16) |
           ((uint32_t)mac[2] << 8)  |  mac[3];
}

///
/// will increment the counter before each package are encrypted
///
static void increment_counter() {
    COUNTER++;
}

void encrypt(uint8_t in[MAX_MESSAGE_LENGTH], uint8_t out[64]) {
    memset(out, 0, 64);
    increment_counter();

    uint32_t new_seed = derive_seed_hmac(SEED, COUNTER);

    memcpy(out, &COUNTER, sizeof(uint32_t));

    uint8_t xored_msg[MAX_MESSAGE_LENGTH];
    memset(xored_msg, 0, MAX_MESSAGE_LENGTH);

    xor(in, xored_msg, MAX_MESSAGE_LENGTH, new_seed);

    uint8_t rolled_msg[MAX_MESSAGE_LENGTH];
    memset(rolled_msg, 0, MAX_MESSAGE_LENGTH);

    bit_rolling(xored_msg, rolled_msg, MAX_MESSAGE_LENGTH, new_seed, true);
    memcpy(&out[4], rolled_msg, MAX_MESSAGE_LENGTH);

    if (!mac_compute(out, &out[56])) {
        memset(out, 0, 64);
        ESP_LOGE(TAG, "Problème lors de la signature MAC");
    }
}

void decrypt(uint8_t in[64], uint8_t out[MAX_MESSAGE_LENGTH]) {
    memset(out, 0, 64);

    // Verifies package hasn't been tampered with
    if (!mac_verify(in,&in[56])) {
        ESP_LOGE(TAG, "decrypt: Mauvaise signature!");
        return;
    }

    uint32_t counter;
    memcpy(&counter, &in[0], sizeof(uint32_t));

    // if the counter is older or hasn't changed package is refused
    if (counter <= COUNTER) {
        ESP_LOGE(TAG, "decrypt: Mauvais compteur!");
        return;
    }

    // Updates counter after recieve
    COUNTER = counter;

    uint32_t new_seed = derive_seed_hmac(SEED, COUNTER);

    uint8_t unrolled_msg[MAX_MESSAGE_LENGTH];
    memset(unrolled_msg, 0, MAX_MESSAGE_LENGTH);

    bit_rolling(&in[4], unrolled_msg, MAX_MESSAGE_LENGTH, new_seed, false);

    uint8_t unxored_msg[MAX_MESSAGE_LENGTH];
    memset(unxored_msg, 0, MAX_MESSAGE_LENGTH);

    xor(unrolled_msg, unxored_msg, MAX_MESSAGE_LENGTH, new_seed);

    memcpy(out, unxored_msg, MAX_MESSAGE_LENGTH);
}
static void xor(uint8_t in[], uint8_t out[], size_t len, uint32_t seed) {
    for (uint8_t i = 0; i < len; i++) {
        out[i] = in[i] ^ seed;
    }
}

static uint8_t rotl8(uint8_t x, unsigned n) {
    n &= 7;
    return (uint8_t)((x << n) | (x >> ((8 - n) & 7)));
}

static uint8_t rotr8(uint8_t x, unsigned n) {
    n &= 7;
    return (uint8_t)((x >> n) | (x << ((8 - n) & 7)));
}

static void bit_rolling(uint8_t in[], uint8_t out[], size_t len, uint32_t seed, bool is_encrypt) {
    unsigned r  = (seed >> 8) & 7;
    for (uint8_t i = 0; i < len; i++) {
        if (is_encrypt) {
            out[i] = rotl8(in[i], r);
        }
        else {
            out[i] = rotr8(in[i], r);
        }
    }
}

static bool psa_init_once(void)
{
    static bool ready = false;
    if (!ready) {
        if (psa_crypto_init() != PSA_SUCCESS) return false;
        ready = true;
    }
    return true;
}

// Importe la clé dans PSA (retourne true si ok)
static bool mac_key_import(psa_key_id_t *id)
{
    if (!psa_init_once()) return false;

    psa_key_attributes_t attr = PSA_KEY_ATTRIBUTES_INIT;
    psa_set_key_type(&attr, PSA_KEY_TYPE_HMAC);
    psa_set_key_usage_flags(&attr, PSA_KEY_USAGE_SIGN_MESSAGE | PSA_KEY_USAGE_VERIFY_MESSAGE);
    psa_set_key_algorithm(&attr, MAC_ALG);

    return psa_import_key(&attr, MAC_KEY, sizeof MAC_KEY, id) == PSA_SUCCESS;
}

static bool mac_compute(const uint8_t *data, uint8_t mac[MAC_LEN])
{
    psa_key_id_t id;
    if (!mac_key_import(&id)) return false;

    size_t out_len = 0;
    psa_status_t st = psa_mac_compute(id, MAC_ALG, data, MAC_INPUT_LEN,
                                      mac, MAC_LEN, &out_len);
    psa_destroy_key(id);
    return st == PSA_SUCCESS && out_len == MAC_LEN;
}


static bool mac_verify(const uint8_t *data, const uint8_t mac[MAC_LEN])
{
    psa_key_id_t id;
    if (!mac_key_import(&id)) return false;

    psa_status_t st = psa_mac_verify(id, MAC_ALG, data, MAC_INPUT_LEN, mac, MAC_LEN);
    psa_destroy_key(id);
    return st == PSA_SUCCESS;
}