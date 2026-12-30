#pragma once

#include <algorithm>
#include <cstdint>
#include <optional>
#include <string>
#include <vector>

#include "sq/errors.hpp"

namespace sq::stages {

struct PolicyRule {
  std::string rule_id;
  std::string tenant_prefix;
  std::string effect;  // "ALLOW" or "DENY"
  int priority;
  std::uint64_t expires_at_ms;
};

class DenyOverridesPolicyEngine {
public:
  explicit DenyOverridesPolicyEngine(std::vector<PolicyRule> rules) : rules_(std::move(rules)) {
    std::sort(rules_.begin(), rules_.end(), [](const PolicyRule& a, const PolicyRule& b) {
      if (a.priority != b.priority) return a.priority > b.priority;
      return a.effect == "DENY" && b.effect != "DENY";
    });
  }

  [[nodiscard]] PolicyRule authorize(const std::string& tenant, std::uint64_t now_ms) const {
    std::optional<PolicyRule> allow_match;
    for (const auto& r : rules_) {
      if (tenant.rfind(r.tenant_prefix, 0) != 0) continue;
      if (r.expires_at_ms > 0ULL && now_ms > r.expires_at_ms) {
        throw sq::DomainError("ERR_EXPIRED_CAPABILITY", "policy rule expired: " + r.rule_id);
      }
      if (r.effect == "DENY") {
        throw sq::DomainError("ERR_POLICY_EXPLICIT_DENY", "explicit deny: " + r.rule_id);
      }
      if (r.effect == "ALLOW" && !allow_match.has_value()) allow_match = r;
    }
    if (!allow_match.has_value()) {
      throw sq::DomainError("ERR_POLICY_EXPLICIT_DENY", "no matching allow rule for " + tenant);
    }
    return *allow_match;
  }

private:
  std::vector<PolicyRule> rules_;
};

}  // namespace sq::stages
