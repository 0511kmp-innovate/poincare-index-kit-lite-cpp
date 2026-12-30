#pragma once

#include <cstddef>
#include <cstdint>
#include <string>
#include <vector>

#include "sq/checksums.hpp"
#include "sq/errors.hpp"

namespace sq::stages {

struct JournalBlock {
  std::uint64_t seq;
  std::string payload;
  std::string prev_hash;
  std::string block_hash;
};

class HashChainedJournal {
public:
  explicit HashChainedJournal(std::size_t max_blocks = 4096U) : max_blocks_(max_blocks == 0U ? 1U : max_blocks) {}

  const JournalBlock& append(const std::string& payload) {
    const std::string prev = blocks_.empty() ? std::string(64U, '0') : blocks_.back().block_hash;
    const std::uint64_t seq = blocks_.empty() ? 1ULL : blocks_.back().seq + 1ULL;
    const std::string digest = sq::chain_sha256(prev, std::to_string(seq) + ":" + payload);
    if (blocks_.size() >= max_blocks_) blocks_.erase(blocks_.begin());
    blocks_.push_back(JournalBlock{seq, payload, prev, digest});
    return blocks_.back();
  }

  bool verify_integrity() const {
    for (std::size_t i = 0U; i < blocks_.size(); ++i) {
      const auto& blk = blocks_[i];
      const std::string expected_prev = (i == 0U) ? std::string(64U, '0') : blocks_[i - 1U].block_hash;
      if (blk.prev_hash != expected_prev) throw sq::DomainError("ERR_CHECKPOINT_HASH_MISMATCH", "prev hash mismatch");
      const std::string expected_hash = sq::chain_sha256(blk.prev_hash, std::to_string(blk.seq) + ":" + blk.payload);
      if (blk.block_hash != expected_hash) throw sq::DomainError("ERR_CHECKPOINT_HASH_MISMATCH", "block hash mismatch");
    }
    return true;
  }

  std::vector<JournalBlock>& mutable_blocks() noexcept { return blocks_; }
  [[nodiscard]] const std::vector<JournalBlock>& blocks() const noexcept { return blocks_; }

private:
  std::size_t max_blocks_;
  std::vector<JournalBlock> blocks_;
};

}  // namespace sq::stages
