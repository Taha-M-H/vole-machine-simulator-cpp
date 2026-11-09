#include "CPU.h"


CPU::CPU() { reset(); }

void CPU::reset() {
    pc=0;
    ir=0;
    halted=false;
    registers.clear();
}

void CPU::setPC(uint8_t address) {
    pc = address;
}

uint8_t CPU::getPC() const {
    return pc;
}

uint16_t CPU::getIR() const {
    return ir;
}

RegisterFile& CPU::getRegisters() {
    return registers;
}


bool CPU::isHalted() const {
    return halted;
}

CPUState CPU::getState() const {
    CPUState s;
    s.halted=halted;
    s.ir = ir;
    s.pc = pc;
    for (int i = 0; i < 16; i++)
        s.registers[i] = registers.read(i);
    return s;
}


void CPU::fetch(const RAM& ram) {
    ir = ram.read(pc);
    ir <<= 8;
    ir |= ram.read(static_cast<uint8_t>(pc + 1));
}


StepResult CPU::step(RAM& ram , Screen& screen) {
    if (halted) {return StepResult::HALTED;}

    fetch(ram);
    Instruction instruction(ir);
    if (!instruction.isValid()) {return StepResult::INVALID_INSTRUCTION;}

    pc = static_cast<uint8_t>(pc + 2);
    StepResult result = cu.execute(instruction, registers, ram, screen, pc);
    if (result == StepResult::HALTED) halted = true;
    return result;
}
