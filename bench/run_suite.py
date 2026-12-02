#!/usr/bin/env python3

import argparse
import csv
import subprocess
import sys
from pathlib import Path
from tempfile import TemporaryDirectory
from typing import NamedTuple, Optional

from run_bench import IMPLEMENTATIONS


ROOT = Path(__file__).resolve().parent.parent
ORDERS = ("ascending", "descending", "random")
DISTRIBUTIONS = ("dense", "uniform", "clustered")
GROUPS = ("order", "reads", "mixed")
INSERT_PERCENTS = (1, 10, 50)
FIELDS = (
    "size", "order", "distribution", "query_type", "range_width", "seed", "queries",
    "extra_inserts",
    "impl", "repeat", "setup_ns", "ops_ns",
)


class Workload(NamedTuple):
    order: str
    query_type: str
    width: Optional[int]
    queries: int
    extra_inserts: int = 0


def workloads(args: argparse.Namespace, size: int) -> list[Workload]:
    scenarios = []
    if args.groups is None:
        widths = {"narrow": 10, "wide": size // 2}
        for order in args.orders:
            for name in args.widths:
                scenarios.append(Workload(order, "q", widths[name], args.queries))
        return scenarios

    if "order" in args.groups:
        scenarios.extend(Workload(order, "q", 10, args.queries) for order in ORDERS)
    if "reads" in args.groups:
        scenarios.extend((
            Workload("random", "n", None, args.queries),
            Workload("random", "m", None, args.queries),
            Workload("random", "q", size // 2, args.queries),
        ))
    if "mixed" in args.groups:
        for percent in INSERT_PERCENTS:
            extra = args.operations * percent // 100
            scenarios.append(Workload("random", "mixed", 10, args.operations - extra, extra))
    return scenarios


def select_implementations(
    args: argparse.Namespace, size: int, workload: Workload
) -> tuple[str, ...]:
    selected = list(IMPLEMENTATIONS)
    if (
        args.vector_shift_limit is not None
        and size > args.vector_shift_limit
        and (workload.order != "ascending" or workload.extra_inserts)
    ):
        selected.remove("vector")
    if (
        args.set_scan_limit is not None
        and size > args.set_scan_limit
        and (workload.query_type != "q" or workload.width != 10)
    ):
        selected.remove("set")
    return tuple(selected)


def run_case(
    args: argparse.Namespace, size: int, workload: Workload, seed: int
) -> list[dict[str, str]]:
    with TemporaryDirectory(prefix="tree-bench-") as directory:
        stream = Path(directory) / "workload.txt"
        timings = Path(directory) / "timings.csv"

        generate = [
            sys.executable,
            str(ROOT / "tools/generate_workload.py"),
            "--size", str(size),
            "--order", workload.order,
            "--distribution", args.distribution,
            "--queries", str(workload.queries),
            "--query-type", workload.query_type,
            "--extra-inserts", str(workload.extra_inserts),
            "--seed", str(seed),
            "--output", str(stream),
        ]
        if workload.width is not None:
            generate.extend(("--range-keys", str(workload.width)))
        subprocess.run(generate, stdout=subprocess.DEVNULL, check=True)

        command = [
            sys.executable,
            str(ROOT / "bench/run_bench.py"),
            "--binary", str(args.binary),
            "--input", str(stream),
            "--setup-count", str(size),
            "--repeats", str(args.repeats),
            "--output", str(timings),
            "--impls", *select_implementations(args, size, workload),
        ]
        if args.timeout is not None:
            command.extend(("--timeout", str(args.timeout)))
        subprocess.run(command, check=True)

        with timings.open(encoding="utf-8", newline="") as source:
            return [
                {
                    "size": str(size),
                    "order": workload.order,
                    "distribution": args.distribution,
                    "query_type": workload.query_type,
                    "range_width": "" if workload.width is None else str(workload.width),
                    "seed": str(seed),
                    "queries": str(workload.queries),
                    "extra_inserts": str(workload.extra_inserts),
                    **row,
                }
                for row in csv.DictReader(source)
            ]


def main() -> None:
    parser = argparse.ArgumentParser(description="Compare workloads across set sizes.")
    parser.add_argument("--binary", type=Path, required=True, help="Path to tree_app.")
    parser.add_argument("--output", type=Path, required=True, help="New CSV file for the suite.")
    parser.add_argument("--sizes", type=int, nargs="+", default=(1000, 10000, 100000),
                        help="Initial set sizes (default: 1000 10000 100000).")
    parser.add_argument("--seeds", type=int, nargs="+", default=(1,), help="Seeds (default: 1).")
    parser.add_argument("--distribution", choices=DISTRIBUTIONS, default="dense",
                        help="Key distribution (default: dense).")
    parser.add_argument("--queries", type=int, default=100_000,
                        help="Queries per read-only workload (default: 100000).")
    parser.add_argument("--operations", type=int, default=10_000,
                        help="Total operations per mixed workload (default: 10000).")
    parser.add_argument("--repeats", type=int, default=3,
                        help="Runs per implementation and case (default: 3).")
    parser.add_argument("--groups", choices=GROUPS, nargs="+",
                        help="Run these predefined workloads instead of the range-query options.")
    parser.add_argument("--orders", choices=ORDERS, nargs="+",
                        help="Initial orders for range queries (default: random).")
    parser.add_argument("--widths", choices=("narrow", "wide"), nargs="+",
                        help="Range-query widths in key positions: 10 or N/2 (default: both).")
    parser.add_argument("--vector-shift-limit", type=int,
                        help="Largest set for vector when insertions may shift keys.")
    parser.add_argument("--set-scan-limit", type=int,
                        help="Largest set for std::set when queries may scan many keys.")
    parser.add_argument("--timeout", type=int, help="Time limit per benchmark process in seconds.")
    args = parser.parse_args()

    if args.groups and (args.orders is not None or args.widths is not None):
        parser.error("--groups cannot be combined with --orders or --widths")
    args.orders = args.orders or ("random",)
    args.widths = args.widths or ("narrow", "wide")
    if any(not 22 <= size <= 10_000_000 for size in args.sizes):
        parser.error("--sizes must be between 22 and 10000000 so both widths fit and differ")
    for option in ("sizes", "seeds", "groups", "orders", "widths"):
        values = getattr(args, option)
        if values and len(set(values)) != len(values):
            parser.error(f"--{option} must not contain duplicates")
    if not 1 <= args.queries <= 10_000_000:
        parser.error("--queries must be between 1 and 10000000")
    if not 100 <= args.operations <= 10_000_000 or args.operations % 100:
        parser.error("--operations must be a multiple of 100 between 100 and 10000000")
    if args.repeats < 1:
        parser.error("--repeats must be positive")
    for option in ("vector_shift_limit", "set_scan_limit", "timeout"):
        value = getattr(args, option)
        if value is not None and value < 1:
            parser.error(f"--{option.replace('_', '-')} must be positive")
    if args.output.exists():
        parser.error(f"output file already exists: {args.output}")

    run_count = 0
    with args.output.open("x", encoding="utf-8", newline="") as file:
        writer = csv.DictWriter(file, fieldnames=FIELDS)
        writer.writeheader()
        for size in args.sizes:
            for workload in workloads(args, size):
                for seed in args.seeds:
                    print(f"size={size} order={workload.order} query={workload.query_type} "
                          f"distribution={args.distribution} range_keys={workload.width} "
                          f"extra_inserts={workload.extra_inserts} "
                          f"seed={seed}", flush=True)
                    rows = run_case(args, size, workload, seed)
                    writer.writerows(rows)
                    file.flush()
                    run_count += len(rows)

    print(f"Wrote {run_count} measurements to {args.output}")


if __name__ == "__main__":
    try:
        main()
    except (OSError, ValueError, subprocess.CalledProcessError) as error:
        raise SystemExit(str(error)) from None
