cmake_minimum_required(VERSION 3.16)
project(poincare_index_kit_lite LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
add_compile_options(-Wall -Wextra -Werror)
include_directories(include)
add_executable(poincare_index_kit_lite_cli src/cli_entrypoint.cpp)
enable_testing()
add_executable(poincare_index_kit_lite_tests
  tests/test_all_suite.cpp
  tests/test_unit_core.cpp
  tests/test_domain_novel.cpp
  tests/test_boundary_guards.cpp
  tests/test_property_invariants.cpp
  tests/test_integration_pipeline.cpp
  tests/test_adversarial_corruption.cpp
  tests/test_concurrency_churn.cpp
  tests/test_smoke_cli.cpp)
target_compile_definitions(poincare_index_kit_lite_tests PRIVATE SQ_COMBINED_TESTS)
add_test(NAME full_suite COMMAND poincare_index_kit_lite_tests)
