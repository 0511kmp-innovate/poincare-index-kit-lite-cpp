#pragma once

#include <algorithm>
#include <array>
#include <cmath>
#include <cstddef>

namespace sq::stages {

class FixedHdrHistogram {
public:
  static constexpr std::array<int, 12> BOUNDS_US = {10, 25, 50, 100, 250, 500, 1000, 2500, 5000, 10000, 50000, 250000};

  void record_us(double us) noexcept {
    const double v = std::max(0.0, us);
    std::size_t idx = BOUNDS_US.size();
    for (std::size_t i = 0U; i < BOUNDS_US.size(); ++i) {
      if (v <= static_cast<double>(BOUNDS_US[i])) {
        idx = i;
        break;
      }
    }
    ++counts_[idx];
    ++total_;
  }

  [[nodiscard]] int quantile_upper_us(double q) const noexcept {
    if (total_ == 0U) return 0;
    const std::size_t target = std::max<std::size_t>(1U, static_cast<std::size_t>(std::llround(std::clamp(q, 0.0, 1.0) * static_cast<double>(total_))));
    std::size_t acc = 0U;
    for (std::size_t i = 0U; i < counts_.size(); ++i) {
      acc += counts_[i];
      if (acc >= target) {
        return i < BOUNDS_US.size() ? BOUNDS_US[i] : BOUNDS_US.back() * 2;
      }
    }
    return BOUNDS_US.back();
  }

private:
  std::array<std::size_t, 13> counts_{};
  std::size_t total_{0U};
};

}  // namespace sq::stages
