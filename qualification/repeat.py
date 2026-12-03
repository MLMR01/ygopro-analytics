"""Measure separate native processes. This script is a test runner."""
import csv
import hashlib
from pathlib import Path
import resource
import subprocess
import tempfile
import time

with Path("qualification/results/replays.csv").open("w") as output:
    rows = csv.writer(output, lineterminator="\n")
    rows.writerow(["iteration", "record_ms", "replay_ms", "trace_sha256", "child_peak_kib_to_date"])
    baseline = None
    for iteration in range(100):
        with tempfile.TemporaryDirectory(dir="build") as tmp:
            files = []
            elapsed = []
            for mode in ("record", "replay"):
                paths = [Path(tmp, mode + ext) for ext in (".trace", ".responses", ".compat")]
                start = time.perf_counter()
                subprocess.run(["build/duel-fixture", "build/inputs/cards.cdb", "build/inputs/scripts",
                                *paths, *([files[1]] if files else [])], check=True, stdout=subprocess.DEVNULL)
                elapsed.append((time.perf_counter() - start) * 1000)
                if files and any(a.read_bytes() != b.read_bytes() for a, b in zip(files, paths)):
                    raise ValueError("replay divergence")
                files = paths
            digest = hashlib.sha256(files[0].read_bytes()).hexdigest()
            if baseline and baseline != digest:
                raise ValueError("record divergence")
            baseline = digest
            rows.writerow([iteration, *elapsed, digest, resource.getrusage(resource.RUSAGE_CHILDREN).ru_maxrss])
