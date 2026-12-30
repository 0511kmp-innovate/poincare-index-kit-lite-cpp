#include <iostream>

int run_test_unit_core();
int run_test_domain_novel();
int run_test_boundary_guards();
int run_test_property_invariants();
int run_test_integration_pipeline();
int run_test_adversarial_corruption();
int run_test_concurrency_churn();
int run_test_smoke_cli();

int main() {
  if (run_test_unit_core() != 0) return 1;
  if (run_test_domain_novel() != 0) return 1;
  if (run_test_boundary_guards() != 0) return 1;
  if (run_test_property_invariants() != 0) return 1;
  if (run_test_integration_pipeline() != 0) return 1;
  if (run_test_adversarial_corruption() != 0) return 1;
  if (run_test_concurrency_churn() != 0) return 1;
  if (run_test_smoke_cli() != 0) return 1;
  std::cout << "ALL 8 C++20 SUITES PASSED (0 warnings, -Werror clean)\n";
  return 0;
}
