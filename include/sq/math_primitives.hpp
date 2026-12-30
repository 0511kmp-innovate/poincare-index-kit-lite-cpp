#pragma once

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <vector>

namespace sq {

[[nodiscard]] inline double clamp_unit(double val) noexcept {
  if (!std::isfinite(val) || val < 0.0) return 0.0;
  if (val > 1.0) return 1.0;
  return val;
}

[[nodiscard]] inline double neumaier_sum(const std::vector<double>& values) noexcept {
  double total = 0.0;
  double comp = 0.0;
  for (double x : values) {
    if (!std::isfinite(x)) continue;
    const double t = total + x;
    if (std::abs(total) >= std::abs(x)) comp += (total - t) + x;
    else comp += (x - t) + total;
    total = t;
  }
  return total + comp;
}

[[nodiscard]] inline std::uint64_t stable_splitmix64(std::uint64_t state) noexcept {
  std::uint64_t z = state + 0x9E3779B97F4A7C15ULL;
  z = (z ^ (z >> 30U)) * 0xBF58476D1CE4E5B9ULL;
  z = (z ^ (z >> 27U)) * 0x94D049BB133111EBULL;
  return z ^ (z >> 31U);
}

[[nodiscard]] inline int jump_consistent_hash(std::uint64_t key, int num_buckets) noexcept {
  const int buckets = num_buckets < 1 ? 1 : num_buckets;
  std::int64_t b = -1;
  std::int64_t j = 0;
  std::uint64_t k = key;
  while (j < buckets) {
    b = j;
    k = k * 2862933555777941757ULL + 1ULL;
    const double shifted = static_cast<double>((k >> 33U) + 1ULL);
    j = static_cast<std::int64_t>(static_cast<double>(b + 1) * (2147483648.0 / shifted));
  }
  return static_cast<int>(b);
}

[[nodiscard]] inline double log_sum_exp(const std::vector<double>& vals) noexcept {
  std::vector<double> fin;
  for (double v : vals) if (std::isfinite(v)) fin.push_back(v);
  if (fin.empty()) return 0.0;
  const double m = *std::max_element(fin.begin(), fin.end());
  double s = 0.0;
  for (double v : fin) s += std::exp(v - m);
  return m + std::log(std::max(1e-12, s));
}

class OnlineWelford {
public:
  void push(double x) noexcept {
    if (!std::isfinite(x)) return;
    ++count_;
    const double d1 = x - mean_;
    mean_ += d1 / static_cast<double>(count_);
    m2_ += d1 * (x - mean_);
  }
  [[nodiscard]] double mean() const noexcept { return mean_; }
  [[nodiscard]] double variance() const noexcept {
    return count_ > 1U ? (m2_ / static_cast<double>(count_ - 1U)) : 0.0;
  }

private:
  std::size_t count_{0U};
  double mean_{0.0};
  double m2_{0.0};
};

}  // namespace sq
