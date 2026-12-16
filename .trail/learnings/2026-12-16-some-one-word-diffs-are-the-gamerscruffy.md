---
title: "Some one-word diffs are the comparer forgetting an address register, not a code difference"
author: Gamerscruffy
date: 2026-12-16
branch: main
cost: { minutes: 3, tokens: 70858 }
id: l-e92a0699
scope: repo
status: active
src: agent
touches:
  - tools/pediff.py
  - HANDOFF.md
  - src/shared/ai/DangerousObjectManager/cDangerousObjectManager.cpp
---

## Decided
Do not rewrite source for these; they are identical apart from relocation. The comparer is project tooling and is never edited without the user's say-so, so they stay functional.
## Watch out
A float or vector instruction whose float register number equals a tracked GPR (fmul f11 vs r11, lfs f11) clears that GPR's "holds a lis" state, so the following addi reads as a difference. 52 functions were affected, mostly XAUDIO resamplers.
In the code: tools/pediff.py compare(), the lis_regs discard on identical words. work/fpfalse.py lists affected functions without touching tools (writes FALSEDIFF lines to stderr).
