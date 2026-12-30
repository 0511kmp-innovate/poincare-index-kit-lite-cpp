#include <iostream>
#include "sq/stage3_orchestrator.hpp"

int main() {
  const auto rep = sq::stages::run_full_pipeline();
  std::cout << rep.permanent_id << " ok=" << rep.accepted << " primary=" << rep.primary_metric << " novel=" << rep.novel_metric << "\n";
  return 0;
}
