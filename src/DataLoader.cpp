#include "DataLoader.h"
#include <fstream>
#include <sstream>
#include <iostream>
#include <cmath>
#include <random>

DataLoader::DataLoader() : sampling_rate_(250) {}

std::vector<double> DataLoader::loadFromCSV(const std::string& filename) {
    std::vector<double> data;
    std::ifstream file(filename);

    if (!file.is_open()) {
        std::cerr << "Error: Could not open file " << filename << std::endl;
        return data;
    }

    std::string line;
    while (std::getline(file, line)) {
        try {
            double value = std::stod(line);
            data.push_back(value);
        } catch (const std::exception& e) {
            std::cerr << "Warning: Skipping invalid line: " << line << std::endl;
        }
    }

    file.close();
    std::cout << "Loaded " << data.size() << " samples from " << filename << std::endl;
    return data;
}

std::vector<double> DataLoader::generateSyntheticData(int duration_seconds, int sampling_rate) {
    sampling_rate_ = sampling_rate;
    int n_samples = duration_seconds * sampling_rate;
    std::vector<double> data(n_samples);

    std::random_device rd;
    std::mt19937 gen(rd());
    std::normal_distribution<> noise(0.0, 0.5);

    const double PI = 3.14159265358979323846;

    std::cout << "Generating " << duration_seconds << " seconds of synthetic EEG data..." << std::endl;

    for (int i = 0; i < n_samples; i++) {
        double t = static_cast<double>(i) / sampling_rate;

        // Alpha waves (10 Hz) - relaxation state
        double alpha = 2.0 * std::sin(2 * PI * 10 * t);

        // Beta waves (20 Hz) - concentration
        // Vary beta amplitude to simulate changing concentration
        double beta_amplitude = 1.0 + 0.5 * std::sin(2 * PI * 0.1 * t);
        double beta = beta_amplitude * std::sin(2 * PI * 20 * t);

        // Theta waves (6 Hz) - drowsiness
        double theta = 0.5 * std::sin(2 * PI * 6 * t);

        // Add noise
        double noise_val = noise(gen);

        // Combine all components
        data[i] = alpha + beta + theta + noise_val;
    }

    std::cout << "Generated " << n_samples << " samples at " << sampling_rate << " Hz" << std::endl;
    return data;
}

void DataLoader::saveToCSV(const std::vector<double>& data, const std::string& filename) {
    std::ofstream file(filename);

    if (!file.is_open()) {
        std::cerr << "Error: Could not open file " << filename << " for writing" << std::endl;
        return;
    }

    for (const auto& value : data) {
        file << value << "\n";
    }

    file.close();
    std::cout << "Saved " << data.size() << " values to " << filename << std::endl;
}
