#pragma once

#include <algorithm>
#include <cstddef>
#include <deque>

#include "sq/math_primitives.hpp"

namespace sq::stages {

class SlidingWindowTracker {
public:
  SlidingWindowTracker(std::size_t cap = 128U, double alpha = 0.2)
      : cap_(cap < 1U ? 1U : cap), alpha_(std::clamp(alpha, 0.01, 1.0)) {}

  double record(double val) {
    if (samples_.empty()) ewma_ = val;
    else ewma_ = alpha_ * val + (1.0 - alpha_) * ewma_;
    if (samples_.size() >= cap_) samples_.pop_front();
    samples_.push_back(val);
    stats_.push(val);
    return ewma_;
  }

  [[nodiscard]] double ewma() const noexcept { return ewma_; }
  [[nodiscard]] const sq::OnlineWelford& stats() const noexcept { return stats_; }

private:
  std::size_t cap_;
  double alpha_;
  double ewma_{0.0};
  std::deque<double> samples_;
  sq::OnlineWelford stats_;
};

}  // namespace sq::stages
