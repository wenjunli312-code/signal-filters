#pragma once

#include <common_utils/vector3.h>
#include <deque>
#include <cstddef>

namespace signal_filters {

// Simple sliding-window moving average for scalar values.
class MovingAverage {
public:
    explicit MovingAverage(size_t window_size = 10);
    void addValue(double value);
    double getAverage() const;
    void reset();

private:
    size_t window_size_;
    std::deque<double> buffer_;
    double sum_ = 0.0;
};

// Convenience wrapper that applies a separate MovingAverage per
// axis of a common_utils::Vector3.
class Vector3MovingAverage {
public:
    explicit Vector3MovingAverage(size_t window_size = 10);
    void addValue(const common_utils::Vector3& value);
    common_utils::Vector3 getAverage() const;

private:
    MovingAverage x_, y_, z_;
};

// First-order low-pass filter (exponential smoothing).
class LowPassFilter {
public:
    explicit LowPassFilter(double alpha = 0.1);
    double apply(double value);
    void reset(double initial_value = 0.0);

private:
    double alpha_;
    double previous_ = 0.0;
    bool has_value_ = false;
};

} // namespace signal_filters
