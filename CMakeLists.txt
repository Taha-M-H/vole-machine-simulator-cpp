cmake_minimum_required(VERSION 3.10)
project(VoleMachine)

set(CMAKE_CXX_STANDARD 17)

add_executable(A2 A2-S3-20250003_20250335_20250484_20250532.cpp Instruction.cpp  RegisterFile.cpp RAM.cpp Screen.cpp ALU.cpp ControlUnit.cpp CPU.cpp ProgramLoader.cpp Machine.cpp Menu.cpp)

find_package(QT NAMES Qt6 Qt5 COMPONENTS Widgets QUIET)
if (QT_FOUND)
    find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS Widgets)
    set(CMAKE_AUTOMOC ON)
    add_executable(A2_GUI
            gui/main_gui.cpp gui/MainWindow.cpp gui/MainWindow.h gui/Common.h
            Instruction.cpp RegisterFile.cpp RAM.cpp Screen.cpp ALU.cpp
            ControlUnit.cpp CPU.cpp ProgramLoader.cpp Machine.cpp)
    target_link_libraries(A2_GUI PRIVATE Qt${QT_VERSION_MAJOR}::Widgets)
    target_compile_definitions(A2_GUI PRIVATE PROGRAMS_DIR="${CMAKE_SOURCE_DIR}/programs")
endif()