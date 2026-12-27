// Times the four versions, checks them and writes results.json.
#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstddef>
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <string>
#include <thread>
#include <vector>

#include "matmul.h"

// Floats round differently when added in a different order, so allow a tiny error.
bool same(const Matrix& X, const Matrix& Y) {
    for (std::size_t i = 0; i < X.size(); ++i)
        if (std::fabs(X[i] - Y[i]) > 0.001f * std::max(1.0f, std::fabs(Y[i])))
            return false;
    return true;
}

// Runs one version 3 times and returns the fastest time in seconds.
double timeIt(int version, const Matrix& A, const Matrix& B, Matrix& C,
              std::size_t n, unsigned count) {
    double best = 1e30;
    for (int run = 0; run < 3; ++run) {
        std::fill(C.begin(), C.end(), 0.0f);
        auto start = std::chrono::steady_clock::now();
        if (version == 0) naive(A, B, C, n);
        else if (version == 1) reordered(A, B, C, n);
        else if (version == 2) tiled(A, B, C, n);
        else threaded(A, B, C, n, count);
        auto stop = std::chrono::steady_clock::now();
        best = std::min(best, std::chrono::duration<double>(stop - start).count());
    }
    return best;
}

int main(int argc, char** argv) {
    // Sizes come from the command line, e.g. ./matmul 500 1000
    std::vector<std::size_t> sizes;
    for (int i = 1; i < argc; ++i) {
        long value = std::atol(argv[i]);
        if (value <= 0) { std::cerr << "Sizes must be positive integers\n"; return 1; }
        sizes.push_back(value);
    }
    if (sizes.empty()) sizes = {256, 512, 1024};

    unsigned count = std::max(1u, std::thread::hardware_concurrency());
    const std::string names[] = {"naive", "reordered", "tiled", "threaded"};
    bool allMatch = true;

    std::ofstream json("results.json");
    json << "{\n  \"threads\": " << count << ",\n  \"block\": " << BLOCK
         << ",\n  \"results\": [";
    const char* separator = "\n";

    for (std::size_t n : sizes) {
        Matrix A(n*n), B(n*n), C(n*n), expected(n*n);
        for (std::size_t i = 0; i < n*n; ++i) {    // same data on every run
            A[i] = (i % 100) / 100.0f;
            B[i] = (i % 77) / 77.0f;
        }
        for (int v = 0; v < 4; ++v) {
            double seconds = timeIt(v, A, B, C, n, count);
            if (v == 0) expected = C;              // naive is the reference
            bool match = same(C, expected);
            allMatch = allMatch && match;

            std::cout << "n=" << n << "  " << names[v] << "  " << seconds << " s  "
                      << (match ? "OK" : "MISMATCH") << '\n';
            json << separator << "    {\"n\": " << n << ", \"version\": \"" << names[v]
                 << "\", \"seconds\": " << seconds
                 << ", \"match\": " << (match ? "true" : "false") << "}";
            separator = ",\n";
        }
    }
    json << "\n  ]\n}\n";
    return allMatch ? 0 : 1;
}
