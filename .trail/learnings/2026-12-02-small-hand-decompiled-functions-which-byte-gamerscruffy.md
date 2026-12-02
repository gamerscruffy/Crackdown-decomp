---
title: "Small hand-decompiled functions: which byte-diff shapes are blockers and which fixes work"
author: Gamerscruffy
date: 2026-12-02
branch: main
cost: { minutes: 30, tokens: 194633 }
id: l-5e4b6d83
scope: repo
status: active
src: agent
touches:
  - functions.csv
  - src/shared/core/HandSmall15.cpp
  - HANDOFF.md
  - src/shared/core/HandSmall12.cpp
  - src/shared/core/HandSmall13.cpp
  - src/shared/core/HandSmall14.cpp
  - src/shared/core/HandSmall11.cpp
  - docs/REFERENCE.md
---

## Decided
- Write 20-25 functions per batch, register with reg.py, run ONE build.py --all, then fix only diffs of <=4 words. Per-function --fn builds are full LTCG links and too slow.
- When a function takes &param (arg homed to the caller frame, `std r4,0x78(r1)`), declare the param `unsigned long long` and pass &b.
- Adjacent globals loaded off one base register are one struct, not separate externs.
- A value-or-zero pointer is written `v != 0 ? (T*)(v-0x20) : 0` with unsigned v, which gives retail's cmplwi-before-subi order.
- Callees taking a float must be declared `float`, since (float) vs (double) changes the frsp.

## Tried and ruled out
- `if (alloc==0) return 0; return Ctor(m)` and real `new`: retail uses cmplwi cr0 plus a shared epilogue, ours cr6 and a duplicate epilogue. Not fixable by source rewording.
- volatile/stack-temp tricks for a bool passed via stack temp (addi rX,r1,N / lbz).
- Values kept in r4-r12 across a call (LTCG volatile-register knowledge): leave as functional.

## Watch out
- Diff column order in build.py --diff: left is ours, right is retail.
- Do not git add -A; the user's own edits to .claude/CLAUDE.md, docs/REFERENCE.md and tools/xdk_fake_vs2005.ps1 are not ours to commit.
In the code: src/shared/core/HandSmall11..15.cpp, work/dump.py, work/reg.py.
