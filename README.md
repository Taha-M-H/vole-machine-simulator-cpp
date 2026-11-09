# Vole Machine Simulator (C++)

CS213 Assignment 2, Faculty of Computers and Artificial Intelligence, Cairo University (Section S3)

![Vole Machine class diagram](docs/class_diagram.svg)


## What you need to install

### Console version (`A2`)

- A C++ compiler that supports **C++17**: GCC / MinGW 7 or newer, Clang 5 or newer, or MSVC 2017 or newer
- **CMake 3.10 or newer**
- Nothing else. No third-party libraries.

Tested with: GCC 13.3 and CMake 3.28.

### GUI version (`A2_GUI`)

Everything above, plus:

- **Qt 6** (Qt 5 is accepted by the CMake file but was not tested), **Widgets** module only
- The compiler must match your Qt kit (for example, the Qt MinGW kit needs MinGW)

Tested with: **Qt 6.12.0, MinGW 64-bit, Windows**.

If Qt is not installed, only the console version is built.

### How to install

- **Windows:** install Qt from qt.io with the Qt Online Installer. Tick *Qt 6.x → MinGW 64-bit*, and also *CMake* and *Qt Creator*.
- **Ubuntu / Debian:** `sudo apt install g++ cmake qt6-base-dev`
- **macOS:** `brew install cmake qt`

## Build and run

```bash
cmake -S . -B build
cmake --build build
./build/A2          # console version
./build/A2_GUI      # GUI version
```

On Windows run `build\A2.exe` and `build\A2_GUI.exe`. Or open `CMakeLists.txt` in Qt Creator, choose a Qt 6 kit, and press Run.
