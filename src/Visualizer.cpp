#include "Visualizer.h"
#include <iostream>
#include <iomanip>
#include <algorithm>
#include <cmath>

Visualizer::Visualizer() {}

std::vector<double> Visualizer::normalize(const std::vector<double>& data) {
    if (data.empty()) return data;

    double min_val = *std::min_element(data.begin(), data.end());
    double max_val = *std::max_element(data.begin(), data.end());
    double range = max_val - min_val;

    if (range < 1e-10) {
        return std::vector<double>(data.size(), 0.5);
    }

    std::vector<double> result(data.size());
    for (size_t i = 0; i < data.size(); i++) {
        result[i] = (data[i] - min_val) / range;
    }
    return result;
}

char Visualizer::getCharForIntensity(double value) {
    const char chars[] = " .'`^\",:;Il!i><~+_-?][}{1)(|\\/tfjrxnuvczXYUJCLQ0OZmwqpdbkhao*#MW&8%B@$";
    int index = static_cast<int>(value * (sizeof(chars) - 2));
    index = std::max(0, std::min(static_cast<int>(sizeof(chars) - 2), index));
    return chars[index];
}

void Visualizer::plotTimeSeries(const std::vector<double>& data,
                                const std::string& title,
                                int width,
                                int height) {
    std::cout << "\n" << std::string(width, '=') << "\n";
    std::cout << title << "\n";
    std::cout << std::string(width, '=') << "\n";

    if (data.empty()) return;

    auto normalized = normalize(data);

    // Downsample if needed
    std::vector<double> display_data;
    if (data.size() > static_cast<size_t>(width)) {
        int step = data.size() / width;
        for (int i = 0; i < width; i++) {
            int idx = i * step;
            display_data.push_back(normalized[idx]);
        }
    } else {
        display_data = normalized;
    }

    // Draw plot
    for (int row = height - 1; row >= 0; row--) {
        double threshold = static_cast<double>(row) / height;

        for (size_t col = 0; col < display_data.size(); col++) {
            if (display_data[col] >= threshold) {
                std::cout << "█";
            } else if (display_data[col] >= threshold - 0.1) {
                std::cout << "▄";
            } else {
                std::cout << " ";
            }
        }
        std::cout << "\n";
    }

    std::cout << std::string(width, '-') << "\n\n";
}

void Visualizer::plotBandPowers(const std::map<std::string, double>& band_powers,
                                const std::string& title) {
    std::cout << "\n" << std::string(60, '=') << "\n";
    std::cout << title << "\n";
    std::cout << std::string(60, '=') << "\n";

    // Find max power for scaling
    double max_power = 0.0;
    for (const auto& pair : band_powers) {
        max_power = std::max(max_power, pair.second);
    }

    if (max_power < 1e-10) max_power = 1.0;

    const int bar_width = 40;

    // Order: delta, theta, alpha, beta, gamma
    std::vector<std::string> order = {"delta", "theta", "alpha", "beta", "gamma"};

    for (const auto& band : order) {
        if (band_powers.find(band) != band_powers.end()) {
            double power = band_powers.at(band);
            int bars = static_cast<int>((power / max_power) * bar_width);

            std::cout << std::setw(10) << std::left << band << " | ";
            for (int i = 0; i < bars; i++) std::cout << "█";
            std::cout << " " << std::fixed << std::setprecision(2) << power << "\n";
        }
    }

    std::cout << std::string(60, '=') << "\n\n";
}

void Visualizer::plotConcentrationTimeline(const std::vector<double>& time_points,
                                           const std::vector<double>& scores,
                                           double high_threshold,
                                           double medium_threshold) {
    std::cout << "\n" << std::string(80, '=') << "\n";
    std::cout << "CONCENTRATION TIMELINE\n";
    std::cout << std::string(80, '=') << "\n";

    const int width = 70;
    const int height = 15;

    // Find max score for scaling
    double max_score = *std::max_element(scores.begin(), scores.end());
    if (max_score < 1e-10) max_score = 2.0;

    // Downsample
    std::vector<double> display_scores;
    if (scores.size() > static_cast<size_t>(width)) {
        int step = scores.size() / width;
        for (int i = 0; i < width; i++) {
            display_scores.push_back(scores[i * step]);
        }
    } else {
        display_scores = scores;
    }

    // Draw plot with threshold lines
    for (int row = height - 1; row >= 0; row--) {
        double threshold_val = (static_cast<double>(row) / height) * max_score;

        // Y-axis label
        std::cout << std::fixed << std::setprecision(1) << std::setw(4) << threshold_val << " |";

        for (size_t col = 0; col < display_scores.size(); col++) {
            if (display_scores[col] >= threshold_val) {
                // Color based on concentration level
                if (display_scores[col] >= high_threshold) {
                    std::cout << "▓";  // HIGH
                } else if (display_scores[col] >= medium_threshold) {
                    std::cout << "▒";  // MEDIUM
                } else {
                    std::cout << "░";  // LOW
                }
            } else {
                // Draw threshold lines
                if (std::abs(threshold_val - high_threshold) < max_score / height) {
                    std::cout << "-";
                } else if (std::abs(threshold_val - medium_threshold) < max_score / height) {
                    std::cout << "-";
                } else {
                    std::cout << " ";
                }
            }
        }
        std::cout << "\n";
    }

    std::cout << "     " << std::string(width, '-') << "\n";
    std::cout << "     0s" << std::string(width - 10, ' ') << time_points.back() << "s\n\n";

    std::cout << "Legend: ▓ = HIGH  ▒ = MEDIUM  ░ = LOW\n";
    std::cout << std::string(80, '=') << "\n\n";
}

