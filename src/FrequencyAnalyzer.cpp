#include "FrequencyAnalyzer.h"
#include <cmath>
#include <complex>
#include <iostream>
#include <algorithm>
#include <numeric>

FrequencyAnalyzer::FrequencyAnalyzer(int sampling_rate) : sampling_rate_(sampling_rate) {
    // Define brain wave frequency bands based on neuroscience research
    bands_["delta"] = {0.5, 4.0};    // Deep sleep, unconscious
    bands_["theta"] = {4.0, 8.0};    // Drowsiness, meditation
    bands_["alpha"] = {8.0, 13.0};   // Relaxed, eyes closed
    bands_["beta"] = {13.0, 30.0};   // Alert, focused, problem-solving
    bands_["gamma"] = {30.0, 50.0};  // High-level processing, perception
}

// Cooley-Tukey FFT algorithm (Radix-2 Decimation-in-Time)
void FrequencyAnalyzer::fftCooleyTukey(std::vector<std::complex<double>>& data) {
    int N = data.size();

    // Base case
    if (N <= 1) return;

    // Check if N is power of 2
    if ((N & (N - 1)) != 0) {
        std::cerr << "Error: FFT size must be power of 2" << std::endl;
        return;
    }

    // Bit-reversal permutation
    int bits = static_cast<int>(std::log2(N));
    for (int i = 0; i < N; i++) {
        int reversed = 0;
        for (int j = 0; j < bits; j++) {
            if (i & (1 << j)) {
                reversed |= 1 << (bits - 1 - j);
            }
        }
        if (reversed > i) {
            std::swap(data[i], data[reversed]);
        }
    }

    // Iterative FFT computation
    for (int len = 2; len <= N; len *= 2) {
        double angle = -2.0 * M_PI / len;
        std::complex<double> wlen(std::cos(angle), std::sin(angle));

        for (int i = 0; i < N; i += len) {
            std::complex<double> w(1.0, 0.0);

            for (int j = 0; j < len / 2; j++) {
                std::complex<double> u = data[i + j];
                std::complex<double> v = data[i + j + len / 2] * w;

                data[i + j] = u + v;
                data[i + j + len / 2] = u - v;

                w *= wlen;
            }
        }
    }
}

// Welch's method for power spectral density estimation
void FrequencyAnalyzer::welchPSD(const std::vector<double>& data,
                                 std::vector<double>& frequencies,
                                 std::vector<double>& psd,
                                 int segment_length,
                                 int overlap) {
    // STEP 1: Determine initial segment length
    if (segment_length == 0) {
        // Default to 1 second segments or data length, whichever is smaller
        segment_length = std::min(static_cast<int>(data.size()), sampling_rate_);
    }

    // STEP 2: Ensure segment length is power of 2 for FFT
    int fft_size = 1;
    while (fft_size < segment_length) {
        fft_size *= 2;
    }
    segment_length = fft_size;

    // STEP 3: Adjust segment_length if data is too small (BEFORE calculating overlap!)
    if (static_cast<int>(data.size()) < segment_length) {
        segment_length = 1;
        while (segment_length * 2 <= static_cast<int>(data.size())) {
            segment_length *= 2;
        }
        if (segment_length < 2) segment_length = 2;
    }

    // STEP 4: NOW calculate overlap based on FINAL segment_length
    if (overlap == 0) {
        overlap = segment_length / 2;  // 50% overlap by default
    }

    // STEP 5: Ensure overlap doesn't exceed segment_length
    if (overlap >= segment_length) {
        overlap = segment_length / 2;
    }

    // STEP 6: Calculate step and prevent it from being zero or negative
    int step = segment_length - overlap;
    if (step <= 0) {
        step = segment_length / 4;  // Use 25% step if overlap too large
        if (step < 1) step = 1;
    }

    // STEP 7: Calculate number of segments with safety check
    int num_segments = std::max(1, static_cast<int>((data.size() - segment_length) / step) + 1);

    // Initialize PSD accumulator
    int freq_bins = segment_length / 2 + 1;
    psd.assign(freq_bins, 0.0);
    frequencies.resize(freq_bins);

    // Generate frequency bins
    for (int i = 0; i < freq_bins; i++) {
        frequencies[i] = i * static_cast<double>(sampling_rate_) / segment_length;
    }

    // Hanning window for reducing spectral leakage
    std::vector<double> window(segment_length);
    double window_power = 0.0;
    for (int i = 0; i < segment_length; i++) {
        window[i] = 0.5 * (1.0 - std::cos(2.0 * M_PI * i / (segment_length - 1)));
        window_power += window[i] * window[i];
    }

    // Safety check: prevent division by very small or zero window power
    if (window_power < 1e-10) {
        window_power = 1.0;
    }

    // Process each segment
    for (int seg = 0; seg < num_segments; seg++) {
        int start = seg * step;
        int end = std::min(start + segment_length, static_cast<int>(data.size()));

        // Extract and window the segment
        std::vector<std::complex<double>> segment(segment_length, 0.0);
        for (int i = 0; i < end - start; i++) {
            segment[i] = std::complex<double>(data[start + i] * window[i], 0.0);
        }

        // Apply FFT
        fftCooleyTukey(segment);

        // Accumulate power spectrum
        for (int i = 0; i < freq_bins; i++) {
            double magnitude = std::abs(segment[i]);
            psd[i] += (magnitude * magnitude) / window_power;
        }
    }

    // Average over segments and normalize
    double scale = 1.0 / num_segments;
    for (int i = 0; i < freq_bins; i++) {
        psd[i] *= scale;
        // Ensure no NaN or infinite values
        if (std::isnan(psd[i]) || std::isinf(psd[i])) {
            psd[i] = 0.0;
        }
    }
}

