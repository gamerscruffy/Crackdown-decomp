#!/bin/sh
# Re-import retail default.pe into ghidra/CrackdownX.gpr with the Xenon (VMX128) language + full analysis.
# Prereq: python -I tools/ghidra_xenon/install.py   Usage (from Decomp/): sh tools/ghidra_scripts/import_retail.sh
D="$(cd "$(dirname "$0")/../.." && pwd -W 2>/dev/null || pwd)"
export GHIDRA_HEADLESS_MAXMEM="${GHIDRA_HEADLESS_MAXMEM:-8G}"  # 2G default runs out of heap in PowerPCAddressAnalyzer
export JAVA_HOME="${JAVA_HOME:-C:/Program Files/Eclipse Adoptium/jdk-17.0.20.101-hotspot}"
"$D/tools/ghidra_12.2_PUBLIC/support/analyzeHeadless.bat" "$D/ghidra" CrackdownX \
  -import "$D/orig/default.pe" -loader BinaryLoader -loader-baseAddr 0x82000000 \
  -processor "PowerPC:BE:64:Xenon" -cspec default \
  -scriptPath "$D/tools/ghidra_scripts" \
  -preScript CreatePdataFunctions.java "$D/functions.csv" "$D/ghidra/import_failures.txt" \
  -preScript MarkImportThunks.java \
  -postScript ImportStats.java -max-cpu 8 < /dev/null > "$D/ghidra/importX.log" 2>&1
