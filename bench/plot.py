#!/usr/bin/env python3

import argparse
import csv
from collections import defaultdict
from pathlib import Path
from statistics import median, quantiles
from typing import NamedTuple

import matplotlib

matplotlib.use("Agg")
import matplotlib.pyplot as plt
from matplotlib.axes import Axes
from matplotlib.ticker import NullLocator


STYLES = {
    "vector": ("Sorted vector", "#0072B2", "o"),
    "set": ("std::set", "#D55E00", "s"),
    "avl": ("AVL", "#009E73", "^"),
    "btree": ("B-tree", "#7A5195", "D"),
}
REQUIRED_FIELDS = {"size", "range_width", "queries", "impl", "setup_ns", "ops_ns"}
Samples = dict[tuple[str, str, int], list[float]]


class Scenario(NamedTuple):
    filename: str
    title: str
    unit: str = "query"


def describe_scenario(
    order: str, kind: str, size: int, width: int, queries: int, inserts: int
) -> Scenario:
    if order not in ("ascending", "descending", "random"):
        raise ValueError(f"Unexpected insertion order: {order}")
    setup = f"{order.capitalize()} inserts"
    if kind == "mixed" and inserts > 0 and width == 10:
        percent, remainder = divmod(inserts * 100, queries + inserts)
        if remainder:
            raise ValueError("Mixed workload requires an integer insert percentage")
        return Scenario(f"mixed-{order}-{percent:02d}.png",
                        f"{setup} followed by mixed operations ({percent}% inserts)",
                        "operation")
    if inserts != 0:
        raise ValueError("Unexpected additional insertions")
    if kind == "n" and width == 0:
        return Scenario(f"n-{order}.png", f"{setup} followed by count-less queries (n)")
    if kind == "m" and width == 0:
        return Scenario(f"m-{order}.png", f"{setup} followed by i-th key queries (m)")
    if kind == "q":
        if width == 10:
            return Scenario(f"q-{order}-narrow.png", f"{setup} followed by q queries (10 key positions)")
        if width == size // 2:
            return Scenario(f"q-{order}-wide.png", f"{setup} followed by q queries (N / 2 key positions)")
    raise ValueError(f"Unexpected query type or range width: {kind}, {width}")


def read_samples(path: Path) -> dict[Scenario, Samples]:
    scenarios = {}
    with path.open(encoding="utf-8", newline="") as file:
        reader = csv.DictReader(file)
        missing = REQUIRED_FIELDS - set(reader.fieldnames or ())
        if missing:
            raise ValueError(f"Missing CSV columns: {', '.join(sorted(missing))}")

        for line, row in enumerate(reader, start=2):
            try:
                size = int(row["size"])
                width = int(row["range_width"] or 0)
                queries = int(row["queries"])
                inserts = int(row.get("extra_inserts", 0))
                setup_ns = int(row["setup_ns"])
                ops_ns = int(row["ops_ns"])
            except (TypeError, ValueError):
                raise ValueError(f"Invalid measurement on CSV line {line}") from None
            if size <= 0 or queries <= 0 or setup_ns <= 0 or ops_ns <= 0 or inserts < 0:
                raise ValueError(f"Invalid counts or times on CSV line {line}")
            impl = row["impl"]
            if impl not in STYLES:
                raise ValueError(f"Unknown implementation on CSV line {line}: {impl}")
            try:
                scenario = describe_scenario(row.get("order", "random"), row.get("query_type", "q"),
                                             size, width, queries, inserts)
            except ValueError as error:
                raise ValueError(f"CSV line {line}: {error}") from None
            distribution = row.get("distribution")
            if distribution is not None:
                if distribution not in ("dense", "uniform", "clustered"):
                    raise ValueError(f"CSV line {line}: Unexpected distribution: {distribution}")
                scenario = Scenario(
                    f"{scenario.filename.removesuffix('.png')}-{distribution}.png",
                    f"{scenario.title} | {distribution} keys",
                    scenario.unit,
                )
            samples = scenarios.setdefault(scenario, defaultdict(list))
            samples["setup", impl, size].append(setup_ns / size)
            samples["operations", impl, size].append(ops_ns / (queries + inserts))

    if not scenarios:
        raise ValueError("No measurements found")
    return scenarios


def size_label(size: int) -> str:
    if size >= 1_000_000:
        return f"{size / 1_000_000:g}M"
    if size >= 1_000:
        return f"{size / 1_000:g}k"
    return str(size)


def draw_series(axis: Axes, samples: Samples, phase: str) -> None:
    sizes = sorted({size for kind, _, size in samples if kind == phase})
    for impl, (label, color, marker) in STYLES.items():
        measured_sizes = [size for size in sizes if (phase, impl, size) in samples]
        if not measured_sizes:
            continue

        runs = [samples[phase, impl, size] for size in measured_sizes]
        centers = [median(run) for run in runs]
        quartiles = [
            quantiles(run, n=4, method="inclusive") if len(run) > 1 else run * 3
            for run in runs
        ]
        axis.fill_between(
            measured_sizes,
            [q[0] for q in quartiles],
            [q[2] for q in quartiles],
            color=color,
            alpha=0.16,
            linewidth=0,
        )
        axis.plot(measured_sizes, centers, label=label, color=color, marker=marker)

    axis.set_xscale("log")
    axis.set_yscale("log")
    label_options = (
        {"rotation": 45, "ha": "right", "rotation_mode": "anchor", "fontsize": 9}
        if len(sizes) > 5 else {}
    )
    axis.set_xticks(sizes, [size_label(size) for size in sizes], **label_options)
    axis.xaxis.set_minor_locator(NullLocator())
    axis.set_xlabel("Set size (keys)")
    axis.grid(axis="both", color="#DDE2E8", linewidth=0.7)
    axis.set_axisbelow(True)


def plot_scenario(output: Path, scenario: Scenario, samples: Samples) -> None:
    figure, axes = plt.subplots(1, 2, figsize=(11, 4.6), sharex=True)
    tails = "Mixed operations" if scenario.unit == "operation" else "Queries"
    for axis, phase, title, unit in zip(
        axes, ("setup", "operations"), ("Build", tails), ("insertion", scenario.unit)
    ):
        draw_series(axis, samples, phase)
        axis.set_title(title)
        axis.set_ylabel(f"Time (ns per {unit})")

    figure.suptitle(scenario.title)
    handles, labels = axes[0].get_legend_handles_labels()
    figure.legend(handles, labels, loc="upper center", bbox_to_anchor=(0.5, 0.91),
                  ncol=len(labels), frameon=False)
    figure.tight_layout(rect=(0, 0, 1, 0.84))
    figure.savefig(output / scenario.filename, dpi=180)
    plt.close(figure)


def main() -> None:
    parser = argparse.ArgumentParser(description="Plot setup and query times for each workload.")
    parser.add_argument("--input", type=Path, required=True, help="CSV from run_suite.py.")
    parser.add_argument("--output-dir", type=Path, required=True, help="Directory for the PNG files.")
    args = parser.parse_args()

    scenarios = read_samples(args.input)
    args.output_dir.mkdir(parents=True, exist_ok=True)
    for scenario, samples in scenarios.items():
        plot_scenario(args.output_dir, scenario, samples)


if __name__ == "__main__":
    try:
        main()
    except (OSError, ValueError) as error:
        raise SystemExit(str(error)) from None
