#pragma once

// Poincaré Hyperbolic Hierarchy Index (#4) — Novel Domain Kernel: Poincaré Ball Geodesic & Int8 Quantized Cosine Index
// Math/Systems Core: Norm-clamped conformal Poincaré acosh distance & symmetric int8 SQNR quantization
#include <algorithm>
#include <cctype>
#include <cmath>
#include <cstdint>
#include <map>
#include <set>
#include <string>
#include <utility>
#include <vector>

#include "sq/checksums.hpp"
#include "sq/errors.hpp"

namespace sq::novel {

inline std::vector<double> clamp_poincare_vec(const std::vector<double>& vec, double max_norm = 1.0 - 1e-6) {
  if (vec.empty()) throw sq::DomainError("ERR_EMPTY_IDENTIFIER", "empty vector");
  double sq = 0.0;
  for (double x : vec) {
    if (!std::isfinite(x)) throw sq::DomainError("ERR_NON_FINITE_INPUT", "non-finite element");
    sq += x * x;
  }
  const double norm = std::sqrt(sq);
  if (norm <= max_norm) return vec;
  const double scale = max_norm / std::max(norm, 1e-12);
  std::vector<double> out = vec;
  for (double& x : out) x *= scale;
  return out;
}

inline double poincare_distance(const std::vector<double>& u_raw, const std::vector<double>& v_raw) {
  if (u_raw.size() != v_raw.size()) throw sq::DomainError("ERR_UNSUPPORTED_VERSION", "dim mismatch");
  const auto u = clamp_poincare_vec(u_raw);
  const auto v = clamp_poincare_vec(v_raw);
  double diff_sq = 0.0;
  double u_sq = 0.0;
  double v_sq = 0.0;
  for (std::size_t i = 0; i < u.size(); ++i) {
    const double d = u[i] - v[i];
    diff_sq += d * d;
    u_sq += u[i] * u[i];
    v_sq += v[i] * v[i];
  }
  u_sq = std::min(1.0 - 1e-12, u_sq);
  v_sq = std::min(1.0 - 1e-12, v_sq);
  const double arg = 1.0 + (2.0 * diff_sq) / std::max(1e-12, (1.0 - u_sq) * (1.0 - v_sq));
  return std::acosh(std::max(1.0, arg));
}

inline double quantize_int8_sqnr(const std::vector<double>& vec) {
  if (vec.empty()) throw sq::DomainError("ERR_EMPTY_IDENTIFIER", "empty quant vector");
  double max_abs = 1e-12;
  for (double x : vec) {
    if (!std::isfinite(x)) throw sq::DomainError("ERR_NON_FINITE_INPUT", "NaN/Inf");
    max_abs = std::max(max_abs, std::abs(x));
  }
  const double scale = max_abs / 127.0;
  double err_sq = 0.0;
  double sig_sq = 1e-12;
  for (double x : vec) {
    const int q = std::clamp(static_cast<int>(std::llround(x / scale)), -127, 127);
    const double e = x - static_cast<double>(q) * scale;
    err_sq += e * e;
    sig_sq += x * x;
  }
  return 10.0 * std::log10(sig_sq / std::max(1e-12, err_sq));
}

inline double evaluate_novel_kernel(double primary, double secondary, int seed_id = 4) {
  if (!std::isfinite(primary) || !std::isfinite(secondary) || primary < 0.0 || secondary < 0.0) {
    throw sq::DomainError("ERR_NEGATIVE_MAGNITUDE", "invalid scalar");
  }
  const double d = poincare_distance({0.15, 0.25, 0.05}, {std::min(0.95, 0.2 + (seed_id % 7) * 0.05), 0.35, 0.1});
  const double sqnr = quantize_int8_sqnr({1.0, std::max(0.1, primary), std::max(0.1, secondary), 3.5});
  return std::clamp((1.0 / (1.0 + d)) * 0.6 + std::min(1.0, sqnr / 60.0) * 0.4, 0.0, 1.0);
}
}  // namespace sq::novel
