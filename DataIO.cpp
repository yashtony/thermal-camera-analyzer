#include "DataIO.h"
#include <fstream>
#include <sstream>
#include <iostream>
#include <iomanip>
#include <ctime>

ThermalFrame DataIO::loadFrameFromCSV(const std::string& filepath,
                                       int frameId, int rows, int cols) {
    ThermalFrame frame(frameId, rows, cols);
    std::ifstream file(filepath);
    if (!file.is_open()) {
        std::cerr << "[DataIO] Could not open: " << filepath << "\n";
        return frame;
    }
    std::string line;
    int row = 0;
    while (std::getline(file, line) && row < rows) {
        std::stringstream ss(line);
        std::string token;
        int col = 0;
        while (std::getline(ss, token, ',') && col < cols) {
            try { frame.setPixel(row, col, std::stof(token)); } catch (...) {}
            col++;
        }
        row++;
    }
    return frame;
}

std::vector<ThermalFrame> DataIO::loadFrameSequence(
    const std::string& dir, int rows, int cols, int frameCount) {
    std::vector<ThermalFrame> frames;
    for (int i = 0; i < frameCount; ++i) {
        std::string path = dir + "/frame_" + std::to_string(i) + ".csv";
        frames.push_back(loadFrameFromCSV(path, i, rows, cols));
    }
    return frames;
}

void DataIO::writeAnomalyReport(const std::string& filepath,
                                  const std::vector<Anomaly>& anomalies,
                                  const ThermalFrame& frame) {
    std::ofstream out(filepath);
    if (!out.is_open()) { std::cerr << "[DataIO] Could not write: " << filepath << "\n"; return; }

    std::time_t now = std::time(nullptr);
    out << "====================================================\n";
    out << " THERMAL CAMERA ANOMALY REPORT\n";
    out << " Generated: " << std::ctime(&now);
    out << " Frame ID:  " << frame.frameId << "\n";
    out << " Grid:      " << frame.rows << " x " << frame.cols << "\n";
    out << " Min:  " << std::fixed << std::setprecision(2) << frame.getMin() << " C\n";
    out << " Max:  " << frame.getMax() << " C\n";
    out << " Mean: " << frame.getMean() << " C\n";
    out << " StdDev: " << frame.getStdDev() << " C\n";
    out << " Anomalies: " << anomalies.size() << "\n";
    out << "====================================================\n\n";

    if (anomalies.empty()) { out << "No anomalies detected.\n"; return; }

    for (size_t i = 0; i < anomalies.size(); ++i) {
        const auto& a = anomalies[i];
        out << "[" << std::setw(3) << (i+1) << "] ";
        switch (a.type) {
            case AnomalyType::THRESHOLD_EXCEEDED:  out << "THRESHOLD  "; break;
            case AnomalyType::STATISTICAL_OUTLIER: out << "OUTLIER    "; break;
            case AnomalyType::RAPID_CHANGE:        out << "RAPID CHG  "; break;
            case AnomalyType::DEAD_PIXEL:          out << "DEAD PIXEL "; break;
        }
        out << "| Row " << std::setw(3) << a.row
            << " Col " << std::setw(3) << a.col
            << " | " << std::setw(8) << a.temperature << " C"
            << " | " << a.description << "\n";
    }
    out << "\n====================================================\n END OF REPORT\n====================================================\n";
}

void DataIO::writeFrameStats(const std::string& filepath,
                               const std::vector<ThermalFrame>& frames) {
    std::ofstream out(filepath);
    if (!out.is_open()) return;
    out << "FrameID,Min,Max,Mean,StdDev\n";
    for (const auto& f : frames) {
        out << f.frameId << ","
            << std::fixed << std::setprecision(2)
            << f.getMin() << "," << f.getMax() << ","
            << f.getMean() << "," << f.getStdDev() << "\n";
    }
}
