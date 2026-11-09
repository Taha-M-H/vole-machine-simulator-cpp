#ifndef MENU_H
#define MENU_H

#include <string>
#include <cstdint>
#include "Machine.h"

class Menu {
private:
    Machine& machine;

    void showMenu();
    void handleLoad();
    void handleOverwriteRegister();
    void handleOverwriteMemory();
    void handleRunAtOnce();
    void handleRunStepByStep();
    void printState();
    void printMemoryMatrix();
    bool askExitOrLoadAnother();
    uint8_t readHex(const std::string& prompt);

public:
    explicit Menu(Machine& m);
    void run();
};

#endif