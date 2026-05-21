#include <signal_filters/moving_average.h>
#include <cassert>
#include <cmath>

int main() {
    // === MovingAverage ===
    signal_filters::MovingAverage ma(3);
    assert(std::abs(ma.getAverage() - 0.0) < 1e-9);

    ma.addValue(1.0);
    ma.addValue(2.0);
    ma.addValue(3.0);
    assert(std::abs(ma.getAverage() - 2.0) < 1e-9);

    ma.addValue(10.0); // window slides: 2+3+10 = 15 / 3 = 5
    assert(std::abs(ma.getAverage() - 5.0) < 1e-9);

    ma.reset();
    assert(std::abs(ma.getAverage() - 0.0) < 1e-9);

    // === LowPassFilter ===
    signal_filters::LowPassFilter lpf(0.5);
    double out1 = lpf.apply(10.0);
    double out2 = lpf.apply(20.0);
    // 10, then 0.5*20 + 0.5*10 = 15
    assert(std::abs(out2 - 15.0) < 1e-9);

    lpf.reset(0.0);
    assert(std::abs(lpf.apply(100.0) - 100.0) < 1e-9);

    return 0;
}
