#pragma once
#include "ThermalFrame.h"

// Image quality enhancement algorithms for thermal frames
class ImageEnhancer {
public:
    // Normalize pixel values to a 0-255 range for display/analysis
    static ThermalFrame normalize(const ThermalFrame& frame);

    // Apply Gaussian smoothing to reduce sensor noise
    static ThermalFrame gaussianBlur(const ThermalFrame& frame, int kernelSize = 3);

    // Edge detection using Sobel operator (highlights thermal boundaries)
    static ThermalFrame sobelEdgeDetect(const ThermalFrame& frame);

    // Histogram equalization to improve thermal contrast
    static ThermalFrame histogramEqualize(const ThermalFrame& frame, int bins = 256);

    // Apply moving average across frames for temporal noise reduction
    static ThermalFrame temporalSmooth(const std::vector<ThermalFrame>& frames);
};
