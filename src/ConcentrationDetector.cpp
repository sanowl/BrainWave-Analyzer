#include "ConcentrationDetector.h"
#include <fstream>
#include <iostream>
#include <iomanip>
#include <cmath>
#include <algorithm>
#include <numeric>

ConcentrationDetector::ConcentrationDetector() {}

double ConcentrationDetector::calculateScore(double alpha_power, double beta_power) {
    // Avoid division by zero
    if (alpha_power < 1e-10) {
        return 0.0;
    }

    // Concentration score is beta/alpha ratio
    // Higher beta and lower alpha indicates better concentration
    return beta_power / alpha_power;
}

std::string ConcentrationDetector::getConcentrationLevel(double score) {
    if (score >= HIGH_CONCENTRATION_THRESHOLD) {
        return "HIGH - Highly focused and concentrated";
    } else if (score >= MEDIUM_CONCENTRATION_THRESHOLD) {
        return "MEDIUM - Moderately focused";
    } else {
        return "LOW - Relaxed or distracted";
    }
}

void ConcentrationDetector::analyzeConcentrationOverTime(
    const std::vector<double>& time_points,
    const std::vector<double>& alpha_powers,
    const std::vector<double>& beta_powers,
    std::vector<double>& scores) {

    scores.clear();
    scores.reserve(time_points.size());

    std::cout << "\n========================================" << std::endl;
    std::cout << "  CONCENTRATION ANALYSIS OVER TIME     " << std::endl;
    std::cout << "========================================" << std::endl;
    std::cout << std::fixed << std::setprecision(3);

    for (size_t i = 0; i < time_points.size(); i++) {
        double score = calculateScore(alpha_powers[i], beta_powers[i]);
        scores.push_back(score);

        std::string level = getConcentrationLevel(score);

        // Show detailed output every 5 seconds or for significant changes
        if (i == 0 || static_cast<int>(time_points[i]) % 5 == 0 ||
            (i > 0 && std::abs(score - scores[i-1]) > 0.3)) {
            std::cout << "Time: " << std::setw(7) << time_points[i] << "s | "
                      << "Alpha: " << std::setw(8) << alpha_powers[i] << " | "
                      << "Beta: " << std::setw(8) << beta_powers[i] << " | "
                      << "Score: " << std::setw(6) << score << " | "
                      << level << std::endl;
        }
    }

    // Calculate comprehensive statistics
    std::cout << "\n========================================" << std::endl;
    std::cout << "  STATISTICAL ANALYSIS                 " << std::endl;
    std::cout << "========================================" << std::endl;

    // Mean and standard deviation
    double avg_score = std::accumulate(scores.begin(), scores.end(), 0.0) / scores.size();

    double variance = 0.0;
    for (double score : scores) {
        variance += (score - avg_score) * (score - avg_score);
    }
    variance /= scores.size();
    double std_dev = std::sqrt(variance);

    // Median
    std::vector<double> sorted_scores = scores;
    std::sort(sorted_scores.begin(), sorted_scores.end());
    double median;
    size_t n = sorted_scores.size();
    if (n % 2 == 0) {
        median = (sorted_scores[n/2 - 1] + sorted_scores[n/2]) / 2.0;
    } else {
        median = sorted_scores[n/2];
    }

    // Min and max
    double min_score = *std::min_element(scores.begin(), scores.end());
    double max_score = *std::max_element(scores.begin(), scores.end());

    // Calculate percentage in each concentration level
    int high_count = 0, medium_count = 0, low_count = 0;
    for (double score : scores) {
        if (score >= HIGH_CONCENTRATION_THRESHOLD) {
            high_count++;
        } else if (score >= MEDIUM_CONCENTRATION_THRESHOLD) {
            medium_count++;
        } else {
            low_count++;
        }
    }

    double high_percent = 100.0 * high_count / scores.size();
    double medium_percent = 100.0 * medium_count / scores.size();
    double low_percent = 100.0 * low_count / scores.size();

    // Calculate trend (linear regression slope)
    double trend = calculateTrend(time_points, scores);

    // Output statistics
    std::cout << std::fixed << std::setprecision(3);
    std::cout << "\nCentral Tendency:" << std::endl;
    std::cout << "  Mean:              " << avg_score << std::endl;
    std::cout << "  Median:            " << median << std::endl;
    std::cout << "  Std Deviation:     " << std_dev << std::endl;

    std::cout << "\nRange:" << std::endl;
    std::cout << "  Minimum:           " << min_score << std::endl;
    std::cout << "  Maximum:           " << max_score << std::endl;
    std::cout << "  Range:             " << (max_score - min_score) << std::endl;

    std::cout << "\nDistribution:" << std::endl;
    std::cout << "  HIGH level:        " << high_percent << "% (" << high_count << " windows)" << std::endl;
    std::cout << "  MEDIUM level:      " << medium_percent << "% (" << medium_count << " windows)" << std::endl;
    std::cout << "  LOW level:         " << low_percent << "% (" << low_count << " windows)" << std::endl;

    std::cout << "\nTemporal Pattern:" << std::endl;
    std::cout << "  Trend (slope):     " << trend;
    if (trend > 0.01) {
        std::cout << " (Increasing concentration over time)" << std::endl;
    } else if (trend < -0.01) {
        std::cout << " (Decreasing concentration over time)" << std::endl;
    } else {
        std::cout << " (Stable concentration)" << std::endl;
    }

    // Calculate concentration stability (coefficient of variation)
    double cv = (std_dev / avg_score) * 100.0;
    std::cout << "  Stability (CV%):   " << cv << "%";
    if (cv < 20) {
        std::cout << " (Very stable)" << std::endl;
    } else if (cv < 40) {
        std::cout << " (Moderately stable)" << std::endl;
    } else {
        std::cout << " (Highly variable)" << std::endl;
    }

    std::cout << "\n========================================" << std::endl;
    std::cout << "Overall Assessment: " << getConcentrationLevel(avg_score) << std::endl;
    std::cout << "========================================" << std::endl;
}

