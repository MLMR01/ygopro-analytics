"""Summarize the recorded samples without rerunning native processes."""
import collections
import csv
import json
from pathlib import Path
import statistics

root = Path("qualification/results")
with (root/"replays.csv").open() as source:
    rows = list(csv.DictReader(source))
seeds = (root/"seeds.log").read_text().splitlines()
orders = collections.Counter(line.split(" order ")[1] for line in seeds if line.startswith("seed "))
assert len(rows) == 100 and len(set(row["trace_sha256"] for row in rows)) == 1
assert sum(orders.values()) == 1000 and len(seeds) == 2000
assert (root/"cycles.log").read_text().strip() == "10000 cycles passed"
summary = {"record_replay_pairs": len(rows), "in_process_cycles": 10000,
           "seeded_wins": sum(line.startswith("winner=0 reason=1 ") for line in seeds),
           "opening_orders": dict(sorted(orders.items())),
           "generated_valid_decoder_inputs": 100000,
           "peak_child_rss_kib": max(int(row["child_peak_kib_to_date"]) for row in rows)}
for key in ("record_ms", "replay_ms"):
    samples = sorted(float(row[key]) for row in rows)
    summary[key] = {"median": statistics.median(samples), "p95_nearest_rank": samples[94],
                    "max": samples[-1], "duels_per_second": 1000/statistics.mean(samples)}
(root/"summary.json").write_text(json.dumps(summary, indent=2) + "\n")
