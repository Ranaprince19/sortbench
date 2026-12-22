CXX      ?= g++
CXXFLAGS ?= -std=c++17 -O2 -Wall -Wextra

all: build/sortbench

build/sortbench: src/main.cpp src/sorts.cpp src/sorts.hpp
	mkdir -p build
	$(CXX) $(CXXFLAGS) src/main.cpp src/sorts.cpp -o $@

build/test_sorts: tests/test_sorts.cpp src/sorts.cpp src/sorts.hpp
	mkdir -p build
	$(CXX) $(CXXFLAGS) tests/test_sorts.cpp src/sorts.cpp -o $@

test: build/test_sorts
	./build/test_sorts

bench: all
	./scripts/run_bench.sh

report:
	tclsh scripts/report.tcl results/results.csv

clean:
	rm -rf build results

.PHONY: all test bench report clean
