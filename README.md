# Tree — rank and range queries

This C++23 project compares four ways to maintain an ordered set of integers as new keys arrive.
Sorted vector gives direct access to the *i*-th key, but inserting in the middle shifts elements.
`std::set` keeps insertions logarithmic, but finding the *i*-th key takes an iterator walk.
AVL-tree and B-tree store subtree sizes so they can skip whole subtrees when answering queries.

## Commands

All four implementations accept the same input. Whitespace separates commands and arguments.

| Command | Operation |
| --- | --- |
| `k x` | Insert key `x`. Repeated keys are ignored. |
| `n x` | Count keys strictly less than `x` key. |
| `m i` | Return the *i*-th smallest key, counting from 1. An invalid index gives `ERROR` in the printed answers. |
| `q l r` | Count keys in `(l, r]`. An empty range or l >= r gives 0. |

## Build and run

From the repository root, build the benchmark with CMake 3.20+ and a C++23 compiler. Select `vector`, `set`, `avl` or `btree` with `--impl`.

```sh
cmake -S bench -B build-bench -DCMAKE_BUILD_TYPE=Release
cmake --build build-bench
echo 'k 4 k 9 m 2 n 9 q 4 9' | ./build-bench/tree_bench --impl=btree --setup-count=2 --print-answers
```

The first output line gives the time in nanoseconds for the two initial inserts and for the remaining commands. The next three lines contain the answers `9`, `1`, and `1`.

Run the structure and parser tests with GoogleTest and CTest.

```sh
cmake -S . -B build-tests -DBUILD_TREE_APP=OFF -DBUILD_TESTING=ON
cmake --build build-tests
ctest --test-dir build-tests --output-on-failure
```

## Benchmarks

The suite measures how insertion order, range width and the share of inserts affect performance from 10,000 to 3 million initial keys.
At 100,000 keys, the sorted vector led with 1% inserts (91 ns/operation), and the B-tree led with 10% inserts (110 ns/operation). [Complexity, measurements and plots](bench/README.md)

## Project layout

| Path | Contents |
| --- | --- |
| [`include/`](include/) | Structure interfaces, AVL and B-tree implementations, and command execution |
| [`src/`](src/) | Input parser and implementations of the sorted vector and set wrapper |
| [`tests/`](tests/) | GoogleTest cases for all four structures and the parser |
| [`tools/`](tools/) | Generator for reproducible command streams |
| [`bench/`](bench/) | Benchmark executable, experiment scripts, raw timings and plots |
