#include "scanner.h"
#include <fstream>
#include <iostream>
#include <string>
#include <windows.h>


// Global variables to store the found addresses
uintptr_t g_HealthAddress = 0;
uintptr_t g_ManaAddress = 0;

// Global config variables
std::string g_HealthSig = "";
std::string g_ManaSig = "";
int g_HealthOffset = 0;
int g_ManaOffset = 0;

void LoadConfig() {
  char path[MAX_PATH];
  GetModuleFileNameA(NULL, path, MAX_PATH);
  std::string exePath(path);
  std::string configPath =
      exePath.substr(0, exePath.find_last_of("\\/")) + "\\config.ini";

  // If config doesn't exist in exe dir, check current dir
  std::ifstream check(configPath);
  if (!check.good()) {
    configPath = "config.ini";
  }

  char buffer[1024];
  GetPrivateProfileStringA("Signatures", "Health", "", buffer, 1024,
                           configPath.c_str());
  g_HealthSig = buffer;

  GetPrivateProfileStringA("Signatures", "Mana", "", buffer, 1024,
                           configPath.c_str());
  g_ManaSig = buffer;

  g_HealthOffset =
      GetPrivateProfileIntA("Offsets", "Health", 0, configPath.c_str());
  g_ManaOffset =
      GetPrivateProfileIntA("Offsets", "Mana", 0, configPath.c_str());
}

extern "C" {
__declspec(dllexport) uintptr_t GetHealthAddress() { return g_HealthAddress; }

__declspec(dllexport) uintptr_t GetManaAddress() { return g_ManaAddress; }

__declspec(dllexport) int GetHealth() {
  if (g_HealthAddress) {
    if (IsBadReadPtr((void *)g_HealthAddress, sizeof(int)))
      return -1;
    return *(int *)g_HealthAddress;
  }
  return -1;
}

__declspec(dllexport) int GetMana() {
  if (g_ManaAddress) {
    if (IsBadReadPtr((void *)g_ManaAddress, sizeof(int)))
      return -1;
    return *(int *)g_ManaAddress;
  }
  return -1;
}

__declspec(dllexport) bool InitializeScanner() {
  LoadConfig();

  if (g_HealthSig.empty() || g_ManaSig.empty()) {
    return false;
  }

  auto healthMatch = MemoryScanner::FindPattern("", g_HealthSig);
  if (healthMatch) {
    if (g_HealthOffset == -1) {
      g_HealthAddress = *healthMatch;
    } else {
      uintptr_t ptrToAddr = *healthMatch + g_HealthOffset;
      if (!IsBadReadPtr((void *)ptrToAddr, sizeof(uintptr_t))) {
        // Read the 4 bytes at the offset, which should be the address
        g_HealthAddress = *(uintptr_t *)ptrToAddr;
      }
    }
  }

  auto manaMatch = MemoryScanner::FindPattern("", g_ManaSig);
  if (manaMatch) {
    if (g_ManaOffset == -1) {
      g_ManaAddress = *manaMatch;
    } else {
      uintptr_t ptrToAddr = *manaMatch + g_ManaOffset;
      if (!IsBadReadPtr((void *)ptrToAddr, sizeof(uintptr_t))) {
        g_ManaAddress = *(uintptr_t *)ptrToAddr;
      }
    }
  }

  return (g_HealthAddress != 0 && g_ManaAddress != 0);
}
}

BOOL APIENTRY DllMain(HMODULE hModule, DWORD ul_reason_for_call,
                      LPVOID lpReserved) {
  switch (ul_reason_for_call) {
  case DLL_PROCESS_ATTACH:
    DisableThreadLibraryCalls(hModule);
    break;
  case DLL_THREAD_ATTACH:
  case DLL_THREAD_DETACH:
  case DLL_PROCESS_DETACH:
    break;
  }
  return TRUE;
}
