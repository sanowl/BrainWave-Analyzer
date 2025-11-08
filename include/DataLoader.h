#ifndef DATALOADER_H
#define DATALOADER_H

#include <vector>
#include <string>

class DataLoader {
public:
    DataLoader();

    // Load EEG data from CSV file
    std::vector<double> loadFromCSV(const std::string& filename);

    // Generate synthetic EEG data for testing
    std::vector<double> generateSyntheticData(int duration_seconds = 60, int sampling_rate = 250);

    // Save data to CSV
    void saveToCSV(const std::vector<double>& data, const std::string& filename);

    // Get sampling rate
    int getSamplingRate() const { return sampling_rate_; }

private:
    int sampling_rate_;
};

#endif // DATALOADER_H
