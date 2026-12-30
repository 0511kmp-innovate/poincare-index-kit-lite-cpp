#pragma once

#include <cctype>
#include <iomanip>
#include <sstream>
#include <string>
#include <string_view>

namespace sq::stages {

[[nodiscard]] inline std::string redact_sensitive(std::string text) {
  for (const char* raw_prefix : {"AKIA", "sk_live_", "ghp_", "Bearer "}) {
    const std::string_view prefix(raw_prefix);
    std::size_t pos = 0U;
    while ((pos = text.find(prefix, pos)) != std::string::npos) {
      std::size_t end = pos + prefix.size();
      while (end < text.size() && (std::isalnum(static_cast<unsigned char>(text[end])) || text[end] == '_' || text[end] == '-' || text[end] == '.')) {
        ++end;
      }
      text.replace(pos, end - pos, "[REDACTED]");
      pos += 10U;
    }
  }
  return text;
}

[[nodiscard]] inline std::string format_prometheus_gauge(const std::string& metric, const std::string& label, double value) {
  std::string safe;
  for (unsigned char ch : metric) safe.push_back((std::isalnum(ch) || ch == '_') ? static_cast<char>(ch) : '_');
  std::ostringstream oss;
  oss << "# TYPE " << safe << " gauge\n"
      << safe << "{repo=\"" << redact_sensitive(label) << "\"} "
      << std::fixed << std::setprecision(6) << value << "\n";
  return oss.str();
}

}  // namespace sq::stages
