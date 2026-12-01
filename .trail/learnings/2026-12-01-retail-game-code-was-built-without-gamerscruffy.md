---
title: "Retail game code was built without exception handling, so the XDK build drops /EHsc"
author: Gamerscruffy
date: 2026-12-01
branch: main
cost: { minutes: 37, tokens: 237436 }
id: l-88bafb45
scope: repo
status: active
src: agent
touches:
  - tools/build.py
  - tools/pediff.py
  - functions.csv
  - tools/xdkenv.py
  - src/shared/fundamental/cThread.cpp
---

## Decided
Retail game code has no EH tables: only 86 of 27484 functions in functions.csv have has_eh=1, and all of them are in CRT/XDK code (82AB+ plus a handful of libs). With /EHsc our function-local-static accessors (RetTM, RetLogList) got an EH frame pointer that retail lacks, and STL try/catch blocks (_Tree::_Buynode) cannot be inlined. Dropping -EHsc: 53 -> 54 matches on its own (RetTM, RetLogList; it also lost cLog::Term until RetLogList was marked noinline).

## Tried and ruled out
-D_HAS_EXCEPTIONS=0 adds nothing on top of dropping -EHsc. Keeping -EHsc and adding _HAS_EXCEPTIONS=0 changed nothing.

## Watch out
build.py did not rebuild when compiler flags in xdkenv.py changed, so earlier flag experiments that compared equal may never have recompiled anything. build.py now counts xdkenv.py's mtime.

In the code: tools/xdkenv.py BASE_FLAGS, tools/build.py compile_all(), .claude/CLAUDE.md toolchain line
