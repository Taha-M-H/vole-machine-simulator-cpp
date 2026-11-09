#include "ControlUnit.h"

bool ControlUnit::isValidBranchTarget(uint8_t address) {
    return (address % 2 == 0 && address <= 254);
}

StepResult ControlUnit::execute(const Instruction& inst, RegisterFile& regs, RAM& ram, Screen& screen, uint8_t& pc) {
    Opcode opcode = inst.getOpcode();
    uint8_t r  = inst.getR();
    uint8_t s  = inst.getS();
    uint8_t t  = inst.getT();
    uint8_t xy = inst.getXY();

    switch (opcode) {
        case Opcode::LOAD_MEM:
            regs.set(r, ram.read(xy));
            break;

        case Opcode::LOAD_VAL:
            regs.set(r, xy);
            break;

        case Opcode::STORE:
            if (xy == RAM::SCREEN_ADDRESS) {
                screen.print(regs.get(r));
            } else {
                ram.write(xy, regs.get(r));
            }
            break;

        case Opcode::MOVE:
            regs.set(s, regs.get(r));
            break;

        case Opcode::ADD_INT:
            regs.set(r, alu.addInt(regs.get(s), regs.get(t)));
            break;

        case Opcode::ADD_FLOAT:
            regs.set(r, alu.addFloat(regs.get(s), regs.get(t)));
            break;

        case Opcode::BIT_OR:
            regs.set(r, alu.bitwiseOR(regs.get(s), regs.get(t)));
            break;

        case Opcode::BIT_AND:
            regs.set(r, alu.bitwiseAND(regs.get(s), regs.get(t)));
            break;

        case Opcode::BIT_XOR:
            regs.set(r, alu.bitwiseXOR(regs.get(s), regs.get(t)));
            break;

        case Opcode::ROTATE:
            regs.set(r, alu.rotateRight(regs.get(r), xy & 0x0F));
            break;

        case Opcode::JUMP:
            if (regs.get(r) == regs.get(0)) {
                if (isValidBranchTarget(xy)) {
                    pc = xy;
                    return StepResult::OK;
                } else {
                    return StepResult::INVALID_BRANCH_TARGET;
                }
            }
            break;

        case Opcode::HALT:
            return StepResult::HALTED;

        default:
            return StepResult::INVALID_INSTRUCTION;
    }

    return StepResult::OK;
}