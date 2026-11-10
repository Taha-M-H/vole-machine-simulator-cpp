#include "Machine.h"

LoadResult Machine::loadProgram(const std::string& filePath, uint8_t address) {
    reset();
    LoadResult res = ProgramLoader::load(filePath, ram, address);
    if (res == LoadResult::OK) {
        startAddress = address;
        cpu.setPC(address);
    }
    return res;
}




void Machine::setMemoryCell(uint8_t address, uint8_t value) {
    ram.write(address, value);
}

void Machine::setRegister(uint8_t id, uint8_t value) {
    cpu.getRegisters().set(id, value);
}

void Machine::setPC(uint8_t address) {
    cpu.setPC(address);
}

StepResult Machine::step() {
    return cpu.step(ram, screen);
}

StepResult Machine::runAtOnce() {
    StepResult result = StepResult::OK;
    while (!cpu.isHalted()) {
        result = cpu.step(ram, screen);
        if (result != StepResult::OK) {
            break;
        }
    }
    return result;
}

void Machine::reset() {
    cpu.reset();
    ram.clear();
    screen.clear();
    startAddress = 0;
}

const CPU& Machine::getCPU() const {
    return cpu;
}

const RAM& Machine::getRAM() const {
    return ram;
}

const Screen& Machine::getScreen() const {
    return screen;
}