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
    for (int ii = 0; ii < n; ii += tile)
        for (int kk = 0; kk < n; kk += tile)
            for (int jj = 0; jj < n; jj += tile)
                for (int i = ii; i < std::min(ii+tile,n); ++i)
                    for (int k = kk; k < std::min(kk+tile,n); ++k) {
                        const float aik = a[i*n+k];
                        for (int j = jj; j < std::min(jj+tile,n); ++j)
                            c[i*n+j] += aik * b[k*n+j];
                    }
}

int main(int argc, char** argv) {
    try {
        const int n = argc > 1 ? std::stoi(argv[1]) : 512;
        const int trials = argc > 2 ? std::stoi(argv[2]) : 5;
        const int tile = argc > 3 ? std::stoi(argv[3]) : 32;
        if (n < 1 || n > 2048 || trials < 1 || trials > 100 || tile < 1 || tile > n)
            throw std::invalid_argument("Usage: ./matmul [size 1..2048] [trials 1..100] [tile 1..size]");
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
        const double base = run("naive", [&](Matrix& c){naive(a,b,c,n);}, false);
        const double reorder = run("reordered", [&](Matrix& c){reordered(a,b,c,n);}, true);
        const double block = run("blocked", [&](Matrix& c){blocked(a,b,c,n,tile);}, true);
        std::cout << "speedup vs naive: reordered=" << base/reorder
                  << "x blocked=" << base/block << "x\n";
    } catch (const std::exception& e) {
        std::cerr << e.what() << "\n";
        return EXIT_FAILURE;
    }
}
