#!/usr/bin/env python3

import argparse
import csv
import subprocess
import sys
from pathlib import Path
from tempfile import TemporaryDirectory


ROOT = Path(__file__).resolve().parent.parent
FIELDS = ("size", "range_width", "seed", "queries", "impl", "repeat", "setup_ns", "ops_ns")


def run_case(
    args: argparse.Namespace, size: int, width: int, seed: int
) -> list[dict[str, str]]:
    with TemporaryDirectory(prefix="tree-bench-") as directory:
        workload = Path(directory) / "workload.txt"
        timings = Path(directory) / "timings.csv"

        subprocess.run(
            [
                sys.executable,
                str(ROOT / "tools/generate_workload.py"),
                "--size", str(size),
                "--order", "random",
                "--queries", str(args.queries),
                "--query-type", "q",
                "--range-width", str(width),
                "--seed", str(seed),
                "--output", str(workload),
            ],
            stdout=subprocess.DEVNULL,
            check=True,
        )
        subprocess.run(
            [
                sys.executable,
                str(ROOT / "bench/run_bench.py"),
                "--binary", str(args.binary),
                "--input", str(workload),
                "--setup-count", str(size),
                "--repeats", str(args.repeats),
                "--output", str(timings),
            ],
            check=True,
        )

        with timings.open(encoding="utf-8", newline="") as file:
            return [
                {
                    "size": str(size),
                    "range_width": str(width),
                    "seed": str(seed),
                    "queries": str(args.queries),
                    **row,
                }
                for row in csv.DictReader(file)
            ]


def main() -> None:
    parser = argparse.ArgumentParser(
        description="Compare narrow and wide q queries on dense keys inserted in random order."
    )
    parser.add_argument("--binary", type=Path, required=True, help="Path to tree_bench.")
    parser.add_argument("--output", type=Path, required=True, help="New CSV file for the suite.")
    parser.add_argument("--sizes", type=int, nargs="+", default=(1000, 10000, 100000),
                        help="Initial set sizes (default: 1000 10000 100000).")
    parser.add_argument("--seeds", type=int, nargs="+", default=(1,), help="Seeds (default: 1).")
    parser.add_argument("--queries", type=int, default=1000,
                        help="Queries per case (default: 1000).")
    parser.add_argument("--repeats", type=int, default=3,
                        help="Runs per implementation and case (default: 3).")
    args = parser.parse_args()

    if any(not 22 <= size <= 10_000_000 for size in args.sizes):
        parser.error("--sizes must be between 22 and 10000000 so both widths fit and differ")
    if len(set(args.sizes)) != len(args.sizes) or len(set(args.seeds)) != len(args.seeds):
        parser.error("--sizes and --seeds must not contain duplicates")
    if not 1 <= args.queries <= 10_000_000:
        parser.error("--queries must be between 1 and 10000000")
    if args.repeats < 1:
        parser.error("--repeats must be positive")
    if args.output.exists():
        parser.error(f"output file already exists: {args.output}")

    rows = []
    for size in args.sizes:
        for width in (10, size // 2):
            for seed in args.seeds:
                print(f"size={size} range_width={width} seed={seed}", flush=True)
                rows.extend(run_case(args, size, width, seed))

    with args.output.open("x", encoding="utf-8", newline="") as file:
        writer = csv.DictWriter(file, fieldnames=FIELDS)
        writer.writeheader()
        writer.writerows(rows)

    print(f"Wrote {len(rows)} measurements to {args.output}")


if __name__ == "__main__":
    try:
        main()
    except (OSError, ValueError, subprocess.CalledProcessError) as error:
        raise SystemExit(str(error)) from None
