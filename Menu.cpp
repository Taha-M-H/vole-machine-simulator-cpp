#include "Menu.h"
#include <iostream>
#include <iomanip>
#include <sstream>
#include <limits>

Menu::Menu(Machine& m) : machine(m) {}

void Menu::run() {
    bool running = true;
    while (running) {
        showMenu();
        std::cout << "\nEnter your choice (1-6): ";
        int choice;
        if (!(std::cin >> choice)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Invalid input. Please enter a number.\n";
            continue;
        }

        switch (choice) {
            case 1:
                handleLoad();
                break;
            case 2:
                handleOverwriteRegister();
                break;
            case 3:
                handleOverwriteMemory();
                break;
            case 4:
                handleRunAtOnce();
                running = askExitOrLoadAnother();
                break;
            case 5:
                handleRunStepByStep();
                running = askExitOrLoadAnother();
                break;
            case 6:
                running = false;
                std::cout << "Exiting simulator. Goodbye!\n";
                break;
            default:
                std::cout << "Invalid option. Please choose between 1 and 6.\n";
                break;
        }
    }
}

void Menu::showMenu() {
    std::cout << "\n========================================\n";
    std::cout << "       VOLE MACHINE SIMULATOR           \n";
    std::cout << "========================================\n";
    std::cout << "1. Load program from file\n";
    std::cout << "2. Overwrite register\n";
    std::cout << "3. Overwrite memory cell\n";
    std::cout << "4. Run program (All at once)\n";
    std::cout << "5. Run program (Step by step)\n";
    std::cout << "6. Exit\n";
}

uint8_t Menu::readHex(const std::string& prompt) {
    while (true) {
        std::cout << prompt;
        std::string input;
        std::cin >> input;
        try {
            size_t idx = 0;
            unsigned long val = std::stoul(input, &idx, 16);
            if (idx == input.length() && val <= 0xFF) {
                return static_cast<uint8_t>(val);
            }
        } catch (...) {}
        std::cout << "Invalid hexadecimal value. Please enter a value between 00 and FF.\n";
    }
}

void Menu::handleLoad() {
    std::cout << "Enter program file path: ";
    std::string path;
    std::cin >> path;

    uint8_t addr = readHex("Enter start address (even hex 00-FE): ");
    if (!ProgramLoader::isValidLoadAddress(addr)) {
        std::cout << "Error: Address must be an even number less than FF.\n";
        return;
    }

    LoadResult res = machine.loadProgram(path, addr);
    switch (res) {
        case LoadResult::OK:
            std::cout << "Program loaded successfully at address 0x"
                      << std::hex << std::uppercase << std::setw(2) << std::setfill('0') << (int)addr << std::dec << ".\n";
            printState();
            break;
        case LoadResult::FILE_ERROR:
            std::cout << "Error: Could not open file.\n";
            break;
        case LoadResult::ODD_ADDRESS:
            std::cout << "Error: Program start address must be even.\n";
            break;
        case LoadResult::TOO_LARGE:
            std::cout << "Error: Program exceeds available RAM boundary.\n";
            break;
    }
}

void Menu::handleOverwriteRegister() {
    std::cout << "Enter register ID (0-F hex): ";
    std::string regStr;
    std::cin >> regStr;
    try {
        size_t idx = 0;
        unsigned long regId = std::stoul(regStr, &idx, 16);
        if (idx == regStr.length() && regId <= 0x0F) {
            uint8_t val = readHex("Enter byte value (00-FF hex): ");
            machine.setRegister(static_cast<uint8_t>(regId), val);
            std::cout << "Register R" << std::hex << std::uppercase << regId << " set to "
                      << std::setw(2) << std::setfill('0') << (int)val << std::dec << ".\n";
            return;
        }
    } catch (...) {}
    std::cout << "Invalid register ID.\n";
}

