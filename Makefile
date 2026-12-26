CXX ?= g++
.PHONY: run run-avx2 profile clean
CXXFLAGS ?= -O3 -std=c++17 -Wall -Wextra -pedantic

matmul: main.cpp
	$(CXX) $(CXXFLAGS) $< -o $@

matmul_avx2: main.cpp
	$(CXX) $(CXXFLAGS) -mavx2 $< -o $@

run: matmul
	./matmul 512 5 32

run-avx2: matmul_avx2
	./matmul_avx2 512 5 32

profile:
	$(CXX) -O2 -std=c++17 -pg -fno-inline main.cpp -o matmul_profile
	./matmul_profile 512 1 32
	gprof ./matmul_profile gmon.out > profile.txt

clean:
	rm -f matmul matmul_avx2 matmul_profile gmon.out profile.txt
