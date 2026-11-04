#ifndef PROGRAMLOADER_H
#define PROGRAMLOADER_H

#include <cstdint>
#include <string>
#include "RAM.h"

enum class LoadResult {
  OK,
  FILE_ERROR,
  ODD_ADDRESS,
  TOO_LARGE
};

class ProgramLoader {
  public:
  static LoadResult load(const std::string &filePath, RAM &ram, uint8_t address);
  static bool isValidLoadAddress(uint8_t address);
};

#endif
