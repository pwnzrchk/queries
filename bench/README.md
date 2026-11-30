# Benchmarks

The suite compares four implementations at 10,000, 100,000, 500,000,
1 million, 2 million and 3 million initial keys. Each plot shows build time per
insertion on the left and time per query or mixed operation on the right.
Lines show medians and shaded bands show the interquartile range across six
runs per point. Both axes are logarithmic.

[Raw measurements (960 runs)](results/measurements.csv)

## Workloads

| Group | Command stream | Plots |
| --- | --- | --- |
| Insertion order | Consecutive keys inserted in three orders, followed by 1,000 range queries of width 10. Each size and seed uses the same queries across the three orders. | [Ascending](results/q-ascending-narrow.png) · [Descending](results/q-descending-narrow.png) · [Random](results/q-random-narrow.png) |
| Reads | Random-order insertion, followed by 1,000 queries of one kind. The wide range spans half the set. | [Count below a key](results/n-random.png) · [Find the i-th key](results/m-random.png) · [Count in a wide range](results/q-random-wide.png) |
| Mixed | Random-order construction, followed by 1,000 operations. New unique keys are inserted among a random mix of `n`, `m` and `q` queries. The `q` ranges have width 10. | [1% inserts](results/mixed-random-01.png) · [10% inserts](results/mixed-random-10.png) · [50% inserts](results/mixed-random-50.png) |

The sorted vector was measured through 100,000 keys for random and descending
construction and through 3 million for ascending construction. The
`std::set` wrapper was measured through 100,000 for the standalone reads and
mixed groups and through 3 million for narrow ranges. These limits apply to the
entire command stream, so both panels end at the same size for each
implementation.

## Results

- At 100,000 keys, the sorted vector took 11 ns per insertion in ascending
  order, 1.33 µs in random order and 2.64 µs in descending order. Its subsequent
  narrow queries took about 102 ns in all three cases.
- At 100,000 randomly inserted keys, the sorted vector answered `m` in 7 ns.
  The `std::set` wrapper took about 0.86 ms for a range of 50,000 keys and
  404 ns for a range of 10 keys.
- At 3 million randomly inserted keys, B-tree medians for `n`, `m` and wide
  `q` were 220, 364 and 564 ns. The corresponding AVL medians were 396, 524
  and 1,182 ns. These were the two implementations measured in those scenarios
  at that size.
- In the mixed group at 100,000 keys, the sorted vector was faster than the
  B-tree at 1% inserts (91 and 102 ns per operation). At 10% inserts the
  B-tree was faster (110 ns compared with 308 ns for the vector). At 3 million
  keys with 50% inserts, the measured medians were 343 ns for the B-tree and
  1,044 ns for the AVL tree.

## Reproduce

Use a Release build of `tree_bench`, Python 3.9 or newer, and Matplotlib.
Run from the repository root. Choose a fresh output directory for each run.

```sh
output=bench/results/reproduced
mkdir -p "$output"
for group in order reads mixed; do
  taskset -c 2 python3 -B bench/run_suite.py \
    --binary build-bench/tree_bench --groups "$group" \
    --sizes 10000 100000 500000 1000000 2000000 3000000 \
    --queries 1000 --operations 1000 --seeds 1 2 3 --repeats 2 \
    --vector-shift-limit 100000 --set-scan-limit 100000 --timeout 120 \
    --output "$output/$group.csv" || break
  python3 -B bench/plot.py --input "$output/$group.csv" --output-dir "$output" || break
done
```

All implementations selected for a given size, stream and seed receive the
same commands. The runner compares their answers before recording two timed
runs per seed. Parsing and printing are outside the timer. Command dispatch
and answer collection are included. The timeout covers each process and
contributes no timing row if reached.

The recorded runs used an Intel Core i5-12500H pinned to logical CPU 2,
Ubuntu 26.04.1 LTS (Linux 7.0.0-44-generic), GCC 15.2.0 with
`-O3 -DNDEBUG`, and Python 3.14.4.
