#pragma once

#include "color_types.h"
#include <deque>
#include <chrono>

namespace ColorAssist {

class TemporalSmoothing {
public:
    TemporalSmoothing(float windowSeconds = 0.7f, size_t maxFrames = 30);
    
    // Add a new color observation
    void addObservation(const ColorLAB& color);
    
    // Get smoothed color using exponential moving average
    ColorLAB getSmoothedColor() const;
    
    // Clear history
    void reset();
    
    // Update window size
    void setWindow(float seconds) { windowSeconds_ = seconds; }
    
private:
    struct TimedObservation {
        ColorLAB color;
        std::chrono::steady_clock::time_point timestamp;
    };
    
    std::deque<TimedObservation> history_;
    float windowSeconds_;
    size_t maxFrames_;
    
    // Remove old observations outside the window
    void pruneOldObservations();
    
    // Calculate exponential moving average weight
    float calculateWeight(const std::chrono::steady_clock::time_point& timestamp) const;
};

// Frame-level temporal smoothing for daltonization
class FrameTemporalSmoothing {
public:
    FrameTemporalSmoothing(size_t width, size_t height, float alpha = 0.8f);
    
    // Apply temporal smoothing to a frame
    void smoothFrame(ColorRGB* frame, size_t width, size_t height);
    
    // Reset history
    void reset();
    
    // Update smoothing factor (0.0 = no smoothing, 1.0 = freeze frame)
    void setAlpha(float alpha) { alpha_ = alpha; }
    
private:
    std::vector<ColorRGB> previousFrame_;
    float alpha_;  // EMA weight for previous frame
    bool hasHistory_;
};

} // namespace ColorAssist