double ConcentrationDetector::calculateTrend(const std::vector<double>& x,
                                             const std::vector<double>& y) {
    // Simple linear regression to find trend
    // Returns the slope of the best-fit line

    if (x.size() != y.size() || x.empty()) {
        return 0.0;
    }

    size_t n = x.size();

    // Calculate means
    double x_mean = std::accumulate(x.begin(), x.end(), 0.0) / n;
    double y_mean = std::accumulate(y.begin(), y.end(), 0.0) / n;

    // Calculate slope
    double numerator = 0.0;
    double denominator = 0.0;

    for (size_t i = 0; i < n; i++) {
        numerator += (x[i] - x_mean) * (y[i] - y_mean);
        denominator += (x[i] - x_mean) * (x[i] - x_mean);
    }

    if (denominator < 1e-10) {
        return 0.0;
    }

    return numerator / denominator;
}

void ConcentrationDetector::saveResults(const std::vector<double>& time_points,
                                       const std::vector<double>& scores,
                                       const std::string& filename) {
    std::ofstream file(filename);

    if (!file.is_open()) {
        std::cerr << "Error: Could not open " << filename << " for writing" << std::endl;
        return;
    }

    // Write header
    file << "Time (s),Concentration Score,Level,Classification\n";

    // Write data
    file << std::fixed << std::setprecision(6);
    for (size_t i = 0; i < time_points.size(); i++) {
        std::string level = getConcentrationLevel(scores[i]);

        // Extract just the classification (HIGH/MEDIUM/LOW)
        std::string classification;
        if (scores[i] >= HIGH_CONCENTRATION_THRESHOLD) {
            classification = "HIGH";
        } else if (scores[i] >= MEDIUM_CONCENTRATION_THRESHOLD) {
            classification = "MEDIUM";
        } else {
            classification = "LOW";
        }

        file << time_points[i] << ","
             << scores[i] << ","
             << classification << ","
             << "\"" << level << "\"\n";
    }

    file.close();
    std::cout << "\nDetailed results saved to " << filename << std::endl;
}
