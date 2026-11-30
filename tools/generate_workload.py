#!/usr/bin/env python3

import argparse
from array import array
from pathlib import Path
from random import Random
from typing import Optional, TextIO


def write_insert_commands(
    output: TextIO, key_limit: int, excluded: set[int], order: str, seed: int
) -> None:
    keys = range(key_limit, 0, -1) if order == "descending" else range(1, key_limit + 1)
    if excluded:
        keys = (key for key in keys if key not in excluded)
    if order == "random":
        keys = array("I", keys)
        Random(seed).shuffle(keys)

    for key in keys:
        output.write(f"k {key}\n")


def write_query(
    output: TextIO,
    size: int,
    key_limit: int,
    query_type: str,
    rng: Random,
    range_width: Optional[int],
) -> None:
    kind = rng.choice(("q", "m", "n")) if query_type == "mixed" else query_type
    if kind == "q":
        if range_width is None:
            left = rng.randint(0, key_limit)
            right = rng.randint(left + 1, key_limit + 1)
        else:
            left = rng.randint(0, key_limit - range_width)
            right = left + range_width
        output.write(f"q {left} {right}\n")
    elif kind == "m":
        index = rng.randint(1, size)
        output.write(f"m {index}\n")
    else:
        key = rng.randint(0, key_limit + 1)
        output.write(f"n {key}\n")


def write_workload(output: TextIO, args: argparse.Namespace) -> None:
    rng = Random(args.seed)
    key_limit = args.size + args.extra_inserts
    extra_keys = rng.sample(range(1, key_limit + 1), args.extra_inserts) if args.extra_inserts else []
    write_insert_commands(output, key_limit, set(extra_keys), args.order, args.seed)

    size = args.size
    queries_left = args.queries
    while extra_keys or queries_left:
        inserts_left = len(extra_keys)
        if inserts_left and rng.randrange(inserts_left + queries_left) < inserts_left:
            output.write(f"k {extra_keys.pop()}\n")
            size += 1
        else:
            write_query(output, size, key_limit, args.query_type, rng, args.range_width)
            queries_left -= 1


def main() -> None:
    parser = argparse.ArgumentParser(
        description="Generate unique initial inserts followed by a batch of queries and optional inserts."
    )
    parser.add_argument("--size", type=int, default=10_000,
                        help="Number of initial keys, from 1 to 10000000 (default: 10000).")
    parser.add_argument("--order", choices=("ascending", "descending", "random"),
                        default="ascending", help="Insertion order (default: ascending).")
    parser.add_argument("--seed", type=int, default=42,
                        help="Seed for random insertion order and queries (default: 42).")
    parser.add_argument("--extra-inserts", type=int, default=0,
                        help="Number of inserts to mix with the queries (default: 0).")
    parser.add_argument("--queries", type=int, default=0,
                        help="Number of queries, from 0 to 10000000 (default: 0).")
    parser.add_argument("--query-type", choices=("q", "m", "n", "mixed"),
                        default="mixed", help="Query kind (default: mixed).")
    parser.add_argument("--range-width", type=int,
                        help="Fixed width of q intervals (default: random).")
    parser.add_argument("--output", type=Path, required=True,
                        help="Output file path; the file must not already exist.")
    args = parser.parse_args()

    if not 1 <= args.size <= 10_000_000:
        parser.error("--size must be between 1 and 10000000")
    if args.extra_inserts < 0:
        parser.error("--extra-inserts must be non-negative")
    total_inserts = args.size + args.extra_inserts
    if total_inserts >= 2**31 - 1:
        parser.error("--size plus --extra-inserts must be at most 2147483646")
    if not 0 <= args.queries <= 10_000_000:
        parser.error("--queries must be between 0 and 10000000")
    if args.range_width is not None and not 1 <= args.range_width <= total_inserts:
        parser.error(f"--range-width must be between 1 and {total_inserts}")
    if args.output.exists():
        parser.error(f"output file already exists: {args.output}")

    with args.output.open("x", encoding="utf-8") as output:
        write_workload(output, args)

    print(f"Wrote {total_inserts} insert commands and {args.queries} queries to {args.output}")


if __name__ == "__main__":
    main()
