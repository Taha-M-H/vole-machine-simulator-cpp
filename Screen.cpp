#include "Screen.h"

Screen::Screen() {
  outputBuffer.clear();
}

void Screen::print(uint8_t value) {
  outputBuffer += static_cast<char>(value);
}

std::string Screen::getOutput() const {
  return outputBuffer;
}

void Screen::clear() {
  outputBuffer.clear();
}