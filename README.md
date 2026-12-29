# C++ Algorithms

[![CI](https://github.com/Fadymbt/Cpp-algorithms/actions/workflows/ci.yml/badge.svg)](https://github.com/Fadymbt/Cpp-algorithms/actions/workflows/ci.yml)

My solutions from the algorithms course of my Computer Science degree. For each topic we were taught the algorithm and given a problem from the [UVa Online Judge](https://onlinejudge.org/) to solve with it, without using the standard library's containers or algorithms. So the dynamic array, heap, queue, disjoint sets, merge sort and dancing links are all written by hand inside each program.

The code is kept as I wrote it. I later went back over it to fix bugs (listed below) and added automated tests and CI.

## Programs

| Program | Algorithm | Problem |
| --- | --- | --- |
| [`dijkstra`](src/graphs/dijkstra.cpp) | Dijkstra's shortest paths with an indexed binary heap | UVa 10986, Sending email |
| [`kruskal`](src/graphs/kruskal.cpp) | Kruskal's minimum spanning tree with disjoint sets and merge sort | UVa 11631, Dark roads |
| [`prim`](src/graphs/prim.cpp) | Prim's minimum spanning tree, for the minimax path | UVa 534, Frogger |
| [`array_demo`](src/data-structures/array.cpp) | Breadth-first search with an array queue | UVa 924, Spreading the news |
| [`array_and_heap`](src/data-structures/array_and_heap.cpp) | Binary min-heap | UVa 10954, Add all |
| [`disjoint_sets`](src/data-structures/disjoint_sets.cpp) | Disjoint sets, union by size | UVa 10608, Friends |
| [`count_inversions`](src/divide-and-conquer/count_inversions.cpp) | Merge sort that counts inversions | UVa 10810, Ultra-QuickSort |
| [`closest_pair`](src/divide-and-conquer/closest_pair.cpp) | Divide-and-conquer closest pair of points | UVa 10245, The closest pair problem |
| [`knapsack`](src/dynamic-programming/knapsack.cpp) | 0/1 knapsack: memoised recursion, full table, two rows and one row | UVa 10130, SuperSale |
| [`matrix_chain`](src/dynamic-programming/matrix_chain.cpp) | Matrix chain multiplication, top-down and bottom-up | UVa 348, Optimal array multiplication sequence |
| [`edit_distance`](src/dynamic-programming/edit_distance.cpp) | Edit distance with the list of operations, in four versions like knapsack | UVa 526, String distance and transform process |
| [`knapsack_branch_bound`](src/backtracking/knapsack_branch_bound.cpp) | 0/1 knapsack with branch and bound | UVa 10130, SuperSale |
| [`permutations`](src/backtracking/permutations.cpp) | Permutation search with swaps, a used array, or dancing links | UVa 216, Getting in line |
| [`eight_queens`](src/backtracking/eight_queens.cpp) | N-queens with blocked squares, with dancing links or a column array | UVa 11195, Another n-queen problem |

Where a program has several versions of the algorithm, `ComputeKnapsack`, `ComputeEditDist`, `ComputeCore` or `Compute` chooses which one runs. All versions give the same answers.

## Build and test

Needs CMake 3.20 or newer and a C++17 compiler.

```sh
cmake -S . -B build
cmake --build build
ctest --test-dir build --output-on-failure
```

Each program reads the problem's input from standard input, for example:

```sh
./build/dijkstra < tests/samples/dijkstra.in
```

The tests run every program on the inputs in [`tests/samples/`](tests/samples) and compare the output. CI runs them with GCC under AddressSanitizer and UndefinedBehaviorSanitizer, and with Clang. To use the sanitizers locally:

```sh
cmake -S . -B build -DSANITIZE=ON -DCMAKE_BUILD_TYPE=Debug
```

## Bugs fixed since

- `array.cpp`: the BFS queue had a fixed size of 100 and overflowed on larger graphs.
- `matrix_chain.cpp`: the bottom-up version never set the cost of a single matrix to 0, so it added `INT_MAX + INT_MAX`.
- `eight_queens.cpp`: the column-array version called the dancing-links function for the next row.
- `knapsack_branch_bound.cpp`: the bound read one item past the end of the array.
- `array_and_heap.cpp`: moving down the heap read past the last element, and the total cost could overflow an `int`.
- `dijkstra.cpp`: adding an edge to an unreachable node's `INT_MAX` distance overflowed.
- `edit_distance.cpp`: the last character was cut off when a line had no line break.
- `prim.cpp`: removing the last element wrote past the end of the array.
- Memory leaks in `dijkstra`, `kruskal`, `prim`, `closest_pair`, `array` and `disjoint_sets`.

## License

[MIT](LICENSE)
