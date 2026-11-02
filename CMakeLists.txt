cmake_minimum_required(VERSION 3.10)
project(VoleMachine)

set(CMAKE_CXX_STANDARD 17)

add_executable(A2 A2-S3-20250003_20250335_20250484_20250532.cpp Instruction.cpp RegisterFile.cpp RAM.cpp Screen.cpp ALU.cpp ControlUnit.cpp CPU.cpp ProgramLoader.cpp Machine.cpp Menu.cpp)
