# Algorithms & Data Structures in C

Thirteen data structures and algorithms written from scratch in plain C, each benchmarked, with its time complexity worked out from the measured data.

| Course | Term | Type | Tools |
|---|---|---|---|
| ID1021 Algorithms and Data Structures, KTH | Spring 2026 | Individual | C, GCC, LaTeX |

## Highlights

- **No libraries:** every structure uses manual memory management (`malloc` / `free`), including recursive tree teardown.
- **Measured:** each project times its operations (best of k runs, cache warm-up) and checks the expected Big-O against the data.
- **From brute force to Dijkstra:** shortest paths on a European rail network went from a search that couldn't finish, to ~95 ms with pruning, to tens of microseconds with Dijkstra.
- **A report for every project:** each folder has a written report (`report.pdf`, LaTeX source in `report.tex`).

```
$ ./dijkstra Malmö Istanbul        # Europe-wide network, 139 cities explored
shortest path 3285 found in 39.05us
```

## Contents

| # | Folder | What's implemented | Result |
|---|---|---|---|
| 01 | [arrays-and-performance](01-arrays-and-performance) | Benchmark harness: random access, linear search, duplicate search | O(1), O(n), O(n²) |
| 02 | [hp35-calculator-stacks](02-hp35-calculator-stacks) | Reverse-Polish calculator on a static and a dynamic (grow/shrink) stack | Dynamic stack removes overflow |
| 03 | [searching-sorted-arrays](03-searching-sorted-arrays) | Linear search (unsorted / sorted), binary search (iterative / recursive) | O(n) vs O(log n) |
| 04 | [sorting](04-sorting) | Selection, insertion and merge sort | O(n²) vs O(n log n) |
| 05 | [linked-lists](05-linked-lists) | Singly linked list; append benchmarked by varying each list's length | O(n) in the first list only |
| 06 | [queues-linked-list](06-queues-linked-list) | Queue without and with a pointer to the last element | Enqueue O(n) → O(1) |
| 07 | [queue-circular-buffer](07-queue-circular-buffer) | Array queue that wraps around and resizes | No wasted space |
| 08 | [binary-search-trees](08-binary-search-trees) | Insert, lookup, in-order traversal (recursive and with an explicit stack) | Sorted output |
| 09 | [breadth-first-search](09-breadth-first-search) | Level-order traversal + a lazy `next()` iterator | — |
| 10 | [hash-tables](10-hash-tables) | v1–v6: string keys → integer keys → key as index → collision study → separate chaining → open addressing (10,000 Swedish postcodes) | O(1) lookup with far less memory |
| 11 | [graphs-shortest-path](11-graphs-shortest-path) | v1–v3: DFS with a depth limit → loop detection → dynamic pruning | Exponential → pruned |
| 12 | [priority-queues](12-priority-queues) | v1–v4: two linked-list versions → balanced tree → binary heap, plus `push` | Array heap fastest |
| 13 | [dijkstra](13-dijkstra) | Dijkstra with a binary-heap priority queue | O(n log n) |

In folders with several versions, files are numbered `v1_…`, `v2_…` in the order the report presents them.

## How to run

Each `.c` file is a self-contained program:

```bash
cd 13-dijkstra
gcc -O2 dijkstra.c -o dijkstra
./dijkstra Malmö Berlin
```

Benchmarks print their timings to the terminal. Tested with GCC on Linux and macOS.

## Notes & credits

- Assignment specifications and the datasets (`postnummer.csv`, `trains.csv`, `europe.csv`) were provided by the course.
- `09-breadth-first-search/report.tex` references a hand-drawn figure not included here; `report.pdf` is complete.

---
*Part of [Raghav Vijay's portfolio](https://github.com/raghav-vjay) · BSc Information and Communication Technology, KTH Royal Institute of Technology*
