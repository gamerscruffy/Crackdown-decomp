---
title: "Match retail against the April 2007 build, with function bounds from .pdata and the Burn PDB used only for types"
author: Gamerscruffy
date: 2026-11-30
branch: main
cost: { minutes: 1, tokens: 6392 }
id: l-eb95e451
scope: repo
status: active
src: agent
touches:
  - ".gitattributes"
  - HANDOFF.md
  - functions.csv
  - tools/collect_source_paths.py
  - tools/ghidra_scripts/CreatePdataFunctions.java
  - tools/pdata_funcs.py
---

## Decided
- Function boundaries come from the retail PE's .pdata (8-byte big-endian Xenon entries), not from a disassembler's guesses. That gives exact starts and lengths for 27,476 functions, so the tracker and Ghidra agree.
- Primary matching reference: the Apr 2007 internal build 01.24.04.3000, same XDK 2.0.4802. Its Final config shares 21,583 of 27,476 retail functions byte-for-byte once relocatable immediates are masked. The Mar 2006 Final shares only 7,144.
- Use the 2007 Release config (120k functions, little inlining) for names and for functions that are inlined in retail. Use its spew logs for original `file.cpp(line)` sites.
- The Burn (cut CD2-based) PDB is for types, class layouts, signatures and source layout only. There is no Burn binary, so its code can't be diffed.
- Byte matching requires the XDK 2.0.4802 Xenon compiler (linker 8.0). Newer compilers won't match.
## Watch out
- Retail has almost no RTTI (6 std classes), so names must come from strings, the prototypes and the PDB.
- The 2007 build is post-launch (it ships DLC data). About 21% of its functions differ from retail, so diff every function.
- The 2007 Test config links non-LTCG D3D9/XUIRUN, while retail links D3D9LTCG/XUIRUNL. Its library code won't match retail.
- Stock Ghidra 12.2 doesn't decode VMX128. The retail import created 27,316 functions, 160 failed, and there were about 9.4k body-overlap errors (some at unaligned addresses like 0x822DBB86). Don't trust Ghidra bodies there.
- Original bugs are kept unchanged and tagged `// ORIGINAL BUG:`.
## In the code:
- `tools/pdata_funcs.py` -> `functions.csv`; `tools/collect_source_paths.py` -> `source_paths.txt` (gitignored)
- `tools/ghidra_scripts/CreatePdataFunctions.java`; import: raw binary, base 0x82000000, `PowerPC:BE:64:A2ALT-32addr`
- Masked comparison: opcodes 16/18 keep opcode+AA/LK only; D-form loads/stores/addi/lis keep the upper 16 bits.
