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
  
    if (hexToken[0] == ';') {
      std::string restOfLine;
      std::getline(file, restOfLine);
      continue;
    }

    size_t semicolonPos = hexToken.find(';');
    if (semicolonPos != std::string::npos) {
      hexToken = hexToken.substr(0, semicolonPos);
      std::string restOfLine;
      std::getline(file, restOfLine);
    }
    
    if (hexToken.empty()) {
      continue;
    }

    if (hexToken.length() == 4) {
      uint8_t b1 = static_cast<uint8_t>(std::stoul(hexToken.substr(0, 2), nullptr, 16));
      uint8_t b2 = static_cast<uint8_t>(std::stoul(hexToken.substr(2, 2), nullptr, 16));
      bytes.push_back(b1);
      bytes.push_back(b2);
    } else {
      uint8_t byteValue = static_cast<uint8_t>(std::stoul(hexToken, nullptr, 16));
      bytes.push_back(byteValue);
    }
  }

  file.close();

  if (static_cast<size_t>(address) + bytes.size() > RAM::SCREEN_ADDRESS) {
    return LoadResult::TOO_LARGE;
  }

  for (size_t i = 0; i < bytes.size(); i++) {
    ram.write(static_cast<uint8_t>(address + i), bytes[i]);
  }

  return LoadResult::OK;
}

bool ProgramLoader::isValidLoadAddress(uint8_t address) {
  return (address % 2 == 0) && (address < RAM::SCREEN_ADDRESS);
}