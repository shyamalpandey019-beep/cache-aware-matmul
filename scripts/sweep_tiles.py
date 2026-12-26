#!/usr/bin/env python3
"""Run comparable three-trial kernel timings; invoke after `make matmul_avx2`."""
import json
import re
import subprocess
from pathlib import Path

root = Path(__file__).resolve().parents[1]
variants = [("reordered", 128), ("avx2", 128)] + [
    (variant, tile)
    for variant in ("blocked", "blocked-avx2")
    for tile in (16, 32, 64, 128)
]
results = []
for variant, tile in variants:
    command = [str(root / "matmul_avx2"), "2048", "3", str(tile), variant]
    output = subprocess.check_output(command, text=True)
    match = re.search(r"median=([\d.]+) ms, checksum=([-\d.]+)", output)
    if not match:
        raise RuntimeError(f"Unable to read timing: {output}")
    row = dict(variant=variant, tile=tile,
               median_ms=float(match[1]), checksum=float(match[2]))
    print(row, flush=True)
    results.append(row)

data = dict(compiler="g++ -O3 -std=c++17 -mavx2", size=2048, trials=3,
            timing="steady_clock per kernel including output clearing; sequential runs",
            results=results)
destination = root / "results" / "native-sweep-2048.json"
destination.write_text(json.dumps(data, indent=2) + "\n")
print(f"Saved {destination}")
