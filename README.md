# Algorithms & Data Structures in C

**Thirteen classic data structures and algorithms written from scratch in C, each benchmarked to check its time complexity against real measurements.** Everything is hand-built, from dynamic stacks and hash tables to a binary heap and Dijkstra's algorithm, with no libraries and manual memory management.

`C` · `data structures` · `algorithms` · `benchmarking` · `complexity analysis` · `memory management`

![Benchmarks: search, sorting and shortest path](docs/benchmarks.png)

## Highlights

- **From brute force to Dijkstra:** shortest paths on a European rail network (Malmö → Kiruna) went from a depth-limited search that never finished, to 1.58 s with loop detection, 223 ms with pruning, and **63 µs with Dijkstra** on a binary heap, about 25,000× faster.
- **Measured, not assumed:** every project times its operations (best of k runs, cache warm-up), and its Big-O is checked against the data.
- **Memory-safe C:** manual `malloc` / `free` throughout, including recursive tree teardown and arrays that grow and shrink.
- **Write-ups:** each folder includes a technical report (`report.pdf`, LaTeX source in `report.tex`) explaining the design and the measurements.

```console
$ ./dijkstra Malmö Istanbul        # 139 cities explored on the Europe-wide network
shortest path 3285 found in 39.05us
```

## Projects

| # | Project | What's implemented | Measured result |
|---|---|---|---|
| 01 | [Arrays & performance](01-arrays-and-performance) | Benchmark harness: random access, linear search, duplicate search | O(1) · O(n) · O(n²) |
| 02 | [Stack calculator](02-hp35-calculator-stacks) | Reverse-Polish (HP-35 style) calculator on a static and a dynamic (grow/shrink) stack | Dynamic stack removes overflow |
| 03 | [Searching](03-searching-sorted-arrays) | Linear (unsorted / sorted) and binary (iterative / recursive) search | O(n) vs O(log n) |
| 04 | [Sorting](04-sorting) | Selection, insertion, merge sort | O(n²) vs O(n log n) |
| 05 | [Linked lists](05-linked-lists) | Singly linked list; append benchmarked by varying each list's length | O(n) in the first list only |
| 06 | [Linked-list queue](06-queues-linked-list) | Queue without and with a pointer to the last element | Enqueue O(n) → O(1) |
| 07 | [Circular buffer](07-queue-circular-buffer) | Array queue that wraps around and resizes | No wasted space |
| 08 | [Binary search tree](08-binary-search-trees) | Insert, lookup, in-order traversal (recursive and with an explicit stack) | Sorted traversal |
| 09 | [Breadth-first search](09-breadth-first-search) | Level-order traversal with a lazy `next()` iterator | Visit nodes on demand |
| 10 | [Hash tables](10-hash-tables) | Six designs on 10,000 Swedish postcodes, from key-as-index to separate chaining and open addressing, plus a collision study | O(1) lookup with far less memory |
| 11 | [Graph search](11-graphs-shortest-path) | DFS shortest path: depth limit → loop detection → dynamic pruning | Exponential → pruned |
| 12 | [Priority queues](12-priority-queues) | Two linked-list versions, a balanced tree and an array-based binary heap, plus `push` | Array heap fastest |
| 13 | [Dijkstra](13-dijkstra) | Shortest paths with a binary-heap priority queue | O(n log n), microseconds |

Where a folder contains several versions, files are numbered `v1_…`, `v2_…` in the order they were developed.

## Getting started

Each `.c` file is a standalone program:

```bash
cd 13-dijkstra
gcc -O2 dijkstra.c -o dijkstra
./dijkstra Malmö Berlin
```

Tested with GCC on Linux and macOS. Benchmarks print their timings to the terminal.

## Background

Built during **ID1021 Algorithms and Data Structures** at KTH Royal Institute of Technology (spring 2026). The assignment topics and datasets (`postnummer.csv`, `trains.csv`, `europe.csv`) came from the course; the implementations, benchmarks and reports are my own.

---
*Raghav Vijay · BSc Information and Communication Technology, KTH · [github.com/raghav-vjay](https://github.com/raghav-vjay)*
