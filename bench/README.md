# Benchmarks

The suite compares a sorted vector, `std::set`, an AVL tree and a B-tree on
10,000 to 3 million initial keys. Each plot shows build time per key on the left
and time per operation on the right. Lines show medians across six runs. Shaded
bands cover the middle 50% of runs. Both axes are logarithmic.

[Raw measurements (960 runs)](results/measurements.csv)

## Workloads

| Group | Command stream | Plots |
| --- | --- | --- |
| Insertion order | Insert consecutive keys in three orders, then run the same 1,000 range queries of width 10. | [Ascending](results/q-ascending-narrow.png) · [Descending](results/q-descending-narrow.png) · [Random](results/q-random-narrow.png) |
| Reads | After random insertion, run 1,000 queries of one kind. Wide ranges cover half the set. | [Count below a key](results/n-random.png) · [Find the i-th key](results/m-random.png) · [Count in a wide range](results/q-random-wide.png) |
| Mixed | After random insertion, run 1,000 operations mixing new keys with `n`, `m` and `q` queries. Ranges have width 10. | [1% inserts](results/mixed-random-01.png) · [10% inserts](results/mixed-random-10.png) · [50% inserts](results/mixed-random-50.png) |

Above 100,000 keys, the suite includes the vector only for ascending insertion
and `std::set` only for the narrow-range workload. Both trees run at every size.

## Complexity and measured cost

Each cell gives the time bound and median **ns per operation** at 100,000
randomly inserted keys. Insert timings come from the build phase of the
narrow-range workload. Each read method was timed in its own batch.

| Method | Sorted vector | `std::set` wrapper | AVL tree | B-tree (32 keys/node max.) |
| --- | ---: | ---: | ---: | ---: |
| `insert(x)` | O(N) · 1,333 | O(log N) · 126 | O(log N) · 260 | O(log N) · 120 |
| `count_less_than_elem(x)` | O(log N) · 76 | O(log N + p) · 880,627 | O(log N) · 115 | O(log N) · 69 |
| `min_i(i)` (1-based) | O(1) · 7 | O(i) · 869,141 | O(log N) · 152 | O(log N) · 78 |
| `query(l, r)` (10 / 50,000 matches) | O(log N) · 102 / 146 | O(log N + k) · 404 / 859,870 | O(log N) · 233 / 254 | O(log N) · 129 / 136 |

- **Vector.** Ascending inserts append after a binary search (11 ns/key). Random inserts shift half the keys on average (1,333 ns/key), and descending inserts shift them all (2,641 ns/key). Finding the *i*-th key takes one indexed read.
- **Set.** Counting walks the `p` keys below `x` or the `k` keys in `(l, r]`. Widening the range from 10 to 50,000 matches raised the time from 404 ns to 0.86 ms. Finding the *i*-th key also walks from the start.
- **AVL and B-tree.** Subtree sizes let both trees count a range with two rank lookups. At 3 million keys, a wide-range query took 564 ns on the B-tree and 1,182 ns on the AVL tree.
- **Mixed workload.** At 100,000 keys, the vector led at 1% inserts (91 vs. 102 ns/op). The B-tree led at 10% (110 vs. 308 ns/op). The reference study saw the same shift with ranges covering 1% of keys. [Reference measurements](https://github.com/andreyphm/rank-queries-research/blob/07ee1194607ca7ceaea5fadd2c964f114ba1934f/bench/README.md#mixed-insertions-and-queries)

## Reproduce

Use a [Release build of `tree_bench`](../README.md#build-and-run), Python 3.9+ and Matplotlib.
Run from the repository root with a fresh output directory.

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

For each seed, the runner checks that all selected structures give the same answers,
then records two runs. Timing includes command dispatch and answer collection.
Parsing and printing happen outside the timer. Timed-out processes add no CSV row.

The recorded runs used an Intel Core i5-12500H pinned to logical CPU 2,
Ubuntu 26.04.1 LTS (Linux 7.0.0-44-generic), GCC 15.2.0 with
`-O3 -DNDEBUG`, and Python 3.14.4.
