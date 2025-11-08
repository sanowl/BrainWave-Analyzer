cmake_minimum_required(VERSION 3.10)
project(BrainWaveAnalyzer)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Find required packages
find_package(FFTW3 QUIET)

# Include directories
include_directories(${CMAKE_SOURCE_DIR}/include)

# Source files
set(SOURCES
    src/main.cpp
    src/DataLoader.cpp
    src/Preprocessor.cpp
    src/FrequencyAnalyzer.cpp
    src/ConcentrationDetector.cpp
    src/AdvancedAnalyzer.cpp
    src/Visualizer.cpp
)

# Create executable
add_executable(brainwave_analyzer ${SOURCES})

# Link libraries
if(FFTW3_FOUND)
    target_link_libraries(brainwave_analyzer FFTW3::fftw3)
    target_compile_definitions(brainwave_analyzer PRIVATE USE_FFTW)
else()
    message(STATUS "FFTW3 not found, using built-in FFT implementation")
endif()

# Installation
install(TARGETS brainwave_analyzer DESTINATION bin)
