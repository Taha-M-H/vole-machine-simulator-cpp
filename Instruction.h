#ifndef INSTRUCTION_H
#define INSTRUCTION_H
#include <cstdint>
#include "Types.h"

class Instruction {
    private:
        uint16_t raw = 0;
        Instruction(uint16_t raw);
    public:
        static Instruction decode(uint16_t  raw);
        bool     isValid()   const;
        Opcode   getOpcode() const;
        uint8_t  getR()      const;
        uint8_t  getS()      const;
        uint8_t  getT()      const;
        uint8_t  getXY()     const;
        uint16_t getRaw()    const;

};

#endif
