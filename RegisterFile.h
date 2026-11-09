#ifndef REGISTERFILE_H
#define REGISTERFILE_H

#include <cstdint>
#include <array>

class RegisterFile {
  private:
    std::array<uint8_t, 16> regs{};

  public:
    RegisterFile();
    uint8_t get(uint8_t id) const; 
    uint8_t read(uint8_t id) const { return get(id); }
    void set(uint8_t id, uint8_t value);
    void clear();
};

#endif
