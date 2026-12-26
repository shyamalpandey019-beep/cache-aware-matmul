# 2048 x 2048 cache and runtime comparison

A [GitHub Actions Cachegrind run](https://github.com/shyamalpandey019-beep/cache-aware-matmul/actions/runs/51938712559) built `matmul_avx2` with `g++ -O3 -mavx2` on a hosted x86_64 Linux runner. Valgrind 3.26.0 ran each variant once at dimension 2048 with `--tool=cachegrind --cache-sim=yes`. Counters include process initialization and output clearing, although the matrix loop dominates the counts.

| Variant | Data references | Simulated D1 misses | D1 miss rate |
| --- | ---: | ---: | ---: |
| Reordered | 10,801,434,036 | 540,038,099 | 5.0% |
| Blocked, tile 32 | 11,960,670,388 | 858,598,802 | 7.2% |
| Blocked, tile 64 | 11,339,539,267 | 694,844,594 | 6.1% |
| Blocked, tile 128 | 11,051,128,186 | 616,123,906 | 5.6% |
| Explicit AVX2 | 12,974,071,243 | 540,036,053 | 4.2% |

Separately, in the project workspace's optimized native build, a three-trial 2048 x 2048 run measured **5,498.761 ms reordered**, **2,507.494 ms blocked (tile 128)**, and **3,264.836 ms AVX2**. The Cachegrind runner is a different machine and instrumentation changes runtime substantially; do not compare its timings with native timings.

**Interpretation:** tile-128 blocking was about 2.2x faster than reordering in the native run despite a *higher* simulated D1 miss rate (5.6% versus 5.0%). Smaller tiles showed still higher simulated D1 miss rates in this setup. These counters do not establish that fewer L1 misses caused the runtime gain. The model differs from physical hardware; Valgrind also adjusted the runner's last-level cache description.
