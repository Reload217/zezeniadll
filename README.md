# ZezeniaOnline Memory Scanner DLL

This DLL is designed to be injected into the Zezenia Online game client to find the Health and Mana memory addresses using pattern scanning. This ensures 100% precision even if the game updates (as long as the code patterns don't change drastically).

## How to Compile

### Requirements
- Visual Studio with C++ support (MSVC)
- OR any C++ compiler (MinGW, etc.)

### Steps (Visual Studio)
1. Open a terminal in this directory.
2. Run `build.bat`.
3. The DLL will be created in `bin/ZezeniaDLL.dll`.

### Steps (MinGW / GCC)
1. Install MinGW-w64 (ensure `g++` is in your PATH).
2. Run `build_mingw.bat`.
3. The DLL will be created in `bin/ZezeniaDLL.dll`.

### Steps (GitHub Actions)
1. Upload this code to a GitHub repository.
2. Go to the "Actions" tab.
3. The "Build DLL" workflow will run automatically on push.
4. Download the `ZezeniaDLL` artifact from the workflow run.

## How to Use

1. **Configuration**: Edit `config.ini` to set the correct signatures and offsets.
    - You need to find these signatures using a tool like Cheat Engine or x64dbg.
    - `Health` and `Mana` are the byte patterns (e.g., `A1 ?? ?? ?? ??`).
    - `Offsets` are the number of bytes from the start of the match to where the address is located.

2. **Injection**: Use any DLL injector to inject `ZezeniaDLL.dll` into the game process.

3. **Usage**:
    - The DLL exports `GetHealth()` and `GetMana()` which return the current values.
    - It also exports `GetHealthAddress()` and `GetManaAddress()` if you need the pointers.
    - You must call `InitializeScanner()` once after injection to run the scan.

## Finding Signatures (Guide)

1. Open Cheat Engine and attach to Zezenia Online.
2. Find your Health address.
3. Right-click the address -> "What accesses this address?".
4. Take damage or heal.
5. Select an instruction (e.g., `mov eax, [0x12345678]`).
6. Look at the bytes of that instruction.
7. Create a unique signature from those bytes, replacing dynamic parts (addresses) with `??`.
    - Example: `8B 0D 78 56 34 12` -> `8B 0D ?? ?? ?? ??`.
8. Put this signature in `config.ini`.
