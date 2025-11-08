#ifndef PREPROCESSOR_H
#define PREPROCESSOR_H

#include <vector>

class Preprocessor {
public:
    Preprocessor(int sampling_rate);

    // Apply bandpass filter (removes frequencies outside desired range)
    std::vector<double> bandpassFilter(const std::vector<double>& data,
                                       double lowcut = 1.0,
                                       double highcut = 50.0);

    // Remove power line noise (60 Hz)
    std::vector<double> notchFilter(const std::vector<double>& data,
                                    double freq = 60.0);

    // Normalize signal (zero mean, unit variance)
    std::vector<double> normalize(const std::vector<double>& data);

    // Complete preprocessing pipeline
    std::vector<double> preprocess(const std::vector<double>& data);

private:
    int sampling_rate_;

    // Advanced Butterworth filter components
    std::vector<double> butterworthLowPass(const std::vector<double>& data,
                                          double cutoff_normalized,
                                          int order);
    std::vector<double> butterworthHighPass(const std::vector<double>& data,
                                           double cutoff_normalized,
                                           int order);

    // Biquad filter application (Direct Form II Transposed)
    std::vector<double> applyBiquad(const std::vector<double>& data,
                                   double b0, double b1, double b2,
                                   double a1, double a2);

    // Helper: Optimized moving average filter
    std::vector<double> movingAverage(const std::vector<double>& data, int window_size);
};

#endif // PREPROCESSOR_H
