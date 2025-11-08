#ifndef FREQUENCYANALYZER_H
#define FREQUENCYANALYZER_H

#include <vector>
#include <map>
#include <string>
#include <complex>

struct FrequencyBand {
    double low_freq;
    double high_freq;
};

class FrequencyAnalyzer {
public:
    FrequencyAnalyzer(int sampling_rate);

    // Compute FFT and get power spectrum
    void computeFFT(const std::vector<double>& data,
                    std::vector<double>& frequencies,
                    std::vector<double>& power);

    // Calculate power in specific frequency band
    double getBandPower(const std::vector<double>& frequencies,
                        const std::vector<double>& power,
                        const std::string& band_name);

    // Analyze all frequency bands
    std::map<std::string, double> analyzeAllBands(const std::vector<double>& data);

    // Sliding window analysis for time-varying concentration
    void slidingWindowAnalysis(const std::vector<double>& data,
                               std::vector<double>& time_points,
                               std::vector<double>& alpha_powers,
                               std::vector<double>& beta_powers,
                               double window_size = 5.0);

private:
    int sampling_rate_;
    std::map<std::string, FrequencyBand> bands_;

    // Cooley-Tukey FFT algorithm (Radix-2 DIT)
    void fftCooleyTukey(std::vector<std::complex<double>>& data);

    // Welch's method for robust power spectral density estimation
    void welchPSD(const std::vector<double>& data,
                  std::vector<double>& frequencies,
                  std::vector<double>& psd,
                  int segment_length = 0,
                  int overlap = 0);

    // Fallback FFT implementation
    void simpleFFT(const std::vector<double>& data,
                   std::vector<double>& frequencies,
                   std::vector<double>& power);
};

#endif // FREQUENCYANALYZER_H
