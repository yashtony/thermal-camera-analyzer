#include "ImageEnhancer.h"
#include <algorithm>
#include <cmath>
#include <map>

ThermalFrame ImageEnhancer::normalize(const ThermalFrame& frame) {
    ThermalFrame result(frame.frameId, frame.rows, frame.cols);
    float minVal = frame.getMin();
    float maxVal = frame.getMax();
    float range  = maxVal - minVal;

    if (range < 1e-6f) return frame; // already uniform

    for (int r = 0; r < frame.rows; ++r)
        for (int c = 0; c < frame.cols; ++c)
            result.setPixel(r, c, ((frame.getPixel(r, c) - minVal) / range) * 255.0f);

    return result;
}

ThermalFrame ImageEnhancer::gaussianBlur(const ThermalFrame& frame, int kernelSize) {
    ThermalFrame result(frame.frameId, frame.rows, frame.cols);
    int half = kernelSize / 2;

    // Simple box blur approximation (fast, good enough for sensor noise)
    for (int r = 0; r < frame.rows; ++r) {
        for (int c = 0; c < frame.cols; ++c) {
            float sum = 0.0f;
            int count = 0;
            for (int kr = -half; kr <= half; ++kr) {
                for (int kc = -half; kc <= half; ++kc) {
                    int nr = r + kr, nc = c + kc;
                    if (nr >= 0 && nr < frame.rows && nc >= 0 && nc < frame.cols) {
                        sum += frame.getPixel(nr, nc);
                        count++;
                    }
                }
            }
            result.setPixel(r, c, sum / count);
        }
    }
    return result;
}

ThermalFrame ImageEnhancer::sobelEdgeDetect(const ThermalFrame& frame) {
    ThermalFrame result(frame.frameId, frame.rows, frame.cols);

    // Sobel kernels
    int Gx[3][3] = {{ -1, 0, 1 }, { -2, 0, 2 }, { -1, 0, 1 }};
    int Gy[3][3] = {{ -1, -2, -1 }, { 0, 0, 0 }, { 1, 2, 1 }};

    for (int r = 1; r < frame.rows - 1; ++r) {
        for (int c = 1; c < frame.cols - 1; ++c) {
            float gx = 0.0f, gy = 0.0f;
            for (int kr = -1; kr <= 1; ++kr) {
                for (int kc = -1; kc <= 1; ++kc) {
                    float pixel = frame.getPixel(r + kr, c + kc);
                    gx += Gx[kr + 1][kc + 1] * pixel;
                    gy += Gy[kr + 1][kc + 1] * pixel;
                }
            }
            result.setPixel(r, c, std::sqrt(gx * gx + gy * gy));
        }
    }
    return result;
}

ThermalFrame ImageEnhancer::histogramEqualize(const ThermalFrame& frame, int bins) {
    ThermalFrame result(frame.frameId, frame.rows, frame.cols);
    float minVal = frame.getMin();
    float maxVal = frame.getMax();
    float range  = maxVal - minVal;
    if (range < 1e-6f) return frame;

    // Build histogram
    std::vector<int> hist(bins, 0);
    for (int r = 0; r < frame.rows; ++r)
        for (int c = 0; c < frame.cols; ++c) {
            int bin = (int)(((frame.getPixel(r, c) - minVal) / range) * (bins - 1));
            hist[bin]++;
        }

    // CDF
    std::vector<float> cdf(bins, 0.0f);
    cdf[0] = hist[0];
    for (int i = 1; i < bins; ++i)
        cdf[i] = cdf[i - 1] + hist[i];

    int total = frame.rows * frame.cols;
    for (int r = 0; r < frame.rows; ++r)
        for (int c = 0; c < frame.cols; ++c) {
            int bin = (int)(((frame.getPixel(r, c) - minVal) / range) * (bins - 1));
            result.setPixel(r, c, (cdf[bin] / total) * 255.0f);
        }

    return result;
}

ThermalFrame ImageEnhancer::temporalSmooth(const std::vector<ThermalFrame>& frames) {
    if (frames.empty()) return ThermalFrame(0, 0, 0);
    ThermalFrame result(frames.back().frameId, frames[0].rows, frames[0].cols);

    for (int r = 0; r < frames[0].rows; ++r) {
        for (int c = 0; c < frames[0].cols; ++c) {
            float sum = 0.0f;
            for (const auto& f : frames)
                sum += f.getPixel(r, c);
            result.setPixel(r, c, sum / frames.size());
        }
    }
    return result;
}
