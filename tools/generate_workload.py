#!/usr/bin/env python3

import argparse
from array import array
from pathlib import Path
from random import Random
from typing import TextIO


def write_insert_commands(output: TextIO, size: int, order: str, seed: int = 42) -> None:
    if order == "ascending":
        keys = range(1, size + 1)
    elif order == "descending":
        keys = range(size, 0, -1)
    else:
        keys = array("I", range(1, size + 1))
        Random(seed).shuffle(keys)

    for key in keys:
        output.write(f"k {key}\n")


def write_query_commands(output: TextIO, size: int, count: int,
                         query_type: str, seed: int = 42) -> None:
    random = Random(seed)
    for _ in range(count):
        kind = random.choice(("q", "m", "n")) if query_type == "mixed" else query_type
        if kind == "q":
            left = random.randint(0, size)
            right = random.randint(left + 1, size + 1)
            output.write(f"q {left} {right}\n")
        elif kind == "m":
            index = random.randint(1, size)
            output.write(f"m {index}\n")
        else:
            key = random.randint(0, size + 1)
            output.write(f"n {key}\n")


def main() -> None:
    parser = argparse.ArgumentParser(
        description="Generate unique integer inserts followed by queries."
    )
    parser.add_argument("--size", type=int, default=10_000,
                        help="Number of keys, from 1 to 10000000 (default: 10000).")
    parser.add_argument("--order", choices=("ascending", "descending", "random"),
                        default="ascending", help="Insertion order (default: ascending).")
    parser.add_argument("--seed", type=int, default=42,
                        help="Seed for random insertion order and queries (default: 42).")
    parser.add_argument("--queries", type=int, default=0,
                        help="Number of queries, from 0 to 10000000 (default: 0).")
    parser.add_argument("--query-type", choices=("q", "m", "n", "mixed"),
                        default="mixed", help="Query kind (default: mixed).")
    parser.add_argument("--output", type=Path, required=True,
                        help="Output file path; the file must not already exist.")
    args = parser.parse_args()

    if not 1 <= args.size <= 10_000_000:
        parser.error("--size must be between 1 and 10000000")
    if not 0 <= args.queries <= 10_000_000:
        parser.error("--queries must be between 0 and 10000000")
    if args.output.exists():
        parser.error(f"output file already exists: {args.output}")

    with args.output.open("x", encoding="utf-8") as output:
        write_insert_commands(output, args.size, args.order, args.seed)
        write_query_commands(output, args.size, args.queries, args.query_type, args.seed)

    print(f"Wrote {args.size} insert commands and {args.queries} queries to {args.output}")


if __name__ == "__main__":
    main()
