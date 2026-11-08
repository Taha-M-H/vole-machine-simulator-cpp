#include "ALU.h"

uint8_t ALU::addInt(uint8_t a, uint8_t b) {
    return a + b;
}

uint8_t ALU::addFloat(uint8_t a, uint8_t b) {
    uint8_t signA = (a >> 7) & 0x01;
    uint8_t expA  = (a >> 4) & 0x07;
    uint8_t mantA = a & 0x0F;

    uint8_t signB = (b >> 7) & 0x01;
    uint8_t expB  = (b >> 4) & 0x07;
    uint8_t mantB = b & 0x0F;

    if (expA == 0 && mantA == 0) return b;
    if (expB == 0 && mantB == 0) return a;

    uint8_t expResult = expA;
    if (expA > expB) {
        uint8_t diff = expA - expB;
        mantB >>= diff;
    } else if (expB > expA) {
        uint8_t diff = expB - expA;
        mantA >>= diff;
        expResult = expB;
    }
    uint8_t signResult = signA;
    int mantResult = 0;

    if (signA == signB) {
        mantResult = mantA + mantB;
    } else {
        if (mantA >= mantB) {
            mantResult = mantA - mantB;
            signResult = signA;
        } else {
            mantResult = mantB - mantA;
            signResult = signB;
        }
    }

    if (mantResult == 0) return 0;

    while (mantResult >= 16) {
        mantResult >>= 1;
        expResult++;
    }

    return (signResult << 7) | ((expResult & 0x07) << 4) | (mantResult & 0x0F);
}

uint8_t ALU::bitwiseAND(uint8_t a, uint8_t b) {
    return a & b;
}

uint8_t ALU::bitwiseOR(uint8_t a, uint8_t b) {
    return a | b;
}

uint8_t ALU::bitwiseXOR(uint8_t a, uint8_t b) {
    return a ^ b;
}

uint8_t ALU::rotateRight(uint8_t val, uint8_t steps) {
    steps = steps % 8;
    if (steps == 0) return val;
    return (val >> steps) | (val << (8 - steps));
}