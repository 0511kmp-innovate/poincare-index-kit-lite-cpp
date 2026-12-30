#pragma once

#include <iomanip>
#include <map>
#include <sstream>
#include <string>

#include "sq/errors.hpp"
#include "sq/types_model.hpp"

namespace sq::stages {

[[nodiscard]] inline std::string encode_kv_record(const sq::DomainRecord& rec) {
  if (rec.record_id.find_first_not_of(" \t\r\n") == std::string::npos) {
    throw sq::DomainError("ERR_EMPTY_IDENTIFIER", "blank record_id");
  }
  std::ostringstream oss;
  oss << std::fixed << std::setprecision(6)
      << "v=1|id=" << rec.record_id
      << "|p=" << rec.primary
      << "|s=" << rec.secondary
      << "|c=" << rec.ceiling
      << "|ts=" << rec.timestamp_ms
      << "|act=" << (rec.active ? 1 : 0)
      << "|ten=" << rec.tenant;
  return oss.str();
}

[[nodiscard]] inline sq::DomainRecord decode_kv_record(const std::string& raw) {
  if (raw.empty() || raw.size() > 4096U) {
    throw sq::DomainError("ERR_IDENTIFIER_TOO_LONG", "raw frame missing or oversized");
  }
  std::map<std::string, std::string> parts;
  std::size_t pos = 0U;
  while (pos <= raw.size()) {
    const std::size_t next = raw.find('|', pos);
    const std::string tok = (next == std::string::npos) ? raw.substr(pos) : raw.substr(pos, next - pos);
    const std::size_t eq = tok.find('=');
    if (eq == std::string::npos || eq == 0U) {
      throw sq::DomainError("ERR_UNSUPPORTED_VERSION", "malformed KV token");
    }
    parts[tok.substr(0U, eq)] = tok.substr(eq + 1U);
    if (next == std::string::npos) break;
    pos = next + 1U;
  }
  if (parts["v"] != "1" || parts["id"].empty()) {
    throw sq::DomainError("ERR_UNSUPPORTED_VERSION", "unsupported schema version");
  }
  sq::DomainRecord out{};
  out.record_id = parts["id"];
  out.primary = std::stod(parts["p"]);
  out.secondary = std::stod(parts["s"]);
  out.ceiling = std::stod(parts["c"]);
  out.timestamp_ms = std::stoull(parts["ts"]);
  out.active = (parts["act"] != "0");
  out.tenant = parts["ten"].empty() ? "org-core" : parts["ten"];
  return out;
}

}  // namespace sq::stages
