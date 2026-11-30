#!/usr/bin/env python3

import argparse
import csv
import subprocess
from pathlib import Path
from typing import Optional


IMPLEMENTATIONS = ("vector", "set", "avl", "btree")


def run_bench(
    binary: Path,
    workload: Path,
    impl: str,
    setup_count: int,
    *,
    print_answers: bool = False,
    timeout: Optional[int] = None,
) -> list[str]:
    command = [str(binary), f"--impl={impl}", f"--setup-count={setup_count}"]
    if print_answers:
        command.append("--print-answers")

    with workload.open("rb") as input_file:
        try:
            result = subprocess.run(
                command, stdin=input_file, capture_output=True, text=True,
                check=True, timeout=timeout,
            )
        except subprocess.TimeoutExpired:
            phase = "answer check" if print_answers else "timed run"
            raise ValueError(f"{impl}: {phase} exceeded {timeout} seconds") from None
    return result.stdout.splitlines()


def main() -> None:
    parser = argparse.ArgumentParser(description="Compare selected structures on one workload.")
    parser.add_argument("--binary", type=Path, required=True, help="Path to tree_bench.")
    parser.add_argument("--input", type=Path, required=True, help="File with benchmark commands.")
    parser.add_argument("--setup-count", type=int, required=True, help="Number of setup commands.")
    parser.add_argument("--repeats", type=int, default=3, help="Runs per implementation (default: 3).")
    parser.add_argument("--output", type=Path, required=True, help="New CSV file for the timings.")
    parser.add_argument("--impls", choices=IMPLEMENTATIONS, nargs="+", default=IMPLEMENTATIONS,
                        help="Implementations to run (default: all).")
    parser.add_argument("--timeout", type=int, help="Time limit per process in seconds.")
    args = parser.parse_args()

    if args.setup_count < 0:
        parser.error("--setup-count must be non-negative")
    if args.repeats < 1:
        parser.error("--repeats must be positive")
    if len(set(args.impls)) != len(args.impls):
        parser.error("--impls must not contain duplicates")
    if args.timeout is not None and args.timeout < 1:
        parser.error("--timeout must be positive")
    if args.output.exists():
        parser.error(f"output file already exists: {args.output}")

    binary = args.binary.resolve()
    reference_impl, *other_impls = args.impls
    _, *reference = run_bench(
        binary, args.input, reference_impl, args.setup_count, print_answers=True, timeout=args.timeout
    )
    for impl in other_impls:
        _, *answers = run_bench(
            binary, args.input, impl, args.setup_count, print_answers=True, timeout=args.timeout
        )
        if answers != reference:
            raise ValueError(f"{impl}: answers differ from {reference_impl}")

    rows = []
    for repeat in range(1, args.repeats + 1):
        for impl in args.impls:
            lines = run_bench(binary, args.input, impl, args.setup_count, timeout=args.timeout)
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
