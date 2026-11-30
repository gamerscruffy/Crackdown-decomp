---
title: XEX import thunks need flow overrides or the decompiler emits halt_baddata; the prototype map must take strings from read-only sections and propagate calls onl…
author: Gamerscruffy
date: 2026-11-30
branch: main
cost: { minutes: 23, tokens: 129023 }
id: l-1071c016
scope: repo
status: active
src: agent
touches:
  - HANDOFF.md
  - functions.csv
  - src/shared/fundamental/cRandGen.h
  - src/shared/fundamental/cRandManager.cpp
  - src/shared/fundamental/cRandManager.h
  - tools/ghidra_scripts/CreatePdataFunctions.java
  - tools/ghidra_scripts/ImportStats.java
  - tools/ghidra_scripts/import_retail.sh
  - tools/ghidra_xenon/gen_vmx128.py
  - tools/ghidra_xenon/install.py
---

## Decided
- Import thunks at the end of .text (raw words 0x01LLOOOO, 0x02LLOOOO, mtctr r11, bctr) are made Ghidra thunk functions of external functions `libLL::__imp_LL_OOOO`. Unconditional `b` tail branches into them get FlowOverride CALL_RETURN, and the caller body is fixed up. This cut the halt_baddata functions from 317 to 265.
- protomap matches a retail function to a prototype one only when its masked hash is unique in both builds. Call-graph propagation runs only from pairs whose masked bodies are identical.
## Tried and ruled out
- Only creating 16-byte functions at the thunks: the callers still flow into the raw import words ("Unable to resolve constructor").
- Making the thunks external thunks without flow overrides: no change.
- Reading hint strings from .data, or keeping stale lis registers across bl: this gave bogus names (e.g. a wrong operator new match).
## Watch out
- The remaining 265 are most likely conditional tail branches (bc into a thunk). They need a different fix, e.g. patching the thunk words into a fake `lis/lwz` sequence in Ghidra memory.
- trail is scoped with `trail build --only-dir src --only-dir orig`. ghidra/decomp has 37k files and must never be indexed.
In the code: tools/ghidra_scripts/MarkImportThunks.java, tools/protomap.py, tools/ghidra_scripts/ExportDecomp.java
