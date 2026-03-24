#pragma once
#include "ThermalFrame.h"
#include "AnomalyDetector.h"
#include <string>
#include <vector>

// Reads thermal sensor data from CSV files
class DataIO {
public:
    // Load a CSV where each row is a frame row, values are temperatures
    // Format: frameId, row0_col0, row0_col1, ..., row1_col0, ...
    static ThermalFrame loadFrameFromCSV(const std::string& filepath,
                                          int frameId, int rows, int cols);

    // Load multiple frames from a directory of CSVs
    static std::vector<ThermalFrame> loadFrameSequence(
        const std::string& dir, int rows, int cols, int frameCount);

    // Write anomaly report to a structured text file
    static void writeAnomalyReport(const std::string& filepath,
                                    const std::vector<Anomaly>& anomalies,
                                    const ThermalFrame& frame);

    // Write frame stats summary
    static void writeFrameStats(const std::string& filepath,
                                 const std::vector<ThermalFrame>& frames);
};
