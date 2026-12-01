# Algorithms & Data Structures in C

**Thirteen classic data structures and algorithms, built from scratch in C and timed to see whether the theory holds up.**

I didn't want to just *know* that binary search is O(log n) or that a hash table gives O(1) lookups; I wanted to measure it. So every structure here is hand-written (no libraries, manual memory management) and comes with a benchmark and a short technical report. The project ends with a route planner for the European rail network that answers in microseconds.

`C` · `data structures` · `algorithms` · `benchmarking` · `complexity analysis` · `memory management`

![Benchmarks: search, sorting and shortest path](docs/benchmarks.png)
*Measured on my own implementations (best of 10–25 runs). Log scales: the gaps are much bigger than they look.*

## Highlights

- **From brute force to Dijkstra:** finding the fastest train route Malmö → Kiruna went from a depth-limited search that never finished, to 1.58 s with loop detection, 223 ms with pruning, and **63 µs with Dijkstra** on a binary heap: about **25,000× faster**.
- **Measured, not assumed:** every benchmark uses the best of k runs and warms up the cache first, and the Big-O is checked against the numbers.
- **Careful with memory:** `malloc` / `free` everywhere, including recursive tree teardown and arrays that grow and shrink on demand.
- **Written up properly:** each folder has a report (`report.pdf`, LaTeX source in `report.tex`) explaining the design, the results and what surprised me.

## See it run

Real output from the programs in this repo (timings vary between machines):

**Route planning with Dijkstra** on the Swedish rail network:
```console
$ ./dijkstra Malmö Kiruna
shortest path 1162 found in 44.54us
 with 116 entries
$ ./dijkstra Stockholm Göteborg
shortest path 211 found in 11.02us
 with 28 entries
```
The same Malmö → Kiruna query with my best depth-first search, for comparison:
```console
$ ./v3_dfs_dynamic_pruning Malmö Kiruna
shortest path 1162 found in 95.27ms
```

**Reverse-Polish calculator** (HP-35 style) on a stack that grows as needed: `(4 + 2) × 3`
```console
$ ./dynamic_stack_calculator
HP-35 pocket calculator
 > 4
 > 2
 > +
 > 3
 > *
 >
the result is: 18
```

**Hash table with open addressing**, looking up Swedish postcodes:
```console
$ ./v6_open_addressing
Key: 11115, Steps: 1, runtime: 0.69 ns
Key: 98499, Steps: 5, runtime: 8.28 ns
```

**Tree traversals:** a binary search tree printed in order, and the same kind of tree walked level by level (breadth-first):
```console
$ ./binary_search_tree
2 3 4 5 6 7 8
$ ./breadth_first_search
4 2 6 1 3 5 7
```

## How the route planner works

Each city keeps a linked list of its train connections, and cities are found through my own hash table. Dijkstra then always expands the shortest path found so far, which it gets from a binary-heap priority queue in O(log n):

```c
while (!is_empty(hp)) {
    path *p = dequeue(hp);                         // shortest path so far
    if (done[p->city->id] != NULL) continue;       // already settled
    done[p->city->id] = p;
    if (p->city == to) return done;                // reached the destination

    for (conn *c = p->city->connections; c != NULL; c = c->next) {
        path *next = malloc(sizeof(path));
        next->city = c->dst;
        next->prev = p->city;
        next->dist = p->dist + c->dist;
        enqueue(hp, next);                         // bubbles up the heap
    }
}
```

Getting there took four attempts, all kept in folders 11–13: a plain depth-first search with a depth limit, then loop detection, then pruning paths that are already longer than the best one found, and finally Dijkstra.

## Projects

| # | Project | What I built | What the measurements showed |
|---|---|---|---|
| 01 | [Arrays & performance](01-arrays-and-performance) | Benchmark harness: random access, linear search, duplicate search | O(1) · O(n) · O(n²) |
| 02 | [Stack calculator](02-hp35-calculator-stacks) | Reverse-Polish calculator on a static and a dynamic (grow/shrink) stack | The dynamic stack never overflows |
| 03 | [Searching](03-searching-sorted-arrays) | Linear (unsorted / sorted) and binary (iterative / recursive) search | O(n) vs O(log n) |
| 04 | [Sorting](04-sorting) | Selection, insertion and merge sort | O(n²) vs O(n log n) |
| 05 | [Linked lists](05-linked-lists) | Singly linked list; append benchmarked by varying each list's length | Cost depends only on the first list |
| 06 | [Linked-list queue](06-queues-linked-list) | Queue without, then with, a pointer to the last element | Enqueue O(n) → O(1) |
| 07 | [Circular buffer](07-queue-circular-buffer) | Array queue that wraps around and resizes | No wasted space |
| 08 | [Binary search tree](08-binary-search-trees) | Insert, lookup, in-order traversal (recursive and with an explicit stack) | Sorted output for free |
| 09 | [Breadth-first search](09-breadth-first-search) | Level-order traversal with a lazy `next()` iterator | Visits nodes only on demand |
| 10 | [Hash tables](10-hash-tables) | Six designs on 10,000 Swedish postcodes, from key-as-index to chaining and open addressing, plus a collision study | O(1) lookups with far less memory |
| 11 | [Graph search](11-graphs-shortest-path) | Depth-first shortest path: depth limit → loop detection → pruning | Exponential → manageable |
| 12 | [Priority queues](12-priority-queues) | Two linked-list versions, a balanced tree and an array-based binary heap | The array heap wins |
| 13 | [Dijkstra](13-dijkstra) | Shortest paths with a binary-heap priority queue | Microseconds, even across Europe |

Where a folder has several versions, the files are numbered `v1_…`, `v2_…` in the order I developed them, so you can follow how each idea improved.

## Skills this project shows

| Skill | Where to look |
|---|---|
| **Low-level C** | Pointers, structs, dynamic arrays and manual memory management in every folder |
| **Algorithm design** | Shortest-path search refined step by step (folders 11 → 13) |
| **Choosing data structures** | Six hash-table designs compared on the same data (folder 10); four priority queues (folder 12) |
| **Performance measurement** | Benchmark harness with warm-up and best-of-k timing (folder 01, used throughout) |
| **Complexity analysis** | Every report compares measured growth with the expected Big-O |
| **Technical writing** | 13 reports written in LaTeX with plots and tables |

## Getting started

Every `.c` file is a standalone program:

```bash
cd 13-dijkstra
gcc -O2 dijkstra.c -o dijkstra
./dijkstra Malmö Berlin
```

Tested with GCC on Linux and macOS. Programs that read data (`*.csv`) expect to be run from their own folder.

## Background

I built these during **ID1021 Algorithms and Data Structures** at KTH Royal Institute of Technology (spring 2026). The assignment topics and datasets (`postnummer.csv`, `trains.csv`, `europe.csv`) came from the course; the implementations, benchmarks and reports are mine.

---
*Raghav Vijay · BSc Information and Communication Technology, KTH · [github.com/raghav-vjay](https://github.com/raghav-vjay)*
