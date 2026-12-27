#include "matmul.h"
#include <algorithm>
#include <functional>
#include <thread>

// 1. Naive i-j-k: walks down a column of B (jumps n floats each step).
void naive(const Matrix& A, const Matrix& B, Matrix& C, std::size_t n) {
    for (std::size_t i = 0; i < n; ++i)
        for (std::size_t j = 0; j < n; ++j)
            for (std::size_t k = 0; k < n; ++k)
                C[i*n + j] += A[i*n + k] * B[k*n + j];
}

// 2. Reordered i-k-j: walks along rows of B and C (neighbours in memory).
void reordered(const Matrix& A, const Matrix& B, Matrix& C, std::size_t n) {
    for (std::size_t i = 0; i < n; ++i)
        for (std::size_t k = 0; k < n; ++k) {
            float a = A[i*n + k];
            for (std::size_t j = 0; j < n; ++j)
                C[i*n + j] += a * B[k*n + j];
        }
}

// Tiled i-k-j for rows [first, last) of C. Used by versions 3 and 4.
void tiledRows(const Matrix& A, const Matrix& B, Matrix& C, std::size_t n,
               std::size_t first, std::size_t last) {
    for (std::size_t ii = first; ii < last; ii += BLOCK)
        for (std::size_t kk = 0; kk < n; kk += BLOCK)
            for (std::size_t jj = 0; jj < n; jj += BLOCK)
                for (std::size_t i = ii; i < std::min(ii + BLOCK, last); ++i)
                    for (std::size_t k = kk; k < std::min(kk + BLOCK, n); ++k) {
                        float a = A[i*n + k];
                        for (std::size_t j = jj; j < std::min(jj + BLOCK, n); ++j)
                            C[i*n + j] += a * B[k*n + j];
                    }
}

// 3. Tiled, one thread.
void tiled(const Matrix& A, const Matrix& B, Matrix& C, std::size_t n) {
    tiledRows(A, B, C, n, 0, n);
}

// 4. Each thread writes its own band of rows, so no lock is needed.
void threaded(const Matrix& A, const Matrix& B, Matrix& C, std::size_t n, unsigned count) {
    std::vector<std::thread> threads;
    std::size_t chunk = (n + count - 1) / count;   // rounds up
    for (std::size_t first = 0; first < n; first += chunk)
        threads.emplace_back(tiledRows, std::cref(A), std::cref(B), std::ref(C),
                             n, first, std::min(first + chunk, n));
    for (std::thread& t : threads) t.join();       // wait for all
}
