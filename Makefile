CXX ?= g++
CXXFLAGS := -std=c++20 -O2 -Wall -Wextra -Werror -Iinclude

all: cli test

cli:
	$(CXX) $(CXXFLAGS) src/cli_entrypoint.cpp -o build_cli && ./build_cli

test:
	$(CXX) $(CXXFLAGS) -DSQ_COMBINED_TESTS tests/test_all_suite.cpp tests/test_unit_core.cpp tests/test_domain_novel.cpp tests/test_boundary_guards.cpp tests/test_property_invariants.cpp tests/test_integration_pipeline.cpp tests/test_adversarial_corruption.cpp tests/test_concurrency_churn.cpp tests/test_smoke_cli.cpp -o build_tests && ./build_tests

clean:
	rm -f build_cli build_tests
