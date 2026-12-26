# GCC optimization and assembly notes

`row_update.cpp` isolates the contiguous output-row update used by the reordered matrix kernel. The included Intel-syntax assembly files were generated on x86_64 Linux with:

```bash
g++ -S -masm=intel -O0 analysis/row_update.cpp -o analysis/asm/row_update_O0.s
g++ -S -masm=intel -O3 -mavx2 -fopt-info-vec-optimized analysis/row_update.cpp -o analysis/asm/row_update_O3_avx2.s
```

- At `-O0`, the compiler keeps the loop index and pointers in stack slots, calculates addresses repeatedly, and uses scalar `movss`, `mulss`, and `addss` instructions for one float per loop iteration.
- At `-O3 -mavx2`, GCC reported `loop vectorized using 32 byte vectors` and emits `vmulps`, `vaddps`, and `vmovups` with `ymm` registers for eight floats at a time. It also emits a 16-byte vector remainder and scalar tail for lengths not divisible by eight.
- The explicit AVX2 kernel in `main.cpp` uses `__m256` loads, multiplies, adds, and stores. It passes the same numerical correctness check as the scalar kernels, but is **not assumed faster** than GCC's auto-vectorized reordered loop.

This demonstrates a compiler optimization on an isolated row update. It is not evidence that the entire matrix multiplication runs eight times faster, and these assembly listings do not measure hardware cache misses. LLVM/Clang was not available in the workspace, so this note covers GCC only.
