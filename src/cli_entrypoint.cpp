#include <iomanip>
#include <iostream>

#include "sq/stage3_orchestrator.hpp"

int main() {
  const auto rep = sq::stages::run_full_pipeline();
  std::cout << std::fixed << std::setprecision(6)
            << "{\"permanent_id\":\"" << rep.permanent_id
            << "\",\"accepted\":" << (rep.accepted ? "true" : "false")
            << ",\"primary_metric\":" << rep.primary_metric
            << ",\"novel_metric\":" << rep.novel_metric
            << ",\"digest\":\"" << rep.journal_digest
            << "\",\"replay_digest\":\"" << rep.replay_digest << "\"}\n";
  return rep.accepted ? 0 : 1;
}
