#pragma once
#include <windows.h>
#include <vector>
#include <string>
#include <optional>

class MemoryScanner {
public:
    // Find a pattern in the current process memory
    // Pattern format: "AA BB ?? DD" where ?? is a wildcard
    static std::optional<uintptr_t> FindPattern(const std::string& moduleName, const std::string& pattern);

    // Get the base address of a module
    static uintptr_t GetModuleBase(const std::string& moduleName);

private:
    static std::vector<int> PatternToBytes(const std::string& pattern);
};
