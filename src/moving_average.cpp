#include <signal_filters/moving_average.h>

namespace signal_filters {

// ---- MovingAverage ----

MovingAverage::MovingAverage(size_t window_size)
    : window_size_(window_size > 0 ? window_size : 1) {}

void MovingAverage::addValue(double value) {
    buffer_.push_back(value);
    sum_ += value;
    if (buffer_.size() > window_size_) {
        sum_ -= buffer_.front();
        buffer_.pop_front();
    }
}

double MovingAverage::getAverage() const {
    return buffer_.empty() ? 0.0 : sum_ / buffer_.size();
}

void MovingAverage::reset() {
    buffer_.clear();
    sum_ = 0.0;
}

// ---- Vector3MovingAverage ----

Vector3MovingAverage::Vector3MovingAverage(size_t window_size)
    : x_(window_size), y_(window_size), z_(window_size) {}

void Vector3MovingAverage::addValue(const common_utils::Vector3& value) {
    x_.addValue(value.x());
    y_.addValue(value.y());
    z_.addValue(value.z());
}

common_utils::Vector3 Vector3MovingAverage::getAverage() const {
    return common_utils::Vector3(
        static_cast<float>(x_.getAverage()),
        static_cast<float>(y_.getAverage()),
        static_cast<float>(z_.getAverage())
    );
}

// ---- LowPassFilter ----

LowPassFilter::LowPassFilter(double alpha)
    : alpha_(alpha) {}

double LowPassFilter::apply(double value) {
    if (!has_value_) {
        previous_ = value;
        has_value_ = true;
        return previous_;
    }
    previous_ = alpha_ * value + (1.0 - alpha_) * previous_;
    return previous_;
}

void LowPassFilter::reset(double initial_value) {
    previous_ = initial_value;
    has_value_ = true;
}

} // namespace signal_filters
