#include "Preprocessor.h"
#include <cmath>
#include <numeric>
#include <iostream>
#include <complex>
#include <vector>

Preprocessor::Preprocessor(int sampling_rate) : sampling_rate_(sampling_rate) {}

// Advanced Butterworth filter implementation using proper bilinear transform
std::vector<double> Preprocessor::bandpassFilter(const std::vector<double>& data,
                                                 double lowcut,
                                                 double highcut) {
    // Implement bandpass as cascade of high-pass and low-pass
    std::vector<double> result = butterworthHighPass(data, lowcut, 2);
    result = butterworthLowPass(result, highcut, 2);
    return result;
}

std::vector<double> Preprocessor::butterworthLowPass(const std::vector<double>& data,
                                                     double cutoff,
                                                     int order) {
    // Second-order Butterworth low-pass filter
    // Using bilinear transform method

    const double nyquist = sampling_rate_ / 2.0;
    const double wc = std::tan(M_PI * cutoff / nyquist);  // Pre-warped frequency
    const double wc2 = wc * wc;

    // Second-order section coefficients
    const double sqrt2 = std::sqrt(2.0);
    const double a0 = 1.0 + sqrt2 * wc + wc2;
    const double a1 = 2.0 * (wc2 - 1.0) / a0;
    const double a2 = (1.0 - sqrt2 * wc + wc2) / a0;
    const double b0 = wc2 / a0;
    const double b1 = 2.0 * wc2 / a0;
    const double b2 = wc2 / a0;

    // Apply filter forward and backward for zero-phase
    std::vector<double> forward = applyBiquad(data, b0, b1, b2, a1, a2);
    std::vector<double> reversed(forward.rbegin(), forward.rend());
    std::vector<double> backward = applyBiquad(reversed, b0, b1, b2, a1, a2);
    std::vector<double> result(backward.rbegin(), backward.rend());

    return result;
}

std::vector<double> Preprocessor::butterworthHighPass(const std::vector<double>& data,
                                                      double cutoff,
                                                      int order) {
    // Second-order Butterworth high-pass filter
    // Using bilinear transform method

    const double nyquist = sampling_rate_ / 2.0;
    const double wc = std::tan(M_PI * cutoff / nyquist);  // Pre-warped frequency
    const double wc2 = wc * wc;

    // Second-order section coefficients
    const double sqrt2 = std::sqrt(2.0);
    const double a0 = 1.0 + sqrt2 * wc + wc2;
    const double a1 = 2.0 * (wc2 - 1.0) / a0;
    const double a2 = (1.0 - sqrt2 * wc + wc2) / a0;
    const double b0 = 1.0 / a0;
    const double b1 = -2.0 / a0;
    const double b2 = 1.0 / a0;

    // Apply filter forward and backward for zero-phase
    std::vector<double> forward = applyBiquad(data, b0, b1, b2, a1, a2);
    std::vector<double> reversed(forward.rbegin(), forward.rend());
    std::vector<double> backward = applyBiquad(reversed, b0, b1, b2, a1, a2);
    std::vector<double> result(backward.rbegin(), backward.rend());

    return result;
}

std::vector<double> Preprocessor::applyBiquad(const std::vector<double>& data,
                                              double b0, double b1, double b2,
                                              double a1, double a2) {
    // Direct Form II Transposed biquad filter implementation
    std::vector<double> result(data.size());
    double w1 = 0.0, w2 = 0.0;  // State variables

    for (size_t n = 0; n < data.size(); n++) {
        double w0 = data[n] - a1 * w1 - a2 * w2;
        result[n] = b0 * w0 + b1 * w1 + b2 * w2;

        // Update state
        w2 = w1;
        w1 = w0;

        // Safety check for numerical stability
        if (std::isnan(result[n]) || std::isinf(result[n])) {
            result[n] = 0.0;
        }
    }

    return result;
}

std::vector<double> Preprocessor::notchFilter(const std::vector<double>& data, double freq) {
    // IIR notch filter for power line interference removal
    const double nyquist = sampling_rate_ / 2.0;
    const double normalized_freq = freq / nyquist;
    const double bandwidth = 2.0;  // 2 Hz bandwidth in normalized units

    // Calculate notch filter coefficients using Q-factor method
    const double w0 = M_PI * normalized_freq;
    const double Q = freq / bandwidth;  // Quality factor
    const double alpha = std::sin(w0) / (2.0 * Q);

    const double a0 = 1.0 + alpha;
    const double a1 = -2.0 * std::cos(w0) / a0;
    const double a2 = (1.0 - alpha) / a0;
    const double b0 = 1.0 / a0;
    const double b1 = -2.0 * std::cos(w0) / a0;
    const double b2 = 1.0 / a0;

    // Apply filter forward and backward for zero-phase response
    std::vector<double> forward = applyBiquad(data, b0, b1, b2, a1, a2);
    std::vector<double> reversed(forward.rbegin(), forward.rend());
    std::vector<double> backward = applyBiquad(reversed, b0, b1, b2, a1, a2);
    std::vector<double> result(backward.rbegin(), backward.rend());

    return result;
}

std::vector<double> Preprocessor::movingAverage(const std::vector<double>& data, int window_size) {
    // Optimized moving average using cumulative sum
    std::vector<double> result(data.size());
    std::vector<double> cumsum(data.size() + 1, 0.0);

    // Compute cumulative sum
    for (size_t i = 0; i < data.size(); i++) {
        cumsum[i + 1] = cumsum[i] + data[i];
    }

    int half_window = window_size / 2;

    for (size_t i = 0; i < data.size(); i++) {
        int start = std::max(0, static_cast<int>(i) - half_window);
        int end = std::min(static_cast<int>(data.size()), static_cast<int>(i) + half_window + 1);

        result[i] = (cumsum[end] - cumsum[start]) / (end - start);
    }

    return result;
}

std::vector<double> Preprocessor::normalize(const std::vector<double>& data) {
    // Z-score normalization (mean=0, std=1)
    double mean = std::accumulate(data.begin(), data.end(), 0.0) / data.size();

    double variance = 0.0;
    for (const auto& value : data) {
        variance += (value - mean) * (value - mean);
    }
    variance /= data.size();
    double std_dev = std::sqrt(variance);

    // Avoid division by zero
    if (std_dev < 1e-10) {
        std_dev = 1.0;
    }

    // Normalize
    std::vector<double> result(data.size());
    for (size_t i = 0; i < data.size(); i++) {
        result[i] = (data[i] - mean) / std_dev;

        // Safety check
        if (std::isnan(result[i]) || std::isinf(result[i])) {
            result[i] = 0.0;
        }
    }

    return result;
}

std::vector<double> Preprocessor::preprocess(const std::vector<double>& data) {
    std::cout << "Preprocessing signal with advanced filters..." << std::endl;
    std::cout << "  - Applying Butterworth bandpass (1-50 Hz)" << std::endl;

    // Apply bandpass filter (1-50 Hz)
    std::vector<double> filtered = bandpassFilter(data, 1.0, 50.0);

    std::cout << "  - Removing 60 Hz power line interference" << std::endl;

    // Remove 60 Hz power line noise
    filtered = notchFilter(filtered, 60.0);

    std::cout << "  - Normalizing signal" << std::endl;

    // Normalize
    std::vector<double> normalized = normalize(filtered);

    std::cout << "Preprocessing complete!" << std::endl;
    return normalized;
}
