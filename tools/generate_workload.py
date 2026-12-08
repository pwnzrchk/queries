#!/usr/bin/env python3

import argparse
from array import array
from pathlib import Path
from random import Random
from typing import TextIO


def key_at_rank(rank: int, distribution: str) -> int:
    if distribution == "uniform":
        return 1 + 10 * (rank - 1)
    if distribution == "clustered":
        cluster, position = divmod(rank - 1, 10)
        return 1 + 100 * cluster + position
    return rank


def write_insert_commands(
    output: TextIO,
    key_count: int,
    excluded: set[int],
    order: str,
    seed: int,
    distribution: str,
) -> None:
    ranks = range(key_count, 0, -1) if order == "descending" else range(1, key_count + 1)
    if excluded:
        ranks = (rank for rank in ranks if rank not in excluded)
    if order == "random":
        ranks = array("I", ranks)
        Random(seed).shuffle(ranks)

    for rank in ranks:
        output.write(f"k {key_at_rank(rank, distribution)}\n")


def write_query(
    output: TextIO,
    size: int,
    key_count: int,
    key_limit: int,
    args: argparse.Namespace,
    rng: Random,
) -> None:
    kind = rng.choice(("q", "m", "n")) if args.query_type == "mixed" else args.query_type
    if kind == "q":
        if args.range_keys is not None:
            left_rank = rng.randint(0, key_count - args.range_keys)
            left = key_at_rank(left_rank, args.distribution) if left_rank else 0
            right = key_at_rank(left_rank + args.range_keys, args.distribution)
        elif args.range_width is None:
            left = rng.randint(0, key_limit)
            right = rng.randint(left + 1, key_limit + 1)
        else:
            left = rng.randint(0, key_limit - args.range_width)
            right = left + args.range_width
        output.write(f"q {left} {right}\n")
    elif kind == "m":
        index = rng.randint(1, size)
        output.write(f"m {index}\n")
    else:
        key = rng.randint(0, key_limit + 1)
        output.write(f"n {key}\n")


def write_workload(
    output: TextIO, args: argparse.Namespace, key_count: int, key_limit: int
) -> None:
    rng = Random(args.seed)
    extra_ranks = rng.sample(range(1, key_count + 1), args.extra_inserts) if args.extra_inserts else []
    write_insert_commands(
        output, key_count, set(extra_ranks), args.order, args.seed, args.distribution
    )

    size = args.size
    queries_left = args.queries
    while extra_ranks or queries_left:
        inserts_left = len(extra_ranks)
        if inserts_left and rng.randrange(inserts_left + queries_left) < inserts_left:
            output.write(f"k {key_at_rank(extra_ranks.pop(), args.distribution)}\n")
            size += 1
        else:
            write_query(output, size, key_count, key_limit, args, rng)
            queries_left -= 1


def main() -> None:
    parser = argparse.ArgumentParser(
        description="Generate unique initial inserts followed by a batch of queries and optional inserts."
    )
    parser.add_argument("--size", type=int, default=10_000,
                        help="Number of initial keys, from 1 to 10000000 (default: 10000).")
    parser.add_argument("--order", choices=("ascending", "descending", "random"),
                        default="ascending", help="Insertion order (default: ascending).")
    parser.add_argument(
        "--distribution",
        choices=("dense", "uniform", "clustered"),
        default="dense",
        help="Key layout: consecutive, spaced by 10, or groups of 10 spaced by 100 (default: dense).",
    )
    parser.add_argument("--seed", type=int, default=42,
                        help="Seed for random insertion order and queries (default: 42).")
    parser.add_argument("--extra-inserts", type=int, default=0,
                        help="Number of inserts to mix with the queries (default: 0).")
    parser.add_argument("--queries", type=int, default=0,
                        help="Number of queries, from 0 to 10000000 (default: 0).")
    parser.add_argument("--query-type", choices=("q", "m", "n", "mixed"),
                        default="mixed", help="Query kind (default: mixed).")
    ranges = parser.add_mutually_exclusive_group()
    ranges.add_argument("--range-width", type=int,
                        help="Fixed numeric width of q intervals (default: random).")
    ranges.add_argument("--range-keys", type=int,
                        help="Number of key positions per q interval, including future inserts.")
    parser.add_argument("--output", type=Path, required=True,
                        help="Output file path; the file must not already exist.")
    args = parser.parse_args()

    if not 1 <= args.size <= 10_000_000:
        parser.error("--size must be between 1 and 10000000")
    if args.extra_inserts < 0:
        parser.error("--extra-inserts must be non-negative")
    total_inserts = args.size + args.extra_inserts
    key_limit = key_at_rank(total_inserts, args.distribution)
    if key_limit >= 2**31 - 1:
        parser.error("the largest generated key must be at most 2147483646")
    if not 0 <= args.queries <= 10_000_000:
        parser.error("--queries must be between 0 and 10000000")
    if args.range_width is not None and not 1 <= args.range_width <= key_limit:
        parser.error(f"--range-width must be between 1 and {key_limit}")
    if args.range_keys is not None and not 1 <= args.range_keys <= total_inserts:
        parser.error(f"--range-keys must be between 1 and {total_inserts}")
    if args.output.exists():
        parser.error(f"output file already exists: {args.output}")

    with args.output.open("x", encoding="utf-8") as output:
        write_workload(output, args, total_inserts, key_limit)

    print(f"Wrote {total_inserts} insert commands and {args.queries} queries to {args.output}")


if __name__ == "__main__":
    main()
