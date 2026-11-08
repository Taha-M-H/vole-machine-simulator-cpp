#ifndef CONTROLUNIT_H
#define CONTROLUNIT_H

#include <cstdint>
#include "ALU.h"
#include "Instruction.h"
#include "RegisterFile.h"
#include "RAM.h"
#include "Screen.h"
#include "Types.h"

class ControlUnit {
private:
    ALU alu;
    bool isValidBranchTarget(uint8_t address);

public:
    ControlUnit() = default;
    StepResult execute(const Instruction& inst, RegisterFile& regs, RAM& ram, Screen& screen, uint8_t& pc); 
};

#endif