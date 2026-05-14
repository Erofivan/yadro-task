#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")/.."
echo "Building..."
make >/dev/null
for f in tests/input*.txt; do
  echo "--- $f ---"
  ./sim "$f" || true
done
