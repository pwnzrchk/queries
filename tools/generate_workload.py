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


def main() -> None:
    parser = argparse.ArgumentParser(
        description="Generate unique integer insert commands."
    )
    parser.add_argument("--size", type=int, default=10_000,
                        help="Number of keys, from 1 to 10000000 (default: 10000).")
    parser.add_argument("--order", choices=("ascending", "descending", "random"),
                        default="ascending", help="Insertion order (default: ascending).")
    parser.add_argument("--seed", type=int, default=42,
                        help="Seed for random insertion order (default: 42).")
    parser.add_argument("--output", type=Path, required=True,
                        help="Output file path; the file must not already exist.")
    args = parser.parse_args()

    if not 1 <= args.size <= 10_000_000:
        parser.error("--size must be between 1 and 10000000")
    if args.output.exists():
        parser.error(f"output file already exists: {args.output}")

    with args.output.open("x", encoding="utf-8") as output:
        write_insert_commands(output, args.size, args.order, args.seed)

    print(f"Wrote {args.size} insert commands to {args.output}")


if __name__ == "__main__":
    main()
