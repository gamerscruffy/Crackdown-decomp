---
title: "Hand-decompiling small functions: match compare signedness and return types to the retail C types"
author: Gamerscruffy
date: 2026-12-02
branch: main
cost: { minutes: 55, tokens: 206491 }
id: l-29d6a016
scope: repo
status: active
src: agent
touches:
  - HANDOFF.md
  - README.md
  - functions.csv
  - src/shared/core/HandSmall10.cpp
  - src/shared/core/HandSmall9.cpp
  - src/shared/core/HandSmall8.cpp
  - src/shared/core/HandSmall7.cpp
  - src/shared/core/HandSmall5.cpp
  - src/shared/core/HandSmall6.cpp
  - src/shared/core/ChainedRegistryUnlink.cpp
---

## Decided
Small todo functions are hand-written from Ghidra C plus the asm; about 75% match on the first or second try when the C types follow what the asm shows.

## Tried and ruled out
- The linear symbolic decompiler is exhausted for branch-free code: only ~60 more functions came out. More needs if-block support.
- Wrapping `if (p) Free(p)` in an inline helper, or writing `!(p == 0)`, does not turn retail's `cmplwi cr0` into ours (we emit cr6). Unresolved.

## Watch out
- Signedness follows the C type: use unsigned or pointer types for cmplwi, int for cmpwi.
- Bool-like returns: a one-byte flag loaded as `unsigned char` avoids extsb/clrlwi; `int` return gives the bare cntlzw/extrwi form.
- Reload fields after calls; do not hoist into a local, or the register pattern changes.
- Ghidra drops hidden arguments: r3 is this, and r4 is often the loaded value. Check the asm when only a few words differ.
- An embedded interface at offset N is called with p+N as this.
- A 4-byte size gap is often trailing nop padding and cannot be fixed.
- Ghidra's function bounds can be wrong (Forward8274CAC0 and 8261BA48 were really 80+ bytes): revert those to todo.

In the code: src/shared/core/HandSmall*.cpp, work/reg.py marks rows functional.
