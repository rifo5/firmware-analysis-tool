cmake_minimum_required(VERSION 3.14)
project(FirmwareAnalysisTool CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include_directories(include)

set(SOURCES
    src/main.cpp
    src/FirmwareFile.cpp
    src/StringExtractor.cpp
    src/EntropyAnalyzer.cpp
    src/SignatureScanner.cpp
    src/HashCalculator.cpp
    src/Report.cpp
    src/FirmwareAnalysisTool.cpp
)

add_executable(firmware_analysis ${SOURCES})

if(MSVC)
    target_compile_options(firmware_analysis PRIVATE /W4)
else()
    target_compile_options(firmware_analysis PRIVATE -Wall -Wextra -O2)
endif()