void FrequencyAnalyzer::simpleFFT(const std::vector<double>& data,
                                  std::vector<double>& frequencies,
                                  std::vector<double>& power) {
    // Use Welch's method for robust PSD estimation
    welchPSD(data, frequencies, power);
}

void FrequencyAnalyzer::computeFFT(const std::vector<double>& data,
                                   std::vector<double>& frequencies,
                                   std::vector<double>& power) {
#ifdef USE_FFTW
    // Use FFTW if available (faster for large datasets)
    std::cout << "Using FFTW library for FFT" << std::endl;
    // FFTW implementation would go here
#else
    // Use Welch's method with Cooley-Tukey FFT
    welchPSD(data, frequencies, power);
#endif
}

double FrequencyAnalyzer::getBandPower(const std::vector<double>& frequencies,
                                       const std::vector<double>& power,
                                       const std::string& band_name) {
    if (bands_.find(band_name) == bands_.end()) {
        std::cerr << "Unknown band: " << band_name << std::endl;
        return 0.0;
    }

    double low = bands_[band_name].low_freq;
    double high = bands_[band_name].high_freq;

    // Sum power in the frequency band
    double total_power = 0.0;
    int count = 0;

    for (size_t i = 0; i < frequencies.size(); i++) {
        if (frequencies[i] >= low && frequencies[i] <= high) {
            total_power += power[i];
            count++;
        }
    }

    // Safety checks: handle edge cases and NaN values
    if (count == 0 || total_power <= 0.0 || std::isnan(total_power) || std::isinf(total_power)) {
        return 1e-10;
    }

    return total_power;
}

std::map<std::string, double> FrequencyAnalyzer::analyzeAllBands(const std::vector<double>& data) {
    std::vector<double> frequencies, power;
    computeFFT(data, frequencies, power);

    std::map<std::string, double> band_powers;

    // Debug: Check if we have valid PSD
    double total_psd = std::accumulate(power.begin(), power.end(), 0.0);
    if (total_psd < 1e-20) {
        std::cerr << "Warning: PSD is nearly zero or invalid. Freq bins: " << frequencies.size() << std::endl;
    }

    for (const auto& band : bands_) {
        band_powers[band.first] = getBandPower(frequencies, power, band.first);
    }

    return band_powers;
}

void FrequencyAnalyzer::slidingWindowAnalysis(const std::vector<double>& data,
                                              std::vector<double>& time_points,
                                              std::vector<double>& alpha_powers,
                                              std::vector<double>& beta_powers,
                                              double window_size) {
    int window_samples = static_cast<int>(window_size * sampling_rate_);

    // Ensure window size is reasonable
    if (window_samples > static_cast<int>(data.size())) {
        std::cerr << "Warning: Window size larger than data length" << std::endl;
        window_samples = data.size();
    }

    // Use 75% overlap for smoother temporal resolution
    int step_samples = window_samples / 4;

    time_points.clear();
    alpha_powers.clear();
    beta_powers.clear();

    std::cout << "Performing sliding window analysis with Welch's method..." << std::endl;
    std::cout << "Window size: " << window_size << " seconds (" << window_samples << " samples)" << std::endl;
    std::cout << "Step size: " << step_samples << " samples (75% overlap)" << std::endl;

    int window_count = 0;
    for (size_t start = 0; start + window_samples <= data.size(); start += step_samples) {
        // Extract window
        std::vector<double> window_data(data.begin() + start,
                                       data.begin() + start + window_samples);

        // Analyze this window
        auto band_powers = analyzeAllBands(window_data);

        // Record results
        double time = (start + window_samples / 2.0) / sampling_rate_;
        time_points.push_back(time);
        alpha_powers.push_back(band_powers["alpha"]);
        beta_powers.push_back(band_powers["beta"]);

        window_count++;
    }

    std::cout << "Analyzed " << window_count << " windows" << std::endl;
    std::cout << "Temporal resolution: " << (step_samples / static_cast<double>(sampling_rate_)) << " seconds" << std::endl;
}
