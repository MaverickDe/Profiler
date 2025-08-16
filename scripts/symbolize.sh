#!/usr/bin/env bash
set -euo pipefail
BIN="$1"      # path to the binary that produced profile.raw
RAW="$2"      # path to profile.raw

# pick symbolizer
A2L="llvm-addr2line"
case "$BIN" in
  *.exe|*build/win/*) A2L="x86_64-w64-mingw32-addr2line" ;;
esac

echo "function,total_ns,calls,addr"
tail -n +2 "$RAW" | while IFS=, read -r addr ns calls; do
  hex="${addr#0x}"
  # -f print function, -e exe path, -p pretty
  name="$($A2L -f -e "$BIN" "0x$hex" 2>/dev/null | head -n1)"
  [ -z "$name" ] && name="??"
  echo "$name,$ns,$calls,$addr"
done