#ifndef CPUSTATE_H
#define CPUSTATE_H
#include <array>
#include <cstdint>
struct CPUState {
    uint8_t pc;
    uint16_t ir;
    bool halted;
    std::array<uint8_t, 16> registers;
};

#endif
