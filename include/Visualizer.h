#ifndef VISUALIZER_H
#define VISUALIZER_H

#include <vector>
#include <string>
#include <map>

class Visualizer {
public:
    Visualizer();

    // Plot time series as ASCII art
    void plotTimeSeries(const std::vector<double>& data,
                       const std::string& title,
                       int width = 80,
                       int height = 20);

    // Plot multiple signals on same graph
    void plotMultipleSeries(const std::vector<std::vector<double>>& datasets,
                           const std::vector<std::string>& labels,
                           const std::string& title,
                           int width = 80,
                           int height = 20);

    // Plot frequency spectrum (bar chart style)
    void plotSpectrum(const std::vector<double>& frequencies,
                     const std::vector<double>& power,
                     const std::string& title,
                     double max_freq = 50.0);

    // Plot band powers as horizontal bars
    void plotBandPowers(const std::map<std::string, double>& band_powers,
                       const std::string& title);

    // Plot concentration score over time with thresholds
    void plotConcentrationTimeline(const std::vector<double>& time_points,
                                   const std::vector<double>& scores,
                                   double high_threshold,
                                   double medium_threshold);

    // Plot spectrogram (time-frequency heatmap)
    void plotSpectrogram(const std::vector<std::vector<double>>& tfr,
                        const std::vector<double>& times,
                        const std::vector<double>& frequencies,
                        const std::string& title);

    // Draw progress bar
    void drawProgressBar(double percentage, int width = 50);

private:
    // Helper to normalize data to [0, 1]
    std::vector<double> normalize(const std::vector<double>& data);

    // Helper to map value to character intensity
    char getCharForIntensity(double value);

    // Helper to get color code for terminal
    std::string getColorCode(double value, double min_val, double max_val);
};

#endif // VISUALIZER_H
