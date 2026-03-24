#include "ThermalFrame.h"
#include "ThermalFrame.cpp"
#include "AnomalyDetector.h"
#include "AnomalyDetector.cpp"
#include "ImageEnhancer.h"
#include "ImageEnhancer.cpp"
#include "DataIO.h"
#include "DataIO.cpp"
#include "TestRunner.h"
#include <iostream>
#include <cmath>
#include <cassert>
#include <random>

// ─── Test helpers ────────────────────────────────────────────────────────────

static ThermalFrame makeUniformFrame(int id, int rows, int cols, float temp) {
    ThermalFrame f(id, rows, cols);
    for (int r = 0; r < rows; ++r)
        for (int c = 0; c < cols; ++c)
            f.setPixel(r, c, temp);
    return f;
}

static ThermalFrame makeRandomFrame(int id, int rows, int cols,
                                     float mean, float spread, int seed = 42) {
    ThermalFrame f(id, rows, cols);
    std::mt19937 rng(seed);
    std::normal_distribution<float> dist(mean, spread);
    for (int r = 0; r < rows; ++r)
        for (int c = 0; c < cols; ++c)
            f.setPixel(r, c, dist(rng));
    return f;
}

// ─── Automated tests ─────────────────────────────────────────────────────────

void runTests() {
    TestRunner runner;

    // ThermalFrame statistics
    runner.addTest("Frame stats: uniform frame mean equals set value", []() {
        auto f = makeUniformFrame(0, 8, 8, 50.0f);
        return std::abs(f.getMean() - 50.0f) < 0.001f;
    });

    runner.addTest("Frame stats: uniform frame stddev is zero", []() {
        auto f = makeUniformFrame(0, 8, 8, 72.5f);
        return f.getStdDev() < 0.001f;
    });

    runner.addTest("Frame stats: min/max correct on known data", []() {
        ThermalFrame f(0, 2, 2);
        f.setPixel(0, 0, 10.0f); f.setPixel(0, 1, 20.0f);
        f.setPixel(1, 0, 30.0f); f.setPixel(1, 1, 40.0f);
        return f.getMin() == 10.0f && f.getMax() == 40.0f;
    });

    // Threshold detection
    runner.addTest("Detector: flags pixel above max threshold", []() {
        ThermalFrame f = makeUniformFrame(0, 4, 4, 25.0f);
        f.setPixel(2, 2, 150.0f); // plant hot pixel
        AnomalyDetector det;
        auto anomalies = det.analyze(f);
        return !anomalies.empty() &&
               anomalies[0].type == AnomalyType::THRESHOLD_EXCEEDED;
    });

    runner.addTest("Detector: flags pixel below min threshold", []() {
        ThermalFrame f = makeUniformFrame(0, 4, 4, 25.0f);
        f.setPixel(1, 1, -50.0f); // plant cold pixel
        AnomalyDetector det;
        auto anomalies = det.analyze(f);
        bool found = false;
        for (const auto& a : anomalies)
            if (a.type == AnomalyType::THRESHOLD_EXCEEDED && a.temperature == -50.0f)
                found = true;
        return found;
    });

    runner.addTest("Detector: clean frame produces no threshold anomalies", []() {
        ThermalFrame f = makeUniformFrame(0, 8, 8, 37.0f);
        AnomalyDetector det;
        auto anomalies = det.analyze(f);
        for (const auto& a : anomalies)
            if (a.type == AnomalyType::THRESHOLD_EXCEEDED) return false;
        return true;
    });

    // Statistical outlier detection
    runner.addTest("Detector: statistical outlier flagged correctly", []() {
        ThermalFrame f = makeUniformFrame(0, 8, 8, 30.0f);
        f.setPixel(4, 4, 200.0f); // extreme outlier
        AnomalyDetector det;
        auto anomalies = det.analyze(f);
        bool found = false;
        for (const auto& a : anomalies)
            if (a.type == AnomalyType::STATISTICAL_OUTLIER && a.row == 4 && a.col == 4)
                found = true;
        return found;
    });

    // Frame-to-frame comparison
    runner.addTest("Detector: rapid change detected between frames", []() {
        ThermalFrame f0 = makeUniformFrame(0, 4, 4, 25.0f);
        ThermalFrame f1 = makeUniformFrame(1, 4, 4, 25.0f);
        f1.setPixel(2, 2, 80.0f); // sudden jump
        AnomalyDetector det;
        auto anomalies = det.compareFrames(f0, f1);
        return !anomalies.empty() &&
               anomalies[0].type == AnomalyType::RAPID_CHANGE;
    });

    runner.addTest("Detector: no rapid change on stable frames", []() {
        ThermalFrame f0 = makeUniformFrame(0, 4, 4, 25.0f);
        ThermalFrame f1 = makeUniformFrame(1, 4, 4, 26.0f);
        AnomalyDetector det;
        auto anomalies = det.compareFrames(f0, f1);
        return anomalies.empty();
    });

    // Dead pixel detection
    runner.addTest("Detector: dead pixel detected across frames", []() {
        std::vector<ThermalFrame> frames;
        for (int i = 0; i < 5; ++i) {
            auto f = makeRandomFrame(i, 4, 4, 30.0f, 2.0f, i);
            f.setPixel(1, 1, 99.0f); // always exactly 99
            frames.push_back(f);
        }
        AnomalyDetector det;
        auto anomalies = det.detectDeadPixels(frames);
        bool found = false;
        for (const auto& a : anomalies)
            if (a.row == 1 && a.col == 1 && a.type == AnomalyType::DEAD_PIXEL)
                found = true;
        return found;
    });

    // Image enhancement
    runner.addTest("Enhancer: normalization maps values to 0-255", []() {
        ThermalFrame f(0, 4, 4);
        f.setPixel(0, 0, 10.0f); f.setPixel(3, 3, 90.0f);
        for (int r = 0; r < 4; ++r)
            for (int c = 0; c < 4; ++c)
                if (!(r == 0 && c == 0) && !(r == 3 && c == 3))
                    f.setPixel(r, c, 50.0f);
        auto norm = ImageEnhancer::normalize(f);
        return norm.getMin() >= 0.0f && norm.getMax() <= 255.0f;
    });

    runner.addTest("Enhancer: gaussian blur reduces stddev", []() {
        auto f = makeRandomFrame(0, 16, 16, 40.0f, 10.0f);
        auto blurred = ImageEnhancer::gaussianBlur(f, 3);
        return blurred.getStdDev() < f.getStdDev();
    });

    runner.addTest("Enhancer: temporal smooth produces intermediate values", []() {
        auto f1 = makeUniformFrame(0, 4, 4, 20.0f);
        auto f2 = makeUniformFrame(1, 4, 4, 40.0f);
        auto smoothed = ImageEnhancer::temporalSmooth({f1, f2});
        return std::abs(smoothed.getMean() - 30.0f) < 0.001f;
    });

    runner.addTest("Enhancer: Sobel edge detect preserves frame dimensions", []() {
        auto f = makeRandomFrame(0, 8, 8, 30.0f, 5.0f);
        auto edges = ImageEnhancer::sobelEdgeDetect(f);
        return edges.rows == f.rows && edges.cols == f.cols;
    });

    runner.run();
}

