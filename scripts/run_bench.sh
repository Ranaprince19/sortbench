#!/usr/bin/env bash
# Runs every algorithm on every size and input pattern, and saves a CSV.
# Usage: scripts/run_bench.sh [size ...]     (default: 1000 10000 100000 1000000)
set -euo pipefail

cd "$(dirname "$0")/.."      # always run from the project root
make --silent all

sizes=("$@")
if [ ${#sizes[@]} -eq 0 ]; then
    sizes=(1000 10000 100000 1000000)
fi
max_insertion=20000          # insertion sort is O(n^2), so skip it on big inputs
out=results/results.csv

mkdir -p results
echo "algorithm,pattern,size,median_ms" > "$out"

for size in "${sizes[@]}"; do
    for pattern in random sorted reversed; do
        for algo in insertion merge quick heap std; do
            if [ "$algo" = insertion ] && [ "$size" -gt "$max_insertion" ]; then
                continue
            fi
            ./build/sortbench "$algo" "$size" "$pattern" >> "$out"
        done
    done
    echo "finished size $size"
done
echo "saved $out"
