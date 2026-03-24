#pragma once
#include "ThermalFrame.h"
#include <vector>
#include <string>

// Anomaly types detected
enum class AnomalyType {
    THRESHOLD_EXCEEDED,
    STATISTICAL_OUTLIER,
    RAPID_CHANGE,
    DEAD_PIXEL
};

struct Anomaly {
    int frameId;
    int row;
    int col;
    float temperature;
    AnomalyType type;
    std::string description;

    Anomaly(int fid, int r, int c, float t, AnomalyType at, const std::string& desc)
        : frameId(fid), row(r), col(c), temperature(t), type(at), description(desc) {}
};

// Detection configuration
struct DetectorConfig {
    float maxTempThreshold  = 120.0f;  // degrees C - hard upper limit
    float minTempThreshold  = -40.0f;  // degrees C - hard lower limit
    float stdDevMultiplier  = 3.0f;    // flag pixels beyond N std devs from mean
    float maxFrameDelta     = 25.0f;   // max acceptable temp change frame-to-frame
    float deadPixelTolerance = 0.01f;  // pixels stuck at exact same value
};

class AnomalyDetector {
public:
    explicit AnomalyDetector(const DetectorConfig& cfg = DetectorConfig())
        : config(cfg) {}

    // Run all detection passes on a single frame
    std::vector<Anomaly> analyze(const ThermalFrame& frame) const;

    // Compare two consecutive frames for rapid change anomalies
    std::vector<Anomaly> compareFrames(const ThermalFrame& prev,
                                        const ThermalFrame& curr) const;

    // Detect pixels stuck at same value across frames (dead pixels)
    std::vector<Anomaly> detectDeadPixels(
        const std::vector<ThermalFrame>& frames) const;

    void setConfig(const DetectorConfig& cfg) { config = cfg; }
    const DetectorConfig& getConfig() const { return config; }

private:
    DetectorConfig config;

    std::vector<Anomaly> thresholdScan(const ThermalFrame& frame) const;
    std::vector<Anomaly> statisticalScan(const ThermalFrame& frame) const;
};
