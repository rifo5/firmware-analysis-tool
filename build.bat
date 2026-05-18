@echo off
echo === Firmware Analysis Tool - Build Script ===

REM Try g++ directly (MinGW / MSYS2)
where g++ >nul 2>&1
if %errorlevel% == 0 (
    echo [INFO] Found g++, building with g++...
    g++ -std=c++17 -Wall -Wextra -O2 -Iinclude ^
        src/main.cpp ^
        src/FirmwareFile.cpp ^
        src/StringExtractor.cpp ^
        src/EntropyAnalyzer.cpp ^
        src/SignatureScanner.cpp ^
        src/HashCalculator.cpp ^
        src/Report.cpp ^
        src/FirmwareAnalysisTool.cpp ^
        -o firmware_analysis.exe
    if %errorlevel% == 0 (
        echo [OK] Build successful: firmware_analysis.exe
    ) else (
        echo [ERROR] Build failed.
    )
    goto :eof
)

REM Try CMake + MSVC
where cmake >nul 2>&1
if %errorlevel% == 0 (
    echo [INFO] Found cmake, building with CMake...
    if not exist build mkdir build
    cd build
    cmake .. -G "Visual Studio 17 2022" -A x64
    cmake --build . --config Release
    copy Release\firmware_analysis.exe ..\firmware_analysis.exe >nul 2>&1
    cd ..
    echo [OK] Build done. Check build\Release\firmware_analysis.exe
    goto :eof
)

echo [ERROR] Neither g++ nor cmake found in PATH.
echo Install MinGW-w64 (g++) or CMake + Visual Studio.
