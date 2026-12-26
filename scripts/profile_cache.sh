#!/usr/bin/env bash
set -euo pipefail

if ! command -v perf >/dev/null 2>&1; then
  echo 'perf is not installed. Install linux-perf and retry on a Linux host with hardware counter access.' >&2
  exit 1
fi

size="${1:-512}"
tile="${2:-32}"
make matmul_avx2
for variant in naive reordered blocked avx2; do
  echo "===== ${variant} (${size} x ${size}, tile ${tile}) ====="
  perf stat -e cache-references,cache-misses -- ./matmul_avx2 "$size" 1 "$tile" "$variant"
done
