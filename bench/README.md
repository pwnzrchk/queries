# Benchmarks

The suite compares a sorted vector, the `std::set` wrapper, an AVL tree and a B-tree
at six sizes from 10,000 to 3 million initial keys. On each plot, the left panel
shows the cost per initial insertion and the right panel shows the cost per
query or mixed operation. Lines show the median of three runs, and shaded bands
show the interquartile range. Both axes are logarithmic.

## Workloads

- **Insertion order.** Insert in ascending, descending or random order, then run
  10,000 range queries spanning 10 key positions.
- **Reads.** After random insertion, run 10,000 queries of one kind. Wide ranges
  span half the initial set.
- **Mixed.** After random insertion, run 10,000 operations with 1%, 10% or 50%
  inserts and a mix of `n`, `m` and `q` queries. A range spans 10 positions in the
  final key set, so it can contain fewer than 10 keys at the time of the query.

Dense keys are consecutive. Uniform keys are spaced by 10. Clustered keys come
in groups of 10 consecutive keys, with cluster starts spaced by 100. Insertion
order and range widths are defined by rank across all three layouts.

Above 100,000 keys, the suite includes the vector only for ascending insertion
and `std::set` only for narrow-range reads. Both trees run at every size.

## Plots and raw measurements

| Workload | Dense | Uniform | Clustered |
| --- | --- | --- | --- |
| Ascending insertion + narrow range | [PNG](results/dense/q-ascending-narrow-dense.png) | [PNG](results/uniform/q-ascending-narrow-uniform.png) | [PNG](results/clustered/q-ascending-narrow-clustered.png) |
| Descending insertion + narrow range | [PNG](results/dense/q-descending-narrow-dense.png) | [PNG](results/uniform/q-descending-narrow-uniform.png) | [PNG](results/clustered/q-descending-narrow-clustered.png) |
| Random insertion + narrow range | [PNG](results/dense/q-random-narrow-dense.png) | [PNG](results/uniform/q-random-narrow-uniform.png) | [PNG](results/clustered/q-random-narrow-clustered.png) |
| Count below a key | [PNG](results/dense/n-random-dense.png) | [PNG](results/uniform/n-random-uniform.png) | [PNG](results/clustered/n-random-clustered.png) |
| Find the *i*-th key | [PNG](results/dense/m-random-dense.png) | [PNG](results/uniform/m-random-uniform.png) | [PNG](results/clustered/m-random-clustered.png) |
| Count in a wide range | [PNG](results/dense/q-random-wide-dense.png) | [PNG](results/uniform/q-random-wide-uniform.png) | [PNG](results/clustered/q-random-wide-clustered.png) |
| Mixed, 1% inserts | [PNG](results/dense/mixed-random-01-dense.png) | [PNG](results/uniform/mixed-random-01-uniform.png) | [PNG](results/clustered/mixed-random-01-clustered.png) |
| Mixed, 10% inserts | [PNG](results/dense/mixed-random-10-dense.png) | [PNG](results/uniform/mixed-random-10-uniform.png) | [PNG](results/clustered/mixed-random-10-clustered.png) |
| Mixed, 50% inserts | [PNG](results/dense/mixed-random-50-dense.png) | [PNG](results/uniform/mixed-random-50-uniform.png) | [PNG](results/clustered/mixed-random-50-clustered.png) |

Raw CSV files contain 1,440 timings.

- **dense** · [order](results/dense/order.csv) · [reads](results/dense/reads.csv) · [mixed](results/dense/mixed.csv)
- **uniform** · [order](results/uniform/order.csv) · [reads](results/uniform/reads.csv) · [mixed](results/uniform/mixed.csv)
- **clustered** · [order](results/clustered/order.csv) · [reads](results/clustered/reads.csv) · [mixed](results/clustered/mixed.csv)

## Complexity and measured cost

The table shows worst-case time complexity for a set of size `n`.

