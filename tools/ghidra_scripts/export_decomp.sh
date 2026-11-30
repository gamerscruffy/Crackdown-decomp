#!/bin/sh
# Export decompiled C of every function in ghidra/CrackdownX.gpr to ghidra/decomp/ (resumable, read-only).
# Usage (from Decomp/): sh tools/ghidra_scripts/export_decomp.sh [threads] [redo-list.txt]
# redo-list: hex addresses to re-export (e.g. after fixing them in Ghidra); existing files are otherwise kept.
D="$(cd "$(dirname "$0")/../.." && pwd -W 2>/dev/null || pwd)"
export GHIDRA_HEADLESS_MAXMEM="${GHIDRA_HEADLESS_MAXMEM:-8G}"
export JAVA_HOME="${JAVA_HOME:-C:/Program Files/Eclipse Adoptium/jdk-17.0.20.101-hotspot}"
"$D/tools/ghidra_12.2_PUBLIC/support/analyzeHeadless.bat" "$D/ghidra" CrackdownX \
  -process default.pe -noanalysis -readOnly \
  -scriptPath "$D/tools/ghidra_scripts" \
  -postScript ExportDecomp.java "$D/ghidra/decomp" "${1:-8}" 60 ${2:+"$2"} < /dev/null > "$D/ghidra/export_decomp.log" 2>&1
