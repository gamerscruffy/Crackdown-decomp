---
title: "Script method exposures can be generated from the Ghidra C, and full-build match totals vary between runs"
author: Gamerscruffy
date: 2026-12-08
branch: main
cost: { minutes: 16, tokens: 169237 }
id: l-5bdc02aa
scope: repo
status: active
src: agent
touches:
  - work/genexpose.py
  - HANDOFF.md
  - src/shared/script/ScriptMethodExposures.cpp
---

## Decided
Script method exposure functions (vtable +4 of a script type registration, strings from cFunctorFactory.h) are mechanical: a generator turns the Ghidra C into stand-in targets plus push_back calls, and 30 of 31 matched first time. The cFunctorFactory.h line number picks the overload; lines without a modelled helper go through CreateMethodAt<LINE, C>, since only the line and the 8-byte member pointer reach the bytes.
A member pointer with a non-zero this adjustor (e.g. 0x18 for cGameBase's RetUniqueID) needs a stand-in whose method lives in a second base at that offset, taken with an explicit static_cast to the derived member-pointer type.

## Watch out
Two script names bound to one folded stub (e.g. 82299000) may be a member in one exposure and a static in another; give the second one a distinct C++ member name.
Two consecutive full builds with identical sources gave different matched sets: one run DIFFed 14 matched functions (functor factories, FunMalloc, cFile), the next DIFFed 9 others (Lua API, cThreadManager dtor). `--fn` on one of them matched. Don't chase a "regression" from a single --all run; rebuild before bisecting.

In the code: work/genexpose.py (gitignored helper), src/shared/script/ScriptMethodExposures.cpp (CreateMethodAt), work/build_s119.log vs work/build_s119b.log.