// ─── Demo ─────────────────────────────────────────────────────────────────────

void runDemo() {
    std::cout << "\n========================================\n";
    std::cout << "  THERMAL CAMERA ANALYSIS DEMO\n";
    std::cout << "========================================\n\n";

    // Simulate a 16x16 thermal sensor grid
    const int ROWS = 16, COLS = 16;
    std::mt19937 rng(7);
    std::normal_distribution<float> dist(37.0f, 4.0f); // body-temp-like scene

    // Build 5 frames
    std::vector<ThermalFrame> frames;
    for (int i = 0; i < 5; ++i) {
        ThermalFrame f(i, ROWS, COLS);
        for (int r = 0; r < ROWS; ++r)
            for (int c = 0; c < COLS; ++c)
                f.setPixel(r, c, dist(rng));

        // Plant anomalies in frame 2
        if (i == 2) {
            f.setPixel(3, 5,  145.0f); // hot spot (threshold)
            f.setPixel(9, 9,  -55.0f); // cold spot (threshold)
            f.setPixel(12, 7, 180.0f); // extreme outlier
        }
        // Dead pixel throughout
        f.setPixel(0, 0, 99.0f);
        frames.push_back(f);
    }

    AnomalyDetector detector;
    ImageEnhancer   enhancer;

    // Analyze frame 2
    std::cout << "Analyzing frame 2 (with planted anomalies)...\n\n";
    auto& target = frames[2];
    auto anomalies = detector.analyze(target);

    std::cout << "  Frame stats:\n";
    std::cout << "    Min:    " << target.getMin()    << " C\n";
    std::cout << "    Max:    " << target.getMax()    << " C\n";
    std::cout << "    Mean:   " << target.getMean()   << " C\n";
    std::cout << "    StdDev: " << target.getStdDev() << " C\n\n";

    std::cout << "  Anomalies detected: " << anomalies.size() << "\n";
    for (const auto& a : anomalies)
        std::cout << "    [Row " << a.row << " Col " << a.col << "] "
                  << a.description << "\n";

    // Dead pixel detection
    std::cout << "\nRunning dead pixel detection across all 5 frames...\n";
    auto deadPixels = detector.detectDeadPixels(frames);
    std::cout << "  Dead pixels found: " << deadPixels.size() << "\n";
    for (const auto& dp : deadPixels)
        std::cout << "    [Row " << dp.row << " Col " << dp.col << "] "
                  << dp.description << "\n";

    // Enhancement demo
    std::cout << "\nApplying image enhancement algorithms...\n";
    auto normalized   = ImageEnhancer::normalize(target);
    auto blurred      = ImageEnhancer::gaussianBlur(target, 3);
    auto edges        = ImageEnhancer::sobelEdgeDetect(target);
    auto smoothed     = ImageEnhancer::temporalSmooth(frames);

    std::cout << "  Normalized range:   [" << normalized.getMin()
              << ", " << normalized.getMax() << "]\n";
    std::cout << "  Blur stddev:        " << blurred.getStdDev()
              << " (was " << target.getStdDev() << ")\n";
    std::cout << "  Edge max response:  " << edges.getMax() << "\n";
    std::cout << "  Temporal mean:      " << smoothed.getMean() << " C\n";

    // Write report
    DataIO::writeAnomalyReport("anomaly_report.txt", anomalies, target);
    DataIO::writeFrameStats("frame_stats.csv", frames);
    std::cout << "\nReports written: anomaly_report.txt, frame_stats.csv\n";
    std::cout << "\n========================================\n\n";
}

int main(int argc, char* argv[]) {
    runTests();
    runDemo();
    return 0;
}
