#ifndef CPU_H
#define CPU_H
#include <cstdint>

#include "CPUState.h"
#include "RAM.h"
#include "RegisterFile.h"
#include "Types.h"
#include "Screen.h"
#include "ControlUnit.h"
#include "Instruction.h"


class CPU {
private:
    CPU();
    uint8_t pc=0;
    uint16_t ir=0;
    bool halted;
    RegisterFile registers;
    ControlUnit cu;


public:
    void reset();
    void setPC(uint8_t address);
    uint8_t getPC() const;
    uint16_t getIR() const;
    RegisterFile& getRegisters();
    bool isHalted() const;
    CPUState getState() const;
    void fetch(const RAM& ram);
    StepResult step(RAM& ram , Screen& screen);


};

#endif
