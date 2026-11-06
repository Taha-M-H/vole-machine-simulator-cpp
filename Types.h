#ifndef TYPES_H
#define TYPES_H
#include <cstdint>

enum class StepResult {
    OK,
    HALTED,
    INVALID_INSTRUCTION,
    INVALID_BRANCH_TARGET
};

enum class LoadResult {
    OK,
    FILE_ERROR,
    ODD_ADDRESS,
    TOO_LARGE
};

enum class Opcode : uint8_t {
    LOAD_MEM  = 0x1,
    LOAD_VAL  = 0x2,
    STORE     = 0x3,
    MOVE      = 0x4,
    ADD_INT   = 0x5,
    ADD_FLOAT = 0x6,
    BIT_OR    = 0x7,
    BIT_AND   = 0x8,
    BIT_XOR   = 0x9,
    ROTATE    = 0xA,
    JUMP      = 0xB,
    HALT      = 0xC,
    INVALID   = 0xFF,
};


#endif
