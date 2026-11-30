---
title: "Ghidra needs a custom Xenon language, and Xenon's unaligned vector loads collide with Book-E opcodes"
author: Gamerscruffy
date: 2026-11-30
branch: main
cost: { minutes: 19, tokens: 380616 }
id: l-5a95ad3b
scope: repo
status: active
src: agent
touches:
  - tools/ghidra_xenon/gen_vmx128.py
  - tools/ghidra_scripts/CreatePdataFunctions.java
  - tools/ghidra_scripts/ImportStats.java
  - tools/pdb_types.py
  - tools/ghidra_xenon/install.py
  - tools/xref.py
  - src/shared/fundamental/cRandGen.h
  - src/shared/fundamental/cRandManager.h
  - src/shared/fundamental/cRandManager.cpp
---

## Decided
- Stock Ghidra PowerPC (A2ALT) does not decode VMX128 or the Xenon lvlx/lvrx/stvlx/stvrx family. We generate the SLEIGH for them from the `powerpc` Rust crate (the decoder objdiff uses for Xbox 360), not by hand.
- lvlxl/lvrxl reuse the Book-E stvepxl/stvepx encodings (op31 xo775/807), so including the stock ISA file gives duplicate constructors. install.py derives a copy of the ISA with those two commented out instead of editing Ghidra's file.
- Headless analysis of retail needs an 8G heap: the 2G default dies with OutOfMemoryError in PowerPCAddressAnalyzer and saves nothing.
## Watch out
- launch.bat waits on "Press any key" if stdin is open; always run Ghidra's sleigh/analyzeHeadless with stdin from /dev/null.
- Functions missing from .pdata are leaf routines with no mflr prologue, so don't search the gaps for a prologue.
In the code: tools/ghidra_xenon/gen_vmx128.py, tools/ghidra_xenon/install.py, tools/ghidra_scripts/import_retail.sh, tools/ghidra_scripts/CreatePdataFunctions.java
