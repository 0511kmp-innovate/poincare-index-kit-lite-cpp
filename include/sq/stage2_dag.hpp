#pragma once

#include <algorithm>
#include <deque>
#include <map>
#include <set>
#include <string>
#include <utility>
#include <vector>

#include "sq/errors.hpp"

namespace sq::stages {

[[nodiscard]] inline std::vector<std::string> verify_acyclic_kahn(
    const std::vector<std::pair<std::string, std::string>>& edges) {
  std::set<std::string> nodes;
  std::map<std::string, std::vector<std::string>> adj;
  std::map<std::string, std::size_t> indeg;
  for (const auto& e : edges) {
    nodes.insert(e.first);
    nodes.insert(e.second);
    adj[e.first].push_back(e.second);
    adj[e.second];
    indeg[e.second] += 1U;
    indeg[e.first];
  }
  std::deque<std::string> q;
  for (const auto& n : nodes) if (indeg[n] == 0U) q.push_back(n);
  std::vector<std::string> order;
  order.reserve(nodes.size());
  while (!q.empty()) {
    const std::string u = q.front();
    q.pop_front();
    order.push_back(u);
    auto nexts = adj[u];
    std::sort(nexts.begin(), nexts.end());
    for (const auto& v : nexts) if (--indeg[v] == 0U) q.push_back(v);
  }
  if (order.size() != nodes.size()) throw sq::DomainError("ERR_DAG_CYCLE_DETECTED", "cycle detected");
  return order;
}

}  // namespace sq::stages
