#!/usr/bin/env python3

import argparse
import csv
import subprocess
from pathlib import Path


IMPLEMENTATIONS = ("vector", "set", "avl", "btree")


def run_bench(
    binary: Path,
    workload: Path,
    impl: str,
    setup_count: int,
    *,
    print_answers: bool = False,
) -> list[str]:
    command = [str(binary), f"--impl={impl}", f"--setup-count={setup_count}"]
    if print_answers:
        command.append("--print-answers")

    with workload.open("rb") as input_file:
        result = subprocess.run(
            command, stdin=input_file, capture_output=True, text=True, check=True
        )
    return result.stdout.splitlines()


def main() -> None:
    parser = argparse.ArgumentParser(description="Compare all four structures on one workload.")
    parser.add_argument("--binary", type=Path, required=True, help="Path to tree_bench.")
    parser.add_argument("--input", type=Path, required=True, help="File with benchmark commands.")
    parser.add_argument("--setup-count", type=int, required=True, help="Number of setup commands.")
    parser.add_argument("--repeats", type=int, default=3, help="Runs per implementation (default: 3).")
    parser.add_argument("--output", type=Path, required=True, help="New CSV file for the timings.")
    args = parser.parse_args()

    if args.setup_count < 0:
        parser.error("--setup-count must be non-negative")
    if args.repeats < 1:
        parser.error("--repeats must be positive")
    if args.output.exists():
        parser.error(f"output file already exists: {args.output}")

    binary = args.binary.resolve()
    reference_impl = IMPLEMENTATIONS[0]
    _, *reference = run_bench(
        binary, args.input, reference_impl, args.setup_count, print_answers=True
    )
    for impl in IMPLEMENTATIONS[1:]:
        _, *answers = run_bench(
            binary, args.input, impl, args.setup_count, print_answers=True
        )
        if answers != reference:
            raise ValueError(f"{impl}: answers differ from {reference_impl}")

    rows = []
    for repeat in range(1, args.repeats + 1):
        for impl in IMPLEMENTATIONS:
            lines = run_bench(binary, args.input, impl, args.setup_count)
            try:
                timing, = lines
                setup_ns, ops_ns = map(int, timing.split(","))
            except ValueError:
                raise ValueError(f"{impl}: expected one setup_ns,ops_ns line") from None
            if setup_ns < 0 or ops_ns < 0:
                raise ValueError(f"{impl}: timings must be non-negative")
            rows.append((impl, repeat, setup_ns, ops_ns))

    with args.output.open("x", encoding="utf-8", newline="") as output:
        writer = csv.writer(output)
        writer.writerow(("impl", "repeat", "setup_ns", "ops_ns"))
        writer.writerows(rows)


if __name__ == "__main__":
    try:
        main()
    except subprocess.CalledProcessError as error:
        raise SystemExit(error.stderr.strip() or str(error)) from None
    except (OSError, ValueError) as error:
        raise SystemExit(str(error)) from None
