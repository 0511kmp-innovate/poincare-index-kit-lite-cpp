#pragma once

#include <algorithm>
#include <cstddef>
#include <deque>
#include <string>
#include <vector>

#include "sq/config.hpp"

namespace sq::stages {

class FairPartitionScheduler {
public:
  explicit FairPartitionScheduler(std::size_t partitions = sq::PARTITION_COUNT)
      : lanes_(partitions < 1U ? 1U : partitions) {}

  void enqueue(std::size_t shard, const std::string& item_id) {
    lanes_[shard % lanes_.size()].push_back(item_id);
  }

  std::vector<std::string> drain_round_robin(std::size_t max_items = 32U) {
    std::vector<std::string> out;
    while (out.size() < max_items) {
      bool progressed = false;
      for (auto& lane : lanes_) {
        if (!lane.empty() && out.size() < max_items) {
          out.push_back(std::move(lane.front()));
          lane.pop_front();
          progressed = true;
        }
      }
      if (!progressed) break;
    }
    return out;
  }

private:
  std::vector<std::deque<std::string>> lanes_;
};

}  // namespace sq::stages
