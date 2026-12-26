// Isolates the contiguous row update used by the reordered and AVX2 kernels.
extern "C" void row_update(float* __restrict out, const float* __restrict in,
                           float scale, int n) {
    for (int j = 0; j < n; ++j) out[j] += scale * in[j];
}
