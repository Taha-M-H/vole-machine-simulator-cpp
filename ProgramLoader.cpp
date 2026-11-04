#include "ProgramLoader.h"
#include <fstream>
#include <vector>

LoadResult ProgramLoader::load(const std::string &filePath, RAM &ram, uint8_t address) {
  if (isValidLoadAddress(address) == false) {
    return LoadResult::ODD_ADDRESS;
  }

  std::ifstream file(filePath);
  if (!file.is_open()) {
    return LoadResult::FILE_ERROR;
  }

  std::string hexToken;
  std::vector <uint8_t> bytes; 

  while (file >> hexToken) {
    uint8_t byteValue = static_cast<uint8_t>(std::stoul(hexToken, nullptr, 16));
    bytes.push_back(byteValue);
  }

  file.close();

  if (address + bytes.size() >= RAM::SCREEN_ADDRESS) {
    return LoadResult::TOO_LARGE;
  }

  for (int i = 0; i < bytes.size(); i++) {
    ram.write(address + i, bytes[i]);
  }

  return LoadResult::OK;
}

bool ProgramLoader::isValidLoadAddress(uint8_t address) {
  return (address % 2 == 0) && (address < RAM::SCREEN_ADDRESS);
}