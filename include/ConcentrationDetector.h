#ifndef CONCENTRATIONDETECTOR_H
#define CONCENTRATIONDETECTOR_H

#include <vector>
#include <string>

class ConcentrationDetector {
public:
    ConcentrationDetector();

    // Calculate concentration score from alpha and beta power
    double calculateScore(double alpha_power, double beta_power);

    // Get concentration level as string
    std::string getConcentrationLevel(double score);

    // Analyze concentration over time
    void analyzeConcentrationOverTime(const std::vector<double>& time_points,
                                     const std::vector<double>& alpha_powers,
                                     const std::vector<double>& beta_powers,
                                     std::vector<double>& scores);

    // Save analysis results to CSV
    void saveResults(const std::vector<double>& time_points,
                    const std::vector<double>& scores,
                    const std::string& filename);

private:
    // Thresholds for concentration levels
    const double HIGH_CONCENTRATION_THRESHOLD = 1.5;
    const double MEDIUM_CONCENTRATION_THRESHOLD = 0.8;

    // Calculate linear regression trend
    double calculateTrend(const std::vector<double>& x,
                         const std::vector<double>& y);
};

#endif // CONCENTRATIONDETECTOR_H
