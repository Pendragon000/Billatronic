//
// Created by isaaf on 10/9/2026.
//

#include "encryption.h"
uint32_t seed = 123456;

// For future version with a rolling pin encryption
uint32_t clk_syncronization() {
    return seed;
}

char* encrypt(char msg[]) {
    seed = clk_syncronization();
    // TODO: XOR and Bitshift
    char* result = msg;
    return result;
}

char* decrypt(char msg[]) {
    seed = clk_syncronization();
    // TODO: XOR and Bitshift
    char* result = msg;
    return result;
}
