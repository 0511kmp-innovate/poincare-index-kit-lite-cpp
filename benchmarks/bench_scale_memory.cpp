#include <cassert>
#include <iostream>
#include "sq/stage3_journal.hpp"
#include "sq/stage4_lru_cache.hpp"

int main() {
  sq::stages::HashChainedJournal j(256U);
  sq::stages::BoundedLruCache<int> c(256U);
  for (int i = 0; i < 5000; ++i) {
    (void)j.append("rec-" + std::to_string(i));
    c.put("k-" + std::to_string(i), i);
  }
  assert(j.blocks().size() == 256U && c.size() == 256U);
  std::cout << "memory_bound_ok blocks=256 lru=256\n";
  return 0;
}
