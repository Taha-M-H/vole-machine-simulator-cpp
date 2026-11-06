#include "Instruction.h"



Instruction::Instruction(uint16_t raw ):raw{raw}{}


Instruction Instruction::decode(uint16_t  raw)  {
      return Instruction(raw);
    }

bool     Instruction::isValid()   const{
      return (getOpcode() != Opcode::INVALID );
  }

Opcode   Instruction::getOpcode() const {
      uint8_t op_val = (raw >> 12) & 0xF;
      if (1 <= op_val && op_val <= 0xC) {
        return static_cast<Opcode>(op_val);
      }
      else {return Opcode::INVALID;}
    }

uint8_t  Instruction::getR()  const {
      if (getOpcode() == Opcode::MOVE) {
        uint8_t r = (raw >> 4) & 0xF;
        return r;
      }
      else {
        uint8_t r = (raw >> 8) & 0xF;
        return r;
      }

    }

uint8_t  Instruction::getS()      const {
      if (getOpcode() == Opcode::MOVE) {
        uint8_t s = (raw ) & 0xF;
        return s;
      }
      else {
         uint8_t s = (raw >> 4) & 0xF;
         return s; }

    }

uint8_t  Instruction::getT()      const{
      uint8_t t = raw & 0xF;
      return t;
}

uint8_t  Instruction::getXY()     const{
      uint8_t xy = raw & 0xFF;
    return xy;}

uint16_t Instruction::getRaw()    const {
      return raw;
    }

