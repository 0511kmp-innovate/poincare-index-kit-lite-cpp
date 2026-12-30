#include <chrono>
#include <iostream>
#include "sq/stage3_kernel.hpp"
#include "sq/stage3_novel_engine.hpp"

int main() {
  const auto rec = sq::DomainRecord::sample();
  const auto t0 = std::chrono::steady_clock::now();
  double acc = 0.0;
  for (int i = 0; i < 10000; ++i) {
    acc += sq::stages::evaluate_domain_kernel(rec) + sq::novel::evaluate_novel_kernel(rec.primary, rec.secondary);
  }
  const auto t1 = std::chrono::steady_clock::now();
  const double ms = std::chrono::duration<double, std::milli>(t1 - t0).count();
  std::cout << "iters=10000 elapsed_ms=" << ms << " acc=" << acc << "\n";
  return 0;
}
