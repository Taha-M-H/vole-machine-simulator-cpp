#include "RegisterFile.h"

RegisterFile::RegisterFile() {
  clear();
}

uint8_t RegisterFile::get(uint8_t id) const {
  return regs.at(id & 0x0F);
}

void RegisterFile::set(uint8_t id, uint8_t value) {
  regs.at(id & 0x0F) = value;
}

void RegisterFile::clear() {
  regs.fill(0);
}
