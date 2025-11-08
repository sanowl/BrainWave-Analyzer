#ifndef ADVANCEDANALYZER_H
#define ADVANCEDANALYZER_H

#include <vector>
#include <complex>
#include <map>
#include <string>

class AdvancedAnalyzer {
public:
    AdvancedAnalyzer(int sampling_rate);

    // Continuous Wavelet Transform using Morlet wavelet
    void computeCWT(const std::vector<double>& signal,
                    std::vector<std::vector<double>>& cwt_coefficients,
                    std::vector<double>& scales,
                    std::vector<double>& frequencies);

    // Spectral Entropy - measures signal complexity
    double computeSpectralEntropy(const std::vector<double>& psd);

    // Shannon Entropy in time domain
    double computeTimeEntropy(const std::vector<double>& signal);

    // Hjorth Parameters (Activity, Mobility, Complexity)
    struct HjorthParameters {
        double activity;
        double mobility;
        double complexity;
    };
    HjorthParameters computeHjorthParameters(const std::vector<double>& signal);

    // Phase Synchronization Index between two signals
    double computePhaseSynchronization(const std::vector<double>& signal1,
                                      const std::vector<double>& signal2);

    // Hilbert Transform for instantaneous phase/amplitude
    void hilbertTransform(const std::vector<double>& signal,
                         std::vector<double>& instantaneous_amplitude,
                         std::vector<double>& instantaneous_phase);

    // Adaptive LMS filter
    std::vector<double> adaptiveLMSFilter(const std::vector<double>& signal,
                                         const std::vector<double>& reference,
                                         double mu = 0.01,
                                         int filter_order = 32);

    // Sample Entropy - nonlinear measure
    double computeSampleEntropy(const std::vector<double>& signal,
                               int m = 2,
                               double r = 0.2);

    // Detrended Fluctuation Analysis (DFA)
    double computeDFA(const std::vector<double>& signal);

private:
    int sampling_rate_;

    // Morlet wavelet function
    std::vector<std::complex<double>> morletWavelet(double scale, int length);

    // Helper: compute derivative for Hjorth
    std::vector<double> computeDerivative(const std::vector<double>& signal);
};

#endif // ADVANCEDANALYZER_H
