---
title: "Reading retail diffs of small functions: signedness, dropped args and float width explain most near-misses"
author: Gamerscruffy
date: 2026-12-02
branch: main
cost: { minutes: 22, tokens: 200472 }
id: l-5cd96793
scope: repo
status: active
src: agent
touches:
  - functions.csv
  - src/shared/core/HandSmall16.cpp
  - src/shared/core/HandSmall17.cpp
  - src/shared/core/HandSmall18.cpp
  - src/shared/core/HandSmall19.cpp
  - src/shared/core/HandSmallNoGL.cpp
---

## Decided
- When pediff shows 1 differing word of cmpwi vs cmplwi (2F.. vs 2B..), the value is unsigned/pointer: Ghidra shows `ulonglong` plus `& 0xffffffff` for those. Declare the param unsigned.
- When retail loads the tested value straight into r3/r4 and compares it, Ghidra dropped a callee arg: pass the value to the call (ResetHandle04, GuardedCall837F8).
- Float width: Ghidra's `(double)` around lfs/fmuls code is noise; use float params, locals and `f` literals (GetDegrees2A0 matched).
- Base-adjusted this (`subi r31,r3,0x10` then +4/+8): write `char* o = p - 0x10` and use o+N.
## Tried and ruled out
- cr0 compares (`cmplwi r11,0; bne` where we emit cr6): -O2, /GL-, `!x`, pointer types, nested ifs, `>= 0` vs `-1 <` do not change it. Only XDK/CRT library functions in the matched corpus use cr0, so it is probably a different compiler/lib build. Leave functional (HandSmallNoGL.cpp holds these).
## Watch out
- Files written with the Write tool are CRLF; multi-line python replace must normalise \r\n first.
- Check new function names against src before a full build (a duplicate name costs a whole link).
In the code: src/shared/core/HandSmall16..19.cpp, HandSmallNoGL.cpp.
