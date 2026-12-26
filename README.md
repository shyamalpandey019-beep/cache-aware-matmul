# Cache-Aware Matrix Multiply Benchmark

A single-threaded C++17 benchmark of row-major square matrix multiplication. It compares a naive `i-j-k` loop, a locality-friendly `i-k-j` loop, a tiled `i-k-j` loop, and an explicit AVX2 intrinsics path (on supported x86 CPUs). It helps show when tiling matters as matrix size grows; it does not use a GPU.

## Build and run

Requires a C++17 compiler and Make. The default build is portable; AVX2 requires a compatible x86 CPU.

```bash
make run               # ./matmul 512 5 32
make run-avx2          # ./matmul_avx2 512 5 32
./matmul 2048 3 128 reordered
./matmul 2048 3 128 blocked
make profile           # separate gprof build; writes profile.txt
bash scripts/profile_cache.sh 512 32   # optional Linux perf hardware counters
make clean
```

Arguments are matrix dimension, trial count, tile size, and optional variant (`all`, `naive`, `reordered`, `blocked`, or `avx2` in the AVX2 build). `all` runs the naive reference and checks each optimized result with an absolute tolerance of `1e-4`. Single-variant mode is for independent profiling and does not perform a reference check; run `all` for correctness first. Every timed call includes clearing the output matrix. Inputs are generated once with a fixed seed outside timing. The program reports the median of repeated `std::chrono::steady_clock` measurements and a checksum. Use an odd number of trials for an unambiguous median.

## Measured results

On the project workspace's x86_64 Linux CPU with `g++ -O3`, 2048 x 2048 matrices and three trials per variant (single-variant mode), these were the medians from two sequential runs:

| Variant | Run 1 | Run 2 |
| --- | ---: | ---: |
| Reordered | 4,081.865 ms | 3,657.405 ms |
| Blocked, tile 128 | 1,462.124 ms | 1,438.196 ms |

The 128-element tiled kernel was **2.54x faster** than the reordered kernel in run 2. At 512 x 512, the reordered kernel was faster than the 32-element blocked kernel in the first run. At 1024 x 1024, relative performance varied between runs. The 2048 x 2048 result is an observation on this machine, not a universal crossover point. Outputs had matching checksums at 2048 and optimized variants passed the reference check at smaller sizes. Performance depends on CPU, compiler, system load, dimensions, and tile size.

The earlier 512 x 512 measurement (469.058 ms naive, 17.861 ms reordered, 24.038 ms blocked) was from the initial implementation before the blocked-loop bounds cleanup and AVX2 addition. Dividing the unrounded values gives 26.26x; rounded display values give 26.2x. It is retained as a historical measurement, not used to describe the current build's speedup.

## Profiling and compiler study

`make profile` builds separately with `-O2 -pg -fno-inline` and uses `gprof` to locate CPU-time hotspots. Its timings are not comparable to `-O3` release timings. `scripts/profile_cache.sh` runs each variant separately under `perf stat -e cache-references,cache-misses` **when hardware counters are available**. Hardware counters and Cachegrind were unavailable in the project workspace, so no cache-miss measurements are claimed.

[`analysis/compiler-notes.md`](analysis/compiler-notes.md) compares GCC `-O0` and `-O3 -mavx2` output for a row-update loop and records the observed AVX2 vector instructions. LLVM/Clang was not available here.
