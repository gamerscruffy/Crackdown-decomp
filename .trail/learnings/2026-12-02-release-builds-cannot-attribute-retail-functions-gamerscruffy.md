---
title: Release builds cannot attribute retail functions to AI navigation classes; only Test and Final hash matches count
author: Gamerscruffy
date: 2026-12-02
branch: main
cost: { minutes: 4, tokens: 26524 }
id: l-384a1b95
scope: repo
status: active
src: agent
touches:
  - HANDOFF.md
  - tools/pdata_funcs.py
---

## Tried and ruled out
- Bridging retail to source files through 2007 Release or 2006 Release path xrefs: those builds are un-inlined, so protomap's byte-hash matching gives no retail mapping for the AI logical graph, node and edge classes.
- Test07 path xrefs mapped through protomap give the full list of attributable todo functions; the top results are all the XDK shader compiler, which has no names.

## Decided
- Next module candidate is the one game file in that list that has Burn PDB names: cNonGameBase.

## Watch out
In the code: scripts in the scratchpad joined xref.py output with work/test07_funcs.csv (from tools/pdata_funcs.py on CW_RW4_Test.pe) and the test07 column of work/protomap.csv. xref.py needs its path arguments chunked (~60) on Windows.
