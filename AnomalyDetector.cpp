#include "AnomalyDetector.h"
#include <cmath>
#include <sstream>

std::vector<Anomaly> AnomalyDetector::analyze(const ThermalFrame& frame) const {
    std::vector<Anomaly> results;

    auto thresh = thresholdScan(frame);
    results.insert(results.end(), thresh.begin(), thresh.end());

    auto stats = statisticalScan(frame);
    results.insert(results.end(), stats.begin(), stats.end());

    return results;
}

std::vector<Anomaly> AnomalyDetector::thresholdScan(const ThermalFrame& frame) const {
    std::vector<Anomaly> anomalies;

    for (int r = 0; r < frame.rows; ++r) {
        for (int c = 0; c < frame.cols; ++c) {
            float temp = frame.getPixel(r, c);

            if (temp > config.maxTempThreshold) {
                std::ostringstream desc;
                desc << "Temperature " << temp << "C exceeds max threshold "
                     << config.maxTempThreshold << "C";
                anomalies.emplace_back(frame.frameId, r, c, temp,
                    AnomalyType::THRESHOLD_EXCEEDED, desc.str());
            } else if (temp < config.minTempThreshold) {
                std::ostringstream desc;
                desc << "Temperature " << temp << "C below min threshold "
                     << config.minTempThreshold << "C";
                anomalies.emplace_back(frame.frameId, r, c, temp,
                    AnomalyType::THRESHOLD_EXCEEDED, desc.str());
            }
        }
    }
    return anomalies;
}

std::vector<Anomaly> AnomalyDetector::statisticalScan(const ThermalFrame& frame) const {
    std::vector<Anomaly> anomalies;
    float mean   = frame.getMean();
    float stdDev = frame.getStdDev();
    float limit  = config.stdDevMultiplier * stdDev;

    for (int r = 0; r < frame.rows; ++r) {
        for (int c = 0; c < frame.cols; ++c) {
            float temp = frame.getPixel(r, c);
            float deviation = std::abs(temp - mean);

            if (deviation > limit) {
                std::ostringstream desc;
                desc << "Pixel deviates " << deviation
                     << "C from mean (" << mean << "C), exceeds "
                     << config.stdDevMultiplier << " std devs (" << stdDev << "C)";
                anomalies.emplace_back(frame.frameId, r, c, temp,
                    AnomalyType::STATISTICAL_OUTLIER, desc.str());
            }
        }
    }
    return anomalies;
}

std::vector<Anomaly> AnomalyDetector::compareFrames(
    const ThermalFrame& prev, const ThermalFrame& curr) const {

    std::vector<Anomaly> anomalies;

    if (prev.rows != curr.rows || prev.cols != curr.cols) return anomalies;

    for (int r = 0; r < curr.rows; ++r) {
        for (int c = 0; c < curr.cols; ++c) {
            float delta = std::abs(curr.getPixel(r, c) - prev.getPixel(r, c));
            if (delta > config.maxFrameDelta) {
                std::ostringstream desc;
                desc << "Rapid temperature change of " << delta
                     << "C between frames " << prev.frameId
                     << " and " << curr.frameId;
                anomalies.emplace_back(curr.frameId, r, c,
                    curr.getPixel(r, c), AnomalyType::RAPID_CHANGE, desc.str());
            }
        }
    }
    return anomalies;
}

std::vector<Anomaly> AnomalyDetector::detectDeadPixels(
    const std::vector<ThermalFrame>& frames) const {

    std::vector<Anomaly> anomalies;
    if (frames.size() < 2) return anomalies;

    int rows = frames[0].rows;
    int cols = frames[0].cols;

    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c < cols; ++c) {
            float baseVal = frames[0].getPixel(r, c);
            bool stuck = true;

            for (size_t f = 1; f < frames.size(); ++f) {
                float val = frames[f].getPixel(r, c);
                if (std::abs(val - baseVal) > config.deadPixelTolerance) {
                    stuck = false;
                    break;
                }
            }

            if (stuck) {
                std::ostringstream desc;
                desc << "Pixel stuck at " << baseVal
                     << "C across " << frames.size() << " frames - possible dead pixel";
                anomalies.emplace_back(frames.back().frameId, r, c,
                    baseVal, AnomalyType::DEAD_PIXEL, desc.str());
            }
        }
    }
    return anomalies;
}
