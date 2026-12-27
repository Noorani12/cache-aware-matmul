#pragma once
#include <cstddef>
#include <vector>

using Matrix = std::vector<float>;   // row-major: element (i,j) is at i*n + j
const std::size_t BLOCK = 64;        // tile size

// Each function computes C += A * B for n x n matrices.
void naive(const Matrix& A, const Matrix& B, Matrix& C, std::size_t n);
void reordered(const Matrix& A, const Matrix& B, Matrix& C, std::size_t n);
void tiled(const Matrix& A, const Matrix& B, Matrix& C, std::size_t n);
void threaded(const Matrix& A, const Matrix& B, Matrix& C, std::size_t n, unsigned count);