| Method | Sorted vector | `std::set` wrapper | AVL tree | B-tree (32 keys/node max) |
| --- | ---: | ---: | ---: | ---: |
| `insert(x)` | O(n) | O(log n) | O(log n) | O(log n) |
| `count_less_than_elem(x)` | O(log n) | O(n)  | O(log n) | O(log n) |
| `min_i(i)` (1-based) | O(1) | O(n) | O(log n)  | O(log n) |
| `distance(l, r)` | O(log n) | O(n) | O(log n) | O(log n) |

- **Insertion order.** The sorted vector benefits most from ascending input
  because each new key goes at the end. Random insertions shift part of the
  vector, while descending insertions shift every existing key.
- **Rank and range queries.** The vector finds the *i*-th key by indexing
  directly. The `std::set` wrapper walks to the requested position or through
  the matching keys. The AVL tree and B-tree use subtree sizes to skip keys and
  count a range with two rank lookups. At the largest size, the B-tree had the
  lower median on wide ranges in every layout.
- **Mixed workloads.** At 100,000 keys, the vector led when inserts made up 1%
  of the workload. As inserts became more frequent, shifting keys raised the
  vector's cost per operation. The B-tree led at both higher insert shares in
  all three layouts, and its median changed less as the share of inserts rose.
- **Key layouts.** The wide-range and mixed-workload rankings above held for
  consecutive, evenly spaced, and clustered keys. Measurements were collected
  in several sessions, so the repeated rankings are more informative than
  small differences in absolute times between layouts.

### Selected timings

Each value is the median of three timed runs, one per seed.

**Sorted vector build** · 100,000 dense keys

| Insertion order | Time (ns per insertion) |
| --- | ---: |
| Ascending | 11.5 |
| Random | 1,331 |
| Descending | 2,643 |

**`std::set` range count** · 100,000 dense keys inserted in random order

| Keys in the range | Time (ns per query) |
| ---: | ---: |
| 10 | 422 |
| 50,000 | 855,907 |

**Wide-range count after random insertion** · 3 million initial keys, 1.5 million keys per range

| Key layout | B-tree (ns per query) | AVL tree (ns per query) |
| --- | ---: | ---: |
| `dense` | 486 | 1,241 |
| `uniform` | 805 | 2,474 |
| `clustered` | 487 | 1,427 |

**Mixed workload** · 100,000 dense initial keys inserted in random order, time in ns per operation

| Share of inserts | Sorted vector | B-tree | AVL tree |
| ---: | ---: | ---: | ---: |
| 1% | **88** | 97 | 193 |
| 10% | 321 | **101** | 193 |
| 50% | 1,408 | **117** | 240 |

## Reproduce

Use a [Release build of `tree_app`](../README.md#build-and-run), Python 3.9+ and Matplotlib.
The measurements used GCC 15.2.0 on Linux with an Intel Core i5-12500H.
The benchmark was pinned to logical CPU 2.

Run from the repository root with a fresh output directory.

```sh
(
  set -e
  output=bench/results/reproduced
  for distribution in dense uniform clustered; do
    directory="$output/$distribution"
    mkdir -p "$directory"
    for group in order reads mixed; do
      taskset -c 2 python3 -B bench/run_suite.py \
        --binary build/tree_app --distribution "$distribution" --groups "$group" \
        --sizes 10000 100000 500000 1000000 2000000 3000000 \
        --queries 10000 --operations 10000 --seeds 1 2 3 --repeats 1 \
        --vector-shift-limit 100000 --set-scan-limit 100000 --timeout 600 \
        --output "$directory/$group.csv"
      python3 -B bench/plot.py --input "$directory/$group.csv" --output-dir "$directory"
    done
  done
)
```

For each seed, the runner checks that the selected structures give the same
answers and records one timed run per structure. The series was collected across
multiple sessions on the same machine. The spread across seeds includes both
input variation and runtime noise. Timing includes command
dispatch and answer collection. Parsing and printing happen outside the timer.
