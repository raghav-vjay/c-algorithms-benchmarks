# Algorithms & Data Structures in C

Thirteen projects from **ID1021 Algorithms and Data Structures** at KTH Royal Institute of Technology (spring 2026, grade **A**).

Each data structure is implemented from scratch in plain C, with manual memory management and no libraries. Each one is then **benchmarked**, and its time complexity is worked out from the measured data. Every project folder includes a written report (`report.pdf`, LaTeX source in `report.tex`).

## Highlight: from brute force to Dijkstra

The last three projects model a rail network (Sweden, then Europe) and solve shortest paths three ways:

| Approach | Folder | Malmö → Kiruna |
|---|---|---|
| Naive depth-first search with a fixed limit | `11-graphs-shortest-path/simple_solution.c` | did not finish in reasonable time |
| DFS + loop detection + dynamic pruning | `11-graphs-shortest-path/max_ver.c` | ~95 ms |
| Dijkstra with a binary-heap priority queue | `13-dijkstra/dijkstra_alg.c` | ~30–60 µs |

```
$ ./dijkstra_alg Malmö Istanbul        # Europe-wide network, 139 cities explored
shortest path 3285 found in 39.05us
```

The report measures Dijkstra's running time against the number of cities explored and confirms **O(n log n)** growth.

## Projects

| # | Project | What's implemented | Measured result |
|---|---|---|---|
| 01 | [Arrays and performance](01-arrays-and-performance) | Benchmark harness (min-of-k timing, ns per operation) | Random access O(1), search O(n), duplicates O(n²) |
| 02 | [HP-35 calculator](02-hp35-calculator-stacks) | Reverse-Polish calculator on a static and a dynamic (grow/shrink) stack | Dynamic stack removes overflow |
| 03 | [Searching sorted arrays](03-searching-sorted-arrays) | Linear, sorted-linear, iterative and recursive binary search | O(n) vs O(log n) |
| 04 | [Sorting](04-sorting) | Selection, insertion, merge sort | O(n²) vs O(n log n); stability |
| 05 | [Linked lists](05-linked-lists) | Add / find / remove / append | Append is O(n) in the first list's length |
| 06 | [Queues (linked list)](06-queues-linked-list) | Queue with and without a pointer to the last element | Enqueue O(n) → O(1) |
| 07 | [Circular buffer queue](07-queue-circular-buffer) | Queue in an array that wraps around and resizes | No wasted space |
| 08 | [Binary search trees](08-binary-search-trees) | Insert, lookup, in-order traversal (recursive and explicit stack) | — |
| 09 | [Breadth-first search](09-breadth-first-search) | Level-order traversal + a lazy `next()` iterator | — |
| 10 | [Hash tables](10-hash-tables) | Five lookup strategies on 10,000 Swedish postcodes, incl. separate chaining and open addressing | Collision study over 6 table sizes |
| 11 | [Graphs](11-graphs-shortest-path) | Adjacency lists stored in a hash table; DFS shortest path with pruning | Exponential → pruned |
| 12 | [Priority queues](12-priority-queues) | Two linked-list versions, a balanced tree and an array heap, plus a `push` operation | Array heap fastest |
| 13 | [Dijkstra](13-dijkstra) | Shortest paths using a heap of path entries | O(n log n), µs per query |

## Build and run

Each program is a single self-contained C file:

```bash
cd 13-dijkstra
gcc -O2 dijkstra_alg.c -o dijkstra_alg
./dijkstra_alg Malmö Berlin
```

The benchmarks print their timings to the terminal. Tested with GCC on Linux and macOS.

## Notes

- Assignment specifications and the datasets (`postnummer.csv`, `trains.csv`, `europe.csv`) were provided by the course.
- `09-breadth-first-search/report.tex` references an image that isn't in this repo; use the included `report.pdf`.

**Author:** Raghav Vijay — BSc Information and Communication Technology, KTH
