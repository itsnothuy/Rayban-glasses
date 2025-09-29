#include "temporal_smoothing.h"
#include <algorithm>
#include <numeric>

namespace ColorAssist {

TemporalSmoothing::TemporalSmoothing(float windowSeconds, size_t maxFrames)
    : windowSeconds_(windowSeconds), maxFrames_(maxFrames) {}

void TemporalSmoothing::addObservation(const ColorLAB& color) {
    auto now = std::chrono::steady_clock::now();
    history_.push_back({color, now});
    
    // Limit history size
    if (history_.size() > maxFrames_) {
        history_.pop_front();
    }
    
    pruneOldObservations();
}

void TemporalSmoothing::pruneOldObservations() {
    auto now = std::chrono::steady_clock::now();
    auto windowDuration = std::chrono::milliseconds(static_cast<int>(windowSeconds_ * 1000));
    
    // Remove observations older than the window
    while (!history_.empty()) {
        auto age = std::chrono::duration_cast<std::chrono::milliseconds>(
            now - history_.front().timestamp);
        if (age > windowDuration) {
            history_.pop_front();
        } else {
            break;
        }
    }
}

float TemporalSmoothing::calculateWeight(const std::chrono::steady_clock::time_point& timestamp) const {
    auto now = std::chrono::steady_clock::now();
    auto age = std::chrono::duration_cast<std::chrono::milliseconds>(now - timestamp);
    float ageSeconds = age.count() / 1000.0f;
    
    // Exponential decay weight
    float lambda = 2.0f / windowSeconds_;  // Decay rate
    return std::exp(-lambda * ageSeconds);
}

ColorLAB TemporalSmoothing::getSmoothedColor() const {
    if (history_.empty()) {
        return ColorLAB(0, 0, 0);
    }
    
    if (history_.size() == 1) {
        return history_.front().color;
    }
    
    // Calculate weighted average using exponential moving average
    float totalWeight = 0.0f;
    ColorLAB weightedSum(0, 0, 0);
    
    for (const auto& obs : history_) {
        float weight = calculateWeight(obs.timestamp);
        weightedSum.L += obs.color.L * weight;
        weightedSum.a += obs.color.a * weight;
        weightedSum.b += obs.color.b * weight;
        totalWeight += weight;
    }
    
    if (totalWeight > 0.0f) {
        return ColorLAB(
            weightedSum.L / totalWeight,
            weightedSum.a / totalWeight,
            weightedSum.b / totalWeight
        );
    }
    
    return history_.back().color;
}

void TemporalSmoothing::reset() {
    history_.clear();
}

// Frame-level temporal smoothing implementation
FrameTemporalSmoothing::FrameTemporalSmoothing(size_t width, size_t height, float alpha)
    : alpha_(alpha), hasHistory_(false) {
    previousFrame_.resize(width * height);
}

void FrameTemporalSmoothing::smoothFrame(ColorRGB* frame, size_t width, size_t height) {
    size_t pixelCount = width * height;
    
    // Ensure buffer is correctly sized
    if (previousFrame_.size() != pixelCount) {
        previousFrame_.resize(pixelCount);
        hasHistory_ = false;
    }
    
    if (!hasHistory_) {
        // First frame - just copy it
        std::copy(frame, frame + pixelCount, previousFrame_.begin());
        hasHistory_ = true;
        return;
    }
    
    // Apply exponential moving average
    float beta = 1.0f - alpha_;  // Weight for current frame
    
    for (size_t i = 0; i < pixelCount; ++i) {
        // Blend previous and current frame
        frame[i].r = alpha_ * previousFrame_[i].r + beta * frame[i].r;
        frame[i].g = alpha_ * previousFrame_[i].g + beta * frame[i].g;
        frame[i].b = alpha_ * previousFrame_[i].b + beta * frame[i].b;
        
        // Update history
        previousFrame_[i] = frame[i];
    }
}

void FrameTemporalSmoothing::reset() {
    hasHistory_ = false;
    std::fill(previousFrame_.begin(), previousFrame_.end(), ColorRGB(0, 0, 0));
}

} // namespace ColorAssist
