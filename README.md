# C++ Algorithms

Original C++ university algorithms, kept close to their coursework implementations. Small build fixes and clearly identified correctness fixes are allowed; the algorithms, input formats, and console output remain based on the original programs.

## Programs

- Graphs: Prim, Dijkstra, and Kruskal
- Divide and conquer: closest pair and counting inversions
- Dynamic programming: 0/1 knapsack, matrix-chain multiplication, and edit distance
- Backtracking: knapsack branch-and-bound, permutation generation, and 8 queens
- Data structures: array, array and heap, and disjoint sets

## Build

```sh
cmake -S . -B build
cmake --build build
```

Each source is built as a separate executable with the name shown in `CMakeLists.txt`. For example:

```sh
./build/dijkstra
```

Type or redirect the program's standard input format.
