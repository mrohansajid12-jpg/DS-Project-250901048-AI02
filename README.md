# \# Bank Transaction History Engine

# 

# \*\*DS-Project-250901048-AI02\*\* | M Rohan Sajid | Reg. No. 250901048 | AI02

# Course 209111 Data Structures, Fall 2026, Institute of Space Technology

# 

# \## Problem statement

# 

# A bank must answer two very different queries quickly: find a transaction by ID, and list an

# account's transactions between two dates. This project implements four data structures from

# scratch in C++ and benchmarks them on the same operations and data (150,000 synthetic records,

# N = 10k, 25k, 50k, 100k, 150k).

# 

# \## Data structures compared

# 

# | Structure | Key idea |

# |---|---|

# | Unsorted dynamic array | Baseline, linear scan for every query |

# | Hash table (separate chaining) | Keyed by transaction ID, rehash at load factor 0.75 |

# | AVL tree | Keyed by (account, timestamp, ID), self-balancing with rotations |

# | AVL + Index | AVL tree for statements plus a hash index on ID |

# 

# Operations: insert, find by ID, delete by ID, date-range statement for an account, top-K largest

# amounts, and a 10,000-operation mixed stress test (40% find, 30% statement, 15% insert, 15% delete).

# 

# \## Repository layout

# 

# \- `src/` data structures (`array\_store.h`, `hash\_store.h`, `avl\_store.h`, `indexed\_store.h`), shared code (`common.h`), tests, benchmark (`benchmark.cpp`) and interactive driver (`main.cpp`)

# \- `data\_scripts/` dataset generator (`generate.cpp`) and a 100-line `sample.csv`

# \- `benchmarks/` `results.csv` (timing and memory log)

# \- `report/` technical report PDF and benchmark plots

# 

# \## Build and run

# 

# Requires g++ with C++17 (tested with g++ 16.1.0 on Windows 11, Git Bash). Run from the repository root.

# 

# ```bash

# mkdir -p data

# g++ -O2 -std=c++17 data\_scripts/generate.cpp -o generate.exe \&\& ./generate.exe   # creates data/transactions.csv

# g++ -O2 -std=c++17 src/main.cpp -o main.exe                                       # interactive driver

# g++ -O2 -std=c++17 src/benchmark.cpp -o benchmark.exe                             # benchmark, writes benchmarks/results.csv

# ./main.exe

# ```

# 

# The generator uses a fixed seed (42), so the dataset is identical on every run. The full CSV is

# not committed (it is in `.gitignore`).

# 

# The interactive driver loads the dataset, then offers find, statement/top-K, insert, delete,

# stats (AVL height, rotations, hash collisions) and a full benchmark run.

# 

# \## Results summary (N = 150,000, time in ms)

# 

# | Operation | Array | Hash | AVL | AVL+Index |

# |---|---|---|---|---|

# | 1,000 finds by ID | 98.8 | 0.098 | 1148.1 | 0.058 |

# | 200 statements | 40.2 | 961.3 | 0.261 | 0.234 |

# | 1,000 deletes | 239.9 | 0.034 | 1182.8 | 0.578 |

# | 10,000 mixed operations | 1561.7 | 9020.0 | 6834.1 | 7.2 |

# | Peak memory (MB) | 18.00 | 10.01 | 10.30 | 20.31 |

# 

# \*\*Verdict:\*\* AVL+Index is best overall (about 200x faster than the next best on the mixed test,

# at twice the memory of a plain AVL tree). The hash table is worst overall on this workload because

# it cannot answer range queries; the plain AVL tree is worst at ID lookup. See `report/DS\_Project\_Report.pdf`

# for the complexity analysis and full discussion.

# 

# \## Notes

# 

# \- Timings are from a single run on an i7-1185G7 laptop, so small differences are noise.

# \- No external datasets are used. An AI assistant (Claude) was used for guidance, code review and report drafting, as declared in the report.

