# 2048 x 2048 cache and runtime comparison

A [GitHub Actions Cachegrind run](https://github.com/shyamalpandey019-beep/cache-aware-matmul/actions/runs/51938712559) built `matmul_avx2` with `g++ -O3 -mavx2` on a hosted x86_64 Linux runner. Valgrind 3.26.0 ran each variant once at dimension 2048 with `--tool=cachegrind --cache-sim=yes`. Counters include process initialization and output clearing, although the matrix loop dominates the counts.

| Variant | Data references | Simulated D1 read misses | All D1 misses | D1 miss rate |
| --- | ---: | ---: | ---: | ---: |
| Reordered | 10,801,434,036 | 537,938,230 | 540,038,099 | 5.0% |
| Blocked, tile 32 | 11,960,670,388 | 856,498,934 | 858,598,802 | 7.2% |
| Blocked, tile 64 | 11,339,539,267 | 692,744,726 | 694,844,594 | 6.1% |
| Blocked, tile 128 | 11,051,128,186 | 614,024,038 | 616,123,906 | 5.6% |
| Explicit AVX2 on reordered layout | 12,974,071,243 | 537,936,183 | 540,036,053 | 4.2% |

Separately, in the project workspace's optimized native build, a three-trial 2048 x 2048 run measured **5,498.761 ms reordered**, **2,507.494 ms blocked (tile 128)**, and **3,264.836 ms AVX2**. The Cachegrind runner is a different machine and instrumentation changes runtime substantially; do not compare its timings with native timings.

**Interpretation:** tile-128 blocking was faster than reordering in native runs despite *more* simulated D1 read misses (614.0 million versus 537.9 million), as well as a higher miss rate (5.6% versus 5.0%). Smaller tiles showed still higher simulated D1 misses in this setup. The later [tile sweep](native-sweep-2048.md) measured tile 128 fastest among the four tested tile sizes but combined blocked + AVX2 slower than scalar blocking. The counters do not establish a cache-miss cause for the speedup. The model differs from physical hardware; Valgrind also adjusted the runner's last-level cache description. The Cachegrind run predates the combined kernel and does not report its counters.
