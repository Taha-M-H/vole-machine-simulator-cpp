#ifndef RAM_H
#define RAM_H

#include <array>
#include <cstdint>

class RAM {
  private:
    std::array<uint8_t, 256> cells{};

  public:
    static constexpr uint8_t SCREEN_ADDRESS = 0xFF;

    RAM();
    uint8_t read(uint8_t address) const;
    void write(uint8_t address, uint8_t value);
    void clear();
};

#endif
