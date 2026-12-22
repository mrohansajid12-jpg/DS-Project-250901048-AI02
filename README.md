<h1 align="center">Bank Transaction History Engine</h1>

<p align="center">
  <b>ID lookup and date-range statement queries on 150,000 records</b><br>
  Four data structures built from scratch in C++ and benchmarked head to head
</p>

<p align="center">
  M Rohan Sajid &nbsp;|&nbsp; Reg. No. 250901048 &nbsp;|&nbsp; AI02<br>
  209111 Data Structures, Fall 2026, Institute of Space Technology
</p>

---

## Contents

1. [Problem statement](#problem-statement)
2. [Data structures compared](#data-structures-compared)
3. [Repository layout](#repository-layout)
4. [Build and run](#build-and-run)
5. [Benchmark results](#benchmark-results)
6. [Verdict](#verdict)
7. [Notes and declaration](#notes-and-declaration)

## Problem statement

A bank has to answer two very different questions quickly:

- **Find** transaction #X (customer support, fraud checks, reversals).
- **Statement**: list one account's transactions between two dates.

This project implements four data structures from scratch in C++ and runs identical operations on identical data (150,000 synthetic records) at N = 10k, 25k, 50k, 100k and 150k.

**Operations:** insert, find by ID, delete by ID, date-range statement for an account, top-K largest amounts, and a 10,000-operation mixed stress test (40% find, 30% statement, 15% insert, 15% delete).

## Data structures compared

| # | Structure | Key idea |
|---|-----------|----------|
| 1 | Unsorted dynamic array | Baseline. Linear scan for every query. |
| 2 | Hash table (separate chaining) | Keyed by transaction ID. Rehashes at load factor 0.75. |
| 3 | AVL tree | Keyed by (account, timestamp, ID). Self-balancing with rotations. |
| 4 | AVL + Index | AVL tree for statements plus a hash index on ID. |

## Repository layout

| Folder | Contents |
|--------|----------|
| `src/` | Data structures (`array_store.h`, `hash_store.h`, `avl_store.h`, `indexed_store.h`), shared code (`common.h`), tests, `benchmark.cpp`, interactive driver `main.cpp` |
| `data_scripts/` | Dataset generator `generate.cpp` and a 100-line `sample.csv` |
| `benchmarks/` | `results.csv`, the timing and memory log |
| `report/` | Technical report (PDF) and benchmark plots |

## Build and run

Requires g++ with C++17 (tested with g++ 16.1.0 on Windows 11, Git Bash). Run from the repository root.

```bash
# 1. Generate the dataset (fixed seed 42, so it is identical on every run)
mkdir -p data
g++ -O2 -std=c++17 data_scripts/generate.cpp -o generate.exe
./generate.exe

# 2. Interactive driver (find, statement, insert, delete, stats)
g++ -O2 -std=c++17 src/main.cpp -o main.exe
./main.exe

# 3. Full benchmark (writes benchmarks/results.csv)
g++ -O2 -std=c++17 src/benchmark.cpp -o benchmark.exe
./benchmark.exe
```

The full `data/transactions.csv` is not committed (see `.gitignore`); the generator recreates it.

## Benchmark results

Time in milliseconds at N = 150,000:

| Operation | Array | Hash | AVL | AVL + Index |
|-----------|------:|-----:|----:|------------:|
| 1,000 finds by ID | 98.8 | 0.098 | 1148.1 | **0.058** |
| 200 statements | 40.2 | 961.3 | 0.261 | **0.234** |
| 1,000 deletes | 239.9 | **0.034** | 1182.8 | 0.578 |
| 10,000 mixed operations | 1561.7 | 9020.0 | 6834.1 | **7.2** |
| Peak memory (MB) | 18.00 | **10.01** | 10.30 | 20.31 |

![Benchmark plots](report/benchmark_plots.png)

## Verdict

- **Best overall: AVL + Index.** About 200x faster than the next best on the mixed test, at roughly twice the memory of a plain AVL tree.
- **Worst overall: hash table.** Excellent for ID lookups and deletes, but it has no ordering, so every statement scans all records.
- **Worst for ID lookups: plain AVL tree.** It is ordered by account and time, so a find by ID has to traverse the whole tree.

Full complexity analysis and discussion: [`report/DS_Project_Report.pdf`](report/DS_Project_Report.pdf).

## Notes and declaration

- Timings come from a single run on an Intel i7-1185G7 laptop, so small differences are noise.
- No external datasets are used. An AI assistant (Claude) was used for guidance, code review and report drafting, as declared in the report.
