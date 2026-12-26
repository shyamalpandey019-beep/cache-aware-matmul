# Cache-Aware Matrix Multiply Benchmark

A single-threaded C++17 benchmark that compares three ways to multiply row-major square matrices:

| Variant | Loop order | Main idea |
| --- | --- | --- |
| Naive | `i-j-k` | Baseline with strided reads from the second matrix |
| Reordered | `i-k-j` | Traverses the second matrix and output row contiguously |
| Blocked | tiled `i-k-j` | Processes submatrices with a configurable tile size |

Each variant clears its output inside the timed region. Inputs are generated once with a fixed seed; initialization is excluded from timing. The program reports the median of repeated `std::chrono::steady_clock` measurements and a checksum. Every optimized result is checked against the naive output with absolute tolerance `1e-4`.

## Build and run

Requires a C++17 compiler and Make on Linux. `gprof` is optional for profiling.

```bash
make
./matmul 512 5 32     # dimension, trials, tile size
make run               # same default configuration
make profile           # separate gprof build; writes profile.txt
make clean
```

Default compiler flags: `-O3 -std=c++17 -Wall -Wextra -pedantic`. Try different dimensions and tile sizes to see how results change.

## Reference result

One run in the project workspace on an x86_64 Linux CPU (`g++ -O3`, 512 x 512, five trials, tile 32):

| Variant | Median runtime |
| --- | ---: |
| Naive | 469.058 ms |
| Reordered | 17.861 ms |
| Blocked | 24.038 ms |

Loop reordering was **26.26x faster** than naive in that run; the blocked version was **19.51x faster** than naive. Both optimized outputs passed the correctness check. Timings vary with CPU, compiler, system load, matrix size and tile size. Run locally before drawing performance conclusions for another machine.

A separate `gprof` build (`-O2 -pg -fno-inline`) identified the multiplication functions among CPU hotspots. Its timings are not compared with the release build. Hardware cache misses were not measured. This project does not use SIMD or GPU code.
