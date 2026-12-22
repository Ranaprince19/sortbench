# SortBench

Compares sorting algorithms written from scratch in C++ with `std::sort`, across different input sizes and patterns, on Linux.

| Part | Language | What it does |
|---|---|---|
| `src/` | C++17 | Insertion, merge, quick and heap sort, plus a timer that prints one CSV line |
| `scripts/run_bench.sh` | Bash | Builds the program, runs every combination and saves `results/results.csv` |
| `scripts/report.tcl` | TCL | Reads the CSV and prints a table per input pattern, marking the fastest |
| `tests/` | C++17 | Checks each algorithm against `std::sort` on 307 inputs |

## Run it

Ubuntu, or Ubuntu on WSL for Windows:

```bash
sudo apt update && sudo apt install -y g++ make tcl

make test      # check that the sorts are correct
make bench     # run the benchmark
make report    # print the tables
```

Use your own sizes with `./scripts/run_bench.sh 5000 50000`.

## Algorithms

| Algorithm | Average | Worst | Extra memory |
|---|---|---|---|
| Insertion | O(n²) | O(n²) | O(1) |
| Merge | O(n log n) | O(n log n) | O(n) |
| Quick | O(n log n) | O(n²) | O(log n) stack |
| Heap | O(n log n) | O(n log n) | O(1) |

## How timing works

- Every algorithm gets the same data, from a fixed random seed.
- Each time is the median of 5 runs, and copying the input is not counted.
- The output is checked after every run, so a wrong sort stops the benchmark.
- Insertion sort is skipped above 20,000 elements because it is O(n²).

Times depend on the machine, so compare them only within one run.

## Credits

Built with Claude as an AI coding assistant.