void Visualizer::plotSpectrum(const std::vector<double>& frequencies,
                              const std::vector<double>& power,
                              const std::string& title,
                              double max_freq) {
    std::cout << "\n" << std::string(70, '=') << "\n";
    std::cout << title << "\n";
    std::cout << std::string(70, '=') << "\n";

    // Filter to max_freq
    std::vector<double> display_freq, display_power;
    for (size_t i = 0; i < frequencies.size(); i++) {
        if (frequencies[i] <= max_freq) {
            display_freq.push_back(frequencies[i]);
            display_power.push_back(power[i]);
        }
    }

    if (display_power.empty()) return;

    double max_power = *std::max_element(display_power.begin(), display_power.end());
    if (max_power < 1e-10) max_power = 1.0;

    const int width = 60;
    const int height = 15;

    // Group frequencies into bins
    const int num_bins = 50;
    std::vector<double> binned_power(num_bins, 0.0);

    for (size_t i = 0; i < display_freq.size(); i++) {
        int bin = static_cast<int>((display_freq[i] / max_freq) * (num_bins - 1));
        bin = std::max(0, std::min(num_bins - 1, bin));
        binned_power[bin] = std::max(binned_power[bin], display_power[i]);
    }

    // Draw spectrum
    for (int row = height - 1; row >= 0; row--) {
        double threshold = (static_cast<double>(row) / height) * max_power;

        std::cout << std::setw(4) << std::fixed << std::setprecision(0) << threshold << " |";

        for (int col = 0; col < num_bins; col++) {
            if (binned_power[col] >= threshold) {
                std::cout << "█";
            } else {
                std::cout << " ";
            }
        }
        std::cout << "\n";
    }

    std::cout << "     " << std::string(num_bins, '-') << "\n";
    std::cout << "     0 Hz" << std::string(num_bins - 15, ' ') << max_freq << " Hz\n\n";
}

void Visualizer::drawProgressBar(double percentage, int width) {
    int filled = static_cast<int>(percentage * width);
    std::cout << "[";
    for (int i = 0; i < width; i++) {
        if (i < filled) std::cout << "█";
        else std::cout << " ";
    }
    std::cout << "] " << std::fixed << std::setprecision(1) << (percentage * 100.0) << "%\r";
    std::cout.flush();
}

void Visualizer::plotSpectrogram(const std::vector<std::vector<double>>& tfr,
                                 const std::vector<double>& times,
                                 const std::vector<double>& frequencies,
                                 const std::string& title) {
    std::cout << "\n" << std::string(80, '=') << "\n";
    std::cout << title << " (Time-Frequency Representation)\n";
    std::cout << std::string(80, '=') << "\n";

    if (tfr.empty() || tfr[0].empty()) return;

    const int display_width = 70;
    const int display_height = 20;

    // Find global max for normalization
    double max_val = 0.0;
    for (const auto& row : tfr) {
        double row_max = *std::max_element(row.begin(), row.end());
        max_val = std::max(max_val, row_max);
    }

    if (max_val < 1e-10) max_val = 1.0;

    // Display (downsampled)
    for (int f_idx = std::min(display_height, static_cast<int>(tfr.size())) - 1; f_idx >= 0; f_idx--) {
        int actual_f = (f_idx * tfr.size()) / display_height;

        std::cout << std::setw(5) << std::fixed << std::setprecision(1) << frequencies[actual_f] << " Hz|";

        for (int t_idx = 0; t_idx < display_width && t_idx < static_cast<int>(tfr[actual_f].size()); t_idx++) {
            int actual_t = (t_idx * tfr[actual_f].size()) / display_width;
            double normalized = tfr[actual_f][actual_t] / max_val;

            std::cout << getCharForIntensity(normalized);
        }
        std::cout << "\n";
    }

    std::cout << "       " << std::string(display_width, '-') << "\n";
    std::cout << "       0s" << std::string(display_width - 10, ' ') << times.back() << "s\n\n";
}
