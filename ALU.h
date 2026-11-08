#ifndef ALU_H
#define ALU_H
#include <cstdint>

class ALU {
    public:
        uint8_t addInt(uint8_t a, uint8_t b);
        uint8_t addFloat(uint8_t a, uint8_t b);
        uint8_t bitwiseAND(uint8_t a, uint8_t b);
        uint8_t bitwiseOR(uint8_t a, uint8_t b);
        uint8_t bitwiseXOR(uint8_t a, uint8_t b);
        uint8_t rotateRight(uint8_t val, uint8_t steps);




};

#endif
