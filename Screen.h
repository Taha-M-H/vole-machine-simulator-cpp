#ifndef SCREEN_H
#define SCREEN_H

#include <string>
#include <cstdint>

class Screen {
  private:
    std::string outputBuffer;

  public:
  Screen();
  void print(uint8_t value);
  std::string getOutput() const;
  void clear();
};

#endif
