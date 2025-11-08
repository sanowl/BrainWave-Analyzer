#!/bin/bash

# BrainWave Analyzer Build Script

echo "========================================="
echo "  Building BrainWave Analyzer"
echo "========================================="

# Create build directory
mkdir -p build

# Compile all source files
echo "Compiling source files..."
clang++ -std=c++17 -O3 -Iinclude -c src/DataLoader.cpp -o build/DataLoader.o
clang++ -std=c++17 -O3 -Iinclude -c src/Preprocessor.cpp -o build/Preprocessor.o
clang++ -std=c++17 -O3 -Iinclude -c src/FrequencyAnalyzer.cpp -o build/FrequencyAnalyzer.o
clang++ -std=c++17 -O3 -Iinclude -c src/ConcentrationDetector.cpp -o build/ConcentrationDetector.o
clang++ -std=c++17 -O3 -Iinclude -c src/AdvancedAnalyzer.cpp -o build/AdvancedAnalyzer.o
clang++ -std=c++17 -O3 -Iinclude -c src/Visualizer.cpp -o build/Visualizer.o
clang++ -std=c++17 -O3 -Iinclude -c src/main.cpp -o build/main.o

# Link executable
echo "Linking executable..."
clang++ -std=c++17 -O3 build/DataLoader.o build/Preprocessor.o build/FrequencyAnalyzer.o build/ConcentrationDetector.o build/AdvancedAnalyzer.o build/Visualizer.o build/main.o -o brainwave_analyzer

echo "========================================="
echo "  Build Complete!"
echo "========================================="
echo "Executable: ./brainwave_analyzer"
echo ""
echo "Usage:"
echo "  ./brainwave_analyzer              # Run with synthetic data"
echo "  ./brainwave_analyzer input.csv    # Run with your own EEG data"
echo "========================================="
