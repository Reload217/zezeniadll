#include "scanner.h"
#include <iostream>
#include <psapi.h>
#include <sstream>


std::vector<int> MemoryScanner::PatternToBytes(const std::string &pattern) {
  std::vector<int> bytes;
  std::stringstream ss(pattern);
  std::string current;
  while (ss >> current) {
    if (current == "?" || current == "??") {
      bytes.push_back(-1);
    } else {
      bytes.push_back(std::stoi(current, nullptr, 16));
    }
  }
  return bytes;
}

uintptr_t MemoryScanner::GetModuleBase(const std::string &moduleName) {
  return (uintptr_t)GetModuleHandleA(moduleName.empty() ? nullptr
                                                        : moduleName.c_str());
}

std::optional<uintptr_t>
MemoryScanner::FindPattern(const std::string &moduleName,
                           const std::string &pattern) {
  uintptr_t moduleBase = GetModuleBase(moduleName);
  if (!moduleBase)
    return std::nullopt;

  MODULEINFO moduleInfo;
  if (!GetModuleInformation(GetCurrentProcess(), (HMODULE)moduleBase,
                            &moduleInfo, sizeof(moduleInfo))) {
    return std::nullopt;
  }

  uintptr_t start = (uintptr_t)moduleBase;
  size_t size = moduleInfo.SizeOfImage;

  std::vector<int> patternBytes = PatternToBytes(pattern);
  uint8_t *scanBytes = (uint8_t *)start;

  size_t patternLength = patternBytes.size();
  for (size_t i = 0; i < size - patternLength; ++i) {
    bool found = true;
    for (size_t j = 0; j < patternLength; ++j) {
      if (patternBytes[j] != -1 && scanBytes[i + j] != patternBytes[j]) {
        found = false;
        break;
      }
    }
    if (found) {
      return start + i;
    }
  }

  return std::nullopt;
}