void Menu::handleOverwriteMemory() {
    uint8_t addr = readHex("Enter memory address (00-FF hex): ");
    uint8_t val = readHex("Enter byte value (00-FF hex): ");
    machine.setMemoryCell(addr, val);
    std::cout << "Memory cell 0x" << std::hex << std::uppercase << std::setw(2) << std::setfill('0') << (int)addr
              << " set to " << std::setw(2) << std::setfill('0') << (int)val << std::dec << ".\n";
}

void Menu::handleRunAtOnce() {
    std::cout << "\nExecuting program...\n";
    StepResult res = machine.runAtOnce();
    if (res == StepResult::HALTED) {
        std::cout << "Execution halted normally (C000).\n";
    } else if (res == StepResult::INVALID_INSTRUCTION) {
        std::cout << "Execution stopped: Invalid instruction encountered.\n";
    } else if (res == StepResult::INVALID_BRANCH_TARGET) {
        std::cout << "Execution stopped: Invalid branch target encountered.\n";
    }
    printState();
}

void Menu::handleRunStepByStep() {
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    std::cout << "\nStarting step-by-step execution. Press Enter to advance each step...\n";

    while (!machine.getCPU().isHalted()) {
        std::cout << "Press [Enter] to execute step...";
        std::string dummy;
        std::getline(std::cin, dummy);

        StepResult res = machine.step();
        printState();

        if (res == StepResult::HALTED) {
            std::cout << "Execution halted normally.\n";
            break;
        } else if (res == StepResult::INVALID_INSTRUCTION) {
            std::cout << "Execution stopped: Invalid instruction.\n";
            break;
        } else if (res == StepResult::INVALID_BRANCH_TARGET) {
            std::cout << "Execution stopped: Invalid branch target.\n";
            break;
        }
    }
}

void Menu::printState() {
    CPUState state = machine.getCPU().getState();

    std::cout << "\n================ MACHINE STATE ================\n";
    std::cout << "PC: 0x" << std::hex << std::uppercase << std::setw(2) << std::setfill('0') << (int)state.pc;
    std::cout << " | IR: 0x" << std::setw(4) << std::setfill('0') << (int)state.ir;
    std::cout << " | Status: " << (state.halted ? "HALTED" : "RUNNING") << "\n";

    std::cout << "\n--- REGISTERS ---\n";
    for (int i = 0; i < 16; ++i) {
        std::cout << "R" << std::hex << std::uppercase << i << ": "
                  << std::setw(2) << std::setfill('0') << (int)state.registers[i] << "  ";
        if ((i + 1) % 4 == 0) std::cout << "\n";
    }

    std::cout << "\n--- SCREEN OUTPUT ---\n";
    std::string out = machine.getScreen().getOutput();
    if (out.empty()) {
        std::cout << "[Empty]\n";
    } else {
        std::cout << out << "\n";
    }

    printMemoryMatrix();
    std::cout << "===============================================\n" << std::dec;
}

void Menu::printMemoryMatrix() {
    const RAM& ram = machine.getRAM();
    std::cout << "\n--- MEMORY (RAM) ---\n    ";
    for (int c = 0; c < 16; ++c) {
        std::cout << " " << std::hex << std::uppercase << c << " ";
    }
    std::cout << "\n";

    for (int r = 0; r < 16; ++r) {
        std::cout << std::hex << std::uppercase << r << "0: ";
        for (int c = 0; c < 16; ++c) {
            uint8_t addr = static_cast<uint8_t>((r << 4) | c);
            std::cout << std::setw(2) << std::setfill('0') << (int)ram.read(addr) << " ";
        }
        std::cout << "\n";
    }
}

bool Menu::askExitOrLoadAnother() {
    std::cout << "\nProgram execution finished.\n";
    std::cout << "1. Return to Main Menu\n";
    std::cout << "2. Exit\n";
    std::cout << "Choice: ";
    int ans;
    if (std::cin >> ans && ans == 2) {
        std::cout << "Exiting simulator. Goodbye!\n";
        return false;
    }
    return true;
}