# Native kernel and tile sweep

On the project workspace x86_64 Linux CPU, compiled with `g++ -O3 -std=c++17 -mavx2`. Each row is the median of three `steady_clock` trials at 2048 x 2048, including output clearing. Runs were sequential and may be affected by load and CPU frequency. Exact recorded values are in [`native-sweep-2048.json`](native-sweep-2048.json). Run `make matmul_avx2 && python3 scripts/sweep_tiles.py` to repeat.

| Kernel | Tile | Median ms |
| --- | ---: | ---: |
| Loop-reordered | — | 4,738.513 |
| Explicit AVX2 on reordered layout | — | 2,178.001 |
| Blocked | 16 | 4,188.531 |
| Blocked | 32 | 2,504.435 |
| Blocked | 64 | 1,873.187 |
| Blocked | 128 | **1,435.616** |
| Blocked + explicit AVX2 | 16 | 3,837.345 |
| Blocked + explicit AVX2 | 32 | 2,842.004 |
| Blocked + explicit AVX2 | 64 | 3,124.574 |
| Blocked + explicit AVX2 | 128 | **2,648.037** |

Tile 128 was the fastest tested scalar blocked kernel, about 3.30x faster than loop-reordered in this run. Combining blocking with explicit AVX2 did **not** improve on scalar blocking in this implementation and build. The standalone AVX2 kernel follows the reordered layout; it is not blocked.

For reference, the naive kernel took 8,662.982 ms at **1024 x 1024 in one trial** of the same optimized binary; this is a separate dimension and must not be divided into 2048 x 2048 timings. The optimized variants passed a naive-reference elementwise check at 1024 x 1024 (tile 32) and at non-multiple dimensions 65 and 257. Each variant's 2048 checksum matched, but those large single-variant runs did not perform an elementwise reference check.
