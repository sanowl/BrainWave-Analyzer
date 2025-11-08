#include <iostream>
#include <string>
#include "DataLoader.h"
#include "Preprocessor.h"
#include "FrequencyAnalyzer.h"
#include "ConcentrationDetector.h"
#include "AdvancedAnalyzer.h"
#include "Visualizer.h"

void printHeader() {
    std::cout << "========================================" << std::endl;
    std::cout << "  BrainWave Analyzer                   " << std::endl;
    std::cout << "  EEG Concentration Detector           " << std::endl;
    std::cout << "========================================" << std::endl;
    std::cout << std::endl;
}

void printUsage(const char* program_name) {
    std::cout << "Usage: " << program_name << " [input_file.csv]" << std::endl;
    std::cout << "  If no input file is provided, synthetic data will be generated." << std::endl;
}

int main(int argc, char* argv[]) {
    printHeader();

    // Configuration
    const int SAMPLING_RATE = 250;  // Hz
    const int DURATION = 60;        // seconds
    const double WINDOW_SIZE = 5.0; // seconds for sliding window

    // Initialize components
    DataLoader loader;
    Preprocessor preprocessor(SAMPLING_RATE);
    FrequencyAnalyzer analyzer(SAMPLING_RATE);
    ConcentrationDetector detector;
    AdvancedAnalyzer advanced(SAMPLING_RATE);
    Visualizer viz;

    // Load or generate data
    std::vector<double> raw_data;

    if (argc > 1) {
        // Load from file
        std::string input_file = argv[1];
        std::cout << "Loading EEG data from: " << input_file << std::endl;
        raw_data = loader.loadFromCSV(input_file);

        if (raw_data.empty()) {
            std::cerr << "Error: Failed to load data from file." << std::endl;
            printUsage(argv[0]);
            return 1;
        }
    } else {
        // Generate synthetic data
        std::cout << "No input file provided. Generating synthetic EEG data..." << std::endl;
        raw_data = loader.generateSyntheticData(DURATION, SAMPLING_RATE);

        // Save synthetic data for reference
        loader.saveToCSV(raw_data, "data/synthetic_eeg.csv");
    }

    std::cout << "\nData loaded: " << raw_data.size() << " samples" << std::endl;
    std::cout << "Duration: " << raw_data.size() / static_cast<double>(SAMPLING_RATE)
              << " seconds" << std::endl;
    std::cout << std::endl;

    // Preprocess the signal
    std::vector<double> processed_data = preprocessor.preprocess(raw_data);

    // Perform sliding window analysis
    std::vector<double> time_points, alpha_powers, beta_powers;
    analyzer.slidingWindowAnalysis(processed_data, time_points, alpha_powers, beta_powers, WINDOW_SIZE);

    // Calculate concentration scores
    std::vector<double> concentration_scores;
    detector.analyzeConcentrationOverTime(time_points, alpha_powers, beta_powers, concentration_scores);

    // === ADVANCED ANALYSIS ===
    std::cout << "\n" << std::string(80, '=') << std::endl;
    std::cout << "  ADVANCED SIGNAL ANALYSIS" << std::endl;
    std::cout << std::string(80, '=') << std::endl;

    // Hjorth Parameters
    auto hjorth = advanced.computeHjorthParameters(processed_data);
    std::cout << "\nHjorth Parameters:" << std::endl;
    std::cout << "  Activity (variance):     " << hjorth.activity << std::endl;
    std::cout << "  Mobility (slope):        " << hjorth.mobility << std::endl;
    std::cout << "  Complexity (curvature):  " << hjorth.complexity << std::endl;

    // Spectral Entropy
    std::vector<double> freq_for_entropy, psd_for_entropy;
    analyzer.computeFFT(processed_data, freq_for_entropy, psd_for_entropy);
    double spectral_entropy = advanced.computeSpectralEntropy(psd_for_entropy);
    std::cout << "\nSpectral Entropy: " << spectral_entropy << " (0=ordered, 1=random)" << std::endl;

    // Sample Entropy
    double sample_entropy = advanced.computeSampleEntropy(processed_data, 2, 0.2);
    std::cout << "Sample Entropy: " << sample_entropy << " (regularity measure)" << std::endl;

    // DFA (Detrended Fluctuation Analysis)
    double dfa_alpha = advanced.computeDFA(processed_data);
    std::cout << "DFA Scaling Exponent (α): " << dfa_alpha << std::endl;
    if (dfa_alpha > 1.0) {
        std::cout << "  → Persistent long-range correlations" << std::endl;
    } else if (dfa_alpha < 1.0) {
        std::cout << "  → Anti-persistent behavior" << std::endl;
    }

    // === VISUALIZATIONS ===
    std::cout << "\n" << std::string(80, '=') << std::endl;
    std::cout << "  VISUALIZATIONS" << std::endl;
    std::cout << std::string(80, '=') << std::endl;

    // Plot band powers
    auto all_bands = analyzer.analyzeAllBands(processed_data);
    viz.plotBandPowers(all_bands, "Brain Wave Band Powers");

    // Plot concentration timeline
    viz.plotConcentrationTimeline(time_points, concentration_scores, 1.5, 0.8);

    // Plot frequency spectrum
    viz.plotSpectrum(freq_for_entropy, psd_for_entropy, "Power Spectral Density", 50.0);

    // Continuous Wavelet Transform
    std::cout << "\nComputing Continuous Wavelet Transform..." << std::endl;
    std::vector<std::vector<double>> cwt_coeffs;
    std::vector<double> cwt_scales, cwt_freqs;

    // Use first 5 seconds for CWT (to keep it fast)
    int cwt_length = std::min(5 * SAMPLING_RATE, static_cast<int>(processed_data.size()));
    std::vector<double> cwt_segment(processed_data.begin(), processed_data.begin() + cwt_length);

    advanced.computeCWT(cwt_segment, cwt_coeffs, cwt_scales, cwt_freqs);

    // Create time vector for CWT
    std::vector<double> cwt_times(cwt_length);
    for (int i = 0; i < cwt_length; i++) {
        cwt_times[i] = static_cast<double>(i) / SAMPLING_RATE;
    }

    viz.plotSpectrogram(cwt_coeffs, cwt_times, cwt_freqs, "Wavelet Transform Spectrogram");

    // Save results
    detector.saveResults(time_points, concentration_scores, "data/concentration_results.csv");

    std::cout << "\n========================================" << std::endl;
    std::cout << "Analysis complete!" << std::endl;
    std::cout << "Check 'data/concentration_results.csv' for detailed results." << std::endl;
    std::cout << "========================================" << std::endl;

    return 0;
}
