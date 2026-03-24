#pragma once
#include <vector>
#include <string>
#include <ctime>

// Represents a single pixel reading from a thermal sensor
struct ThermalPixel {
    int row;
    int col;
    float temperature;
    bool flagged;

    ThermalPixel(int r, int c, float t)
        : row(r), col(c), temperature(t), flagged(false) {}
};

// Represents one complete frame from a thermal camera
class ThermalFrame {
public:
    int frameId;
    std::time_t timestamp;
    int rows;
    int cols;
    std::vector<std::vector<float>> data;

    ThermalFrame(int id, int r, int c)
        : frameId(id), rows(r), cols(c), timestamp(std::time(nullptr)) {
        data.assign(r, std::vector<float>(c, 0.0f));
    }

    void setPixel(int row, int col, float temp) {
        if (row >= 0 && row < rows && col >= 0 && col < cols)
            data[row][col] = temp;
    }

    float getPixel(int row, int col) const {
        if (row >= 0 && row < rows && col >= 0 && col < cols)
            return data[row][col];
        return -1.0f;
    }

    float getMin() const;
    float getMax() const;
    float getMean() const;
    float getStdDev() const;
};
