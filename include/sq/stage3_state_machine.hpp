#pragma once

#include <string>
#include <vector>

#include "sq/errors.hpp"

namespace sq::stages {

class PipelineStateMachine {
public:
  const std::string& transition(const std::string& next_state) {
    bool ok = false;
    if (state_ == "INIT" && (next_state == "VALIDATED" || next_state == "QUARANTINED")) ok = true;
    else if (state_ == "VALIDATED" && (next_state == "COMPUTED" || next_state == "QUARANTINED")) ok = true;
    else if (state_ == "COMPUTED" && (next_state == "COMMITTED" || next_state == "ROLLED_BACK")) ok = true;
    else if (state_ == "QUARANTINED" && next_state == "INIT") ok = true;
    if (!ok) throw sq::DomainError("ERR_INVALID_STATE_TRANSITION", state_ + " -> " + next_state);
    state_ = next_state;
    trail_.push_back(next_state);
    return state_;
  }
  [[nodiscard]] const std::string& state() const noexcept { return state_; }
  [[nodiscard]] const std::vector<std::string>& trail() const noexcept { return trail_; }

private:
  std::string state_{"INIT"};
  std::vector<std::string> trail_{"INIT"};
};

}  // namespace sq::stages
