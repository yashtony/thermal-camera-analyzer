#include "ThermalFrame.h"
#include <algorithm>
#include <numeric>
#include <cmath>

float ThermalFrame::getMin() const {
    float minVal = data[0][0];
    for (const auto& row : data)
        for (float v : row)
            minVal = std::min(minVal, v);
    return minVal;
}

float ThermalFrame::getMax() const {
    float maxVal = data[0][0];
    for (const auto& row : data)
        for (float v : row)
            maxVal = std::max(maxVal, v);
    return maxVal;
}

float ThermalFrame::getMean() const {
    float sum = 0.0f;
    int count = rows * cols;
    for (const auto& row : data)
        for (float v : row)
            sum += v;
    return sum / count;
}

float ThermalFrame::getStdDev() const {
    float mean = getMean();
    float sumSq = 0.0f;
    int count = rows * cols;
    for (const auto& row : data)
        for (float v : row)
            sumSq += (v - mean) * (v - mean);
    return std::sqrt(sumSq / count);
}
