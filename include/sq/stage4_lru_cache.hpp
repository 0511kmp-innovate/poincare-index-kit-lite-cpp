#pragma once

#include <cstddef>
#include <list>
#include <optional>
#include <string>
#include <unordered_map>
#include <utility>

namespace sq::stages {

template <typename V>
class BoundedLruCache {
public:
  explicit BoundedLruCache(std::size_t capacity = 128U) : cap_(capacity < 1U ? 1U : capacity) {}

  std::optional<V> get(const std::string& key) {
    auto it = index_.find(key);
    if (it == index_.end()) {
      ++misses_;
      return std::nullopt;
    }
    order_.splice(order_.end(), order_, it->second);
    ++hits_;
    return it->second->second;
  }

  void put(const std::string& key, V value) {
    auto it = index_.find(key);
    if (it != index_.end()) {
      it->second->second = std::move(value);
      order_.splice(order_.end(), order_, it->second);
      return;
    }
    if (order_.size() >= cap_) {
      index_.erase(order_.front().first);
      order_.pop_front();
      ++evictions_;
    }
    order_.emplace_back(key, std::move(value));
    auto back = order_.end();
    --back;
    index_[key] = back;
  }

  [[nodiscard]] std::size_t size() const noexcept { return order_.size(); }
  [[nodiscard]] std::size_t hits() const noexcept { return hits_; }
  [[nodiscard]] std::size_t misses() const noexcept { return misses_; }
  [[nodiscard]] std::size_t evictions() const noexcept { return evictions_; }

private:
  std::size_t cap_;
  std::list<std::pair<std::string, V>> order_;
  std::unordered_map<std::string, typename std::list<std::pair<std::string, V>>::iterator> index_;
  std::size_t hits_{0U};
  std::size_t misses_{0U};
  std::size_t evictions_{0U};
};

}  // namespace sq::stages
