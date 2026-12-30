#pragma once

#include <algorithm>
#include <cmath>
#include <string>

#include "sq/config.hpp"
#include "sq/errors.hpp"
#include "sq/types_model.hpp"

namespace sq::stages {

[[nodiscard]] inline std::string clean_identifier(const std::string& raw) {
  std::string out;
  out.reserve(raw.size());
  for (unsigned char ch : raw) {
    if (ch >= 32U && ch < 127U) out.push_back(static_cast<char>(ch));
  }
  const std::size_t f = out.find_first_not_of(" \t");
  if (f == std::string::npos) throw sq::DomainError("ERR_EMPTY_IDENTIFIER", "identifier blank");
  const std::size_t l = out.find_last_not_of(" \t");
  out = out.substr(f, l - f + 1U);
  if (out.size() > 256U) throw sq::DomainError("ERR_IDENTIFIER_TOO_LONG", "identifier exceeded 256 bytes");
  return out;
}

[[nodiscard]] inline sq::DomainRecord sanitize_record(const sq::DomainRecord& rec) {
  sq::DomainRecord out = rec;
  out.record_id = clean_identifier(rec.record_id);
  out.tenant = clean_identifier(rec.tenant);
  if (!std::isfinite(rec.primary) || !std::isfinite(rec.secondary) || !std::isfinite(rec.ceiling)) {
    throw sq::DomainError("ERR_NON_FINITE_INPUT", "NaN/Inf rejected in sanitizer");
  }
  if (rec.primary < 0.0 || rec.secondary < 0.0) {
    throw sq::DomainError("ERR_NEGATIVE_MAGNITUDE", "negative magnitude rejected");
  }
  out.primary = std::abs(rec.primary) < 1e-15 ? 0.0 : rec.primary;
  out.secondary = std::abs(rec.secondary) < 1e-15 ? 0.0 : rec.secondary;
  out.ceiling = std::max(sq::EPSILON_FLOOR, rec.ceiling);
  return out;
}

}  // namespace sq::stages
