# 2048 x 2048 cache and runtime comparison

The [GitHub Actions Cachegrind run](https://github.com/shyamalpandey019-beep/cache-aware-matmul/actions/runs/51938155937) built `matmul_avx2` with `g++ -O3 -mavx2` on a hosted x86_64 Linux runner and ran each variant once at dimension 2048, tile 128. Valgrind 3.26.0 used `--tool=cachegrind --cache-sim=yes`. Counters include process initialization and output clearing, although the matrix loop dominates the counts.

| Variant | Data references | Simulated D1 misses | D1 miss rate |
| --- | ---: | ---: | ---: |
| Reordered | 10,801,434,034 | 540,036,723 | 5.0% |
| Blocked, tile 128 | 11,051,128,210 | 616,122,530 | 5.6% |
| Explicit AVX2 | 12,974,071,241 | 540,034,677 | 4.2% |

Separately, in the project workspace's optimized native build, a three-trial 2048 x 2048 run measured 5,498.761 ms reordered, 2,507.494 ms blocked (tile 128), and 3,264.836 ms AVX2. The Cachegrind runner is a different machine and instrumentation changes runtime substantially; do not compare its timings with native timings.

**Interpretation:** tile-128 blocking was faster in native timing despite a *higher* simulated D1 miss rate than loop reordering. The available counters do not establish that fewer L1 misses caused the speedup. Cachegrind's simulated cache model differs from physical hardware; the runner reported an adjusted last-level cache model.
