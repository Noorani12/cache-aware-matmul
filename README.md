# Cache-Aware Matrix Multiplication (C++17)
**Live results:** (https://cache-aware-matmul.onrender.com/)

Compares naive, loop-reordered, tiled (64 x 64) and multithreaded n x n float matrix
multiplication. Every result is checked against the naive one.

![Speedup over naive](docs/speedup.svg)

## Build and run
    g++ -std=c++17 -O3 -pthread src/main.cpp src/matmul.cpp -o matmul
    ./matmul                 # Windows: .\matmul.exe
This overwrites `results.json`. Open `web/index.html` in a browser to see the saved run,
or load a new `results.json` there.

## Layout
    src/matmul.h, matmul.cpp   the four versions
    src/main.cpp               timing, checking, JSON output
    web/index.html             results viewer
    docs/speedup.svg           chart of the saved run

## Results (seconds, best of 3)
Windows, g++ 15.1.0 (MinGW-W64), -O3.

| n | naive | reordered | tiled | threaded |
|---|---|---|---|---|
| 256 | 0.0211 | 0.0050 | 0.0029 | 0.0066 |
| 512 | 0.338 | 0.0237 | 0.0244 | 0.0122 |
| 1024 | 10.48 | 0.628 | 0.607 | 0.309 |

## Observations
- At n=1024 the threaded version was about 34x faster than naive. This includes loop order, tiling and threads.
- Reordering alone was about 14x faster than naive at n=512 and 17x at n=1024.
- Tiling clearly helped at n=256, but not much at 512 or 1024.
- Threads were slower at n=256, likely due to thread creation overhead.

## Limitations
One machine and one block size. Cache misses were not measured, and compiler
auto-vectorization may contribute to the speedups.



## Reference
https://github.com/mit-han-lab/parallel-computing-tutorial
