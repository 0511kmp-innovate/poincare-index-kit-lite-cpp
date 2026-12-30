#pragma once

#include <algorithm>
#include <string>

#include "sq/checksums.hpp"
#include "sq/config.hpp"
#include "sq/math_primitives.hpp"

namespace sq::stages {

[[nodiscard]] inline int assign_shard(const std::string& key, int partitions = static_cast<int>(sq::PARTITION_COUNT)) noexcept {
  const std::uint64_t h = static_cast<std::uint64_t>(sq::crc32c_u32(key));
  return sq::jump_consistent_hash(h, std::max(1, partitions));
}

}  // namespace sq::stages
