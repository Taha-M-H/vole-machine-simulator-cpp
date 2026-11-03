#include "RAM.h"

RAM::RAM() {
  clear();
};

uint8_t RAM::read(uint8_t address) const {
  return cells.at(address);
}

void RAM::write(uint8_t address, uint8_t value) {
  cells.at(address) = value;
}

void RAM::clear() {
  cells.fill(0);
}