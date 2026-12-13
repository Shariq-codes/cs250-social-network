# Linux / macOS build. Uses AddressSanitizer and UBSan, as the handout requires.
CXX      = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -pedantic -g -Iinclude -fsanitize=address,undefined
LIB      = $(filter-out src/main.cpp,$(wildcard src/*.cpp))
TESTS    = $(wildcard tests/*.cpp)
HDR      = $(wildcard include/*.h)

all: build/network

build/network: $(LIB) src/main.cpp $(HDR) | build
	$(CXX) $(CXXFLAGS) $(LIB) src/main.cpp -o $@

build/tests: $(LIB) $(TESTS) $(HDR) tests/test_framework.h | build
	$(CXX) $(CXXFLAGS) $(LIB) $(TESTS) -o $@

test: build/tests
	./build/tests

bench: | build
	$(CXX) -std=c++17 -O2 -Iinclude $(LIB) bench/benchmark.cpp -o build/bench
	./build/bench

run: build/network
	./build/network

build:
	mkdir -p build

clean:
	rm -rf build

.PHONY: all test bench run clean
