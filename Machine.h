#ifndef MACHINE_H
#define MACHINE_H

#include <cstdint>
#include <string>
#include "CPU.h"
#include "RAM.h"
#include "Screen.h"
#include "Types.h"
#include "ProgramLoader.h"

class Machine {
private:
    CPU cpu;
    RAM ram;
    Screen screen;
    uint8_t startAddress{0};

public:
    Machine() = default;

    LoadResult loadProgram(const std::string& filePath, uint8_t address);
    void setMemoryCell(uint8_t address, uint8_t value);
    void setRegister(uint8_t id, uint8_t value);
    StepResult step();
    StepResult runAtOnce();
    void reset();
    void setPC(uint8_t address);

    const CPU& getCPU() const;
    const RAM& getRAM() const;
    const Screen& getScreen() const;
};

#endif