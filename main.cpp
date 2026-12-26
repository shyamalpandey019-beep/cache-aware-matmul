#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstdlib>
#include <iomanip>
#include <iostream>
#include <numeric>
#include <random>
#include <stdexcept>
#include <string>
#include <vector>
#if defined(__AVX2__)
#include <immintrin.h>
#endif

using Matrix = std::vector<float>;

void naive(const Matrix& a, const Matrix& b, Matrix& c, int n) {
    std::fill(c.begin(), c.end(), 0.0f);
    for (int i = 0; i < n; ++i)
        for (int j = 0; j < n; ++j)
            for (int k = 0; k < n; ++k)
                c[i*n+j] += a[i*n+k] * b[k*n+j];
}

void reordered(const Matrix& a, const Matrix& b, Matrix& c, int n) {
    std::fill(c.begin(), c.end(), 0.0f);
    for (int i = 0; i < n; ++i)
        for (int k = 0; k < n; ++k) {
            const float aik = a[i*n+k];
            for (int j = 0; j < n; ++j)
                c[i*n+j] += aik * b[k*n+j];
        }
}

void blocked(const Matrix& a, const Matrix& b, Matrix& c, int n, int tile) {
    std::fill(c.begin(), c.end(), 0.0f);
    for (int ii = 0; ii < n; ii += tile) {
        const int i_end = std::min(ii + tile, n);
        for (int kk = 0; kk < n; kk += tile) {
            const int k_end = std::min(kk + tile, n);
            for (int jj = 0; jj < n; jj += tile) {
                const int j_end = std::min(jj + tile, n);
                for (int i = ii; i < i_end; ++i)
                    for (int k = kk; k < k_end; ++k) {
                        const float aik = a[i*n+k];
                        for (int j = jj; j < j_end; ++j)
                            c[i*n+j] += aik * b[k*n+j];
                    }
            }
        }
    }
}

#if defined(__AVX2__)
void avx2(const Matrix& a, const Matrix& b, Matrix& c, int n) {
    std::fill(c.begin(), c.end(), 0.0f);
    for (int i = 0; i < n; ++i)
        for (int k = 0; k < n; ++k) {
            const __m256 aik = _mm256_set1_ps(a[i*n+k]);
            int j = 0;
            for (; j + 8 <= n; j += 8) {
                const int offset = i*n+j;
                const __m256 bv = _mm256_loadu_ps(&b[k*n+j]);
                const __m256 cv = _mm256_loadu_ps(&c[offset]);
                _mm256_storeu_ps(&c[offset], _mm256_add_ps(cv, _mm256_mul_ps(aik, bv)));
            }
            for (; j < n; ++j)
                c[i*n+j] += a[i*n+k] * b[k*n+j];
        }
}

void blocked_avx2(const Matrix& a, const Matrix& b, Matrix& c, int n, int tile) {
    std::fill(c.begin(), c.end(), 0.0f);
    for (int ii = 0; ii < n; ii += tile) {
        const int i_end = std::min(ii + tile, n);
        for (int kk = 0; kk < n; kk += tile) {
            const int k_end = std::min(kk + tile, n);
            for (int jj = 0; jj < n; jj += tile) {
                const int j_end = std::min(jj + tile, n);
                for (int i = ii; i < i_end; ++i)
                    for (int k = kk; k < k_end; ++k) {
                        const __m256 aik = _mm256_set1_ps(a[i*n+k]);
                        int j = jj;
                        for (; j + 8 <= j_end; j += 8) {
                            const int offset = i*n+j;
                            const __m256 bv = _mm256_loadu_ps(&b[k*n+j]);
                            const __m256 cv = _mm256_loadu_ps(&c[offset]);
                            _mm256_storeu_ps(&c[offset], _mm256_add_ps(cv, _mm256_mul_ps(aik, bv)));
                        }
                        for (; j < j_end; ++j)
                            c[i*n+j] += a[i*n+k] * b[k*n+j];
                    }
            }
        }
    }
}
#endif

int main(int argc, char** argv) {
    try {
        const int n = argc > 1 ? std::stoi(argv[1]) : 512;
        const int trials = argc > 2 ? std::stoi(argv[2]) : 5;
        const int tile = argc > 3 ? std::stoi(argv[3]) : 32;
        const std::string variant = argc > 4 ? argv[4] : "all";
        if (n < 1 || n > 2048 || trials < 1 || trials > 100 || tile < 1 || tile > n)
            throw std::invalid_argument("Usage: ./matmul [size 1..2048] [trials 1..100] [tile 1..size] [all|naive|reordered|blocked|avx2|blocked-avx2]");
        std::mt19937 rng(2026);
        std::uniform_real_distribution<float> dist(-0.1f, 0.1f);
        Matrix a(n*n), b(n*n), ref(n*n), out(n*n);
        for (auto& x : a) x = dist(rng);
        for (auto& x : b) x = dist(rng);

        auto run = [&](const char* name, auto&& fn, bool check) {
            std::vector<double> ms;
            for (int t = 0; t < trials; ++t) {
                const auto start = std::chrono::steady_clock::now();
                fn(out);
                const auto end = std::chrono::steady_clock::now();
                ms.push_back(std::chrono::duration<double, std::milli>(end-start).count());
                if (check) {
                    for (size_t p = 0; p < out.size(); ++p)
                        if (std::abs(out[p]-ref[p]) > 1e-4f)
                            throw std::runtime_error(std::string(name)+" failed correctness check");
                }
            }
            if (!check) ref = out;
            std::sort(ms.begin(), ms.end());
            const double checksum = std::accumulate(out.begin(), out.end(), 0.0);
            std::cout << name << ": median=" << std::fixed << std::setprecision(3)
                      << ms[trials/2] << " ms, checksum=" << checksum << "\n";
            return ms[trials/2];
        };
        std::cout << "size=" << n << " trials=" << trials << " tile=" << tile << "\n";
        if (variant == "all") {
            const double base = run("naive", [&](Matrix& c){naive(a,b,c,n);}, false);
            const double reorder = run("reordered", [&](Matrix& c){reordered(a,b,c,n);}, true);
            const double block = run("blocked", [&](Matrix& c){blocked(a,b,c,n,tile);}, true);
#if defined(__AVX2__)
            const double vectorized = run("avx2", [&](Matrix& c){avx2(a,b,c,n);}, true);
            const double blocked_vectorized = run("blocked-avx2", [&](Matrix& c){blocked_avx2(a,b,c,n,tile);}, true);
#endif
            std::cout << "speedup vs naive: reordered=" << base/reorder
                      << "x blocked=" << base/block << "x";
#if defined(__AVX2__)
            std::cout << " avx2=" << base/vectorized << "x blocked-avx2=" << base/blocked_vectorized << "x";
#endif
            std::cout << "\n";
        } else if (variant == "naive") {
            run("naive", [&](Matrix& c){naive(a,b,c,n);}, false);
        } else if (variant == "reordered") {
            run("reordered", [&](Matrix& c){reordered(a,b,c,n);}, false);
        } else if (variant == "blocked") {
            run("blocked", [&](Matrix& c){blocked(a,b,c,n,tile);}, false);
#if defined(__AVX2__)
        } else if (variant == "avx2") {
            run("avx2", [&](Matrix& c){avx2(a,b,c,n);}, false);
        } else if (variant == "blocked-avx2") {
            run("blocked-avx2", [&](Matrix& c){blocked_avx2(a,b,c,n,tile);}, false);
#endif
        } else {
            throw std::invalid_argument("Unknown variant or AVX2 not enabled in this build");
        }
    } catch (const std::exception& e) {
        std::cerr << e.what() << "\n";
        return EXIT_FAILURE;
    }
}
