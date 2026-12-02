---
title: A 64-bit load in retail means the callee takes a long long
author: Gamerscruffy
date: 2026-12-02
branch: main
cost: { minutes: 1, tokens: 1186 }
id: l-78d9e2d9
scope: repo
status: active
src: agent
touches:
  - work/note.txt
  - src/shared/core/HandSmall22.cpp
---

## Decided
When retail does a 64-bit load at a negative offset where Ghidra shows a plain 32-bit read, declare the callee parameter as long long and load with *(long long*)(p - 8). This matched CopyAdjust8 and CopyAdjust8B.

## Tried and ruled out
For a one-word cmpwi vs cmplwi diff on a not-equal-zero test, casting the loaded field to unsigned* and then void* did not change the compare (CallVirt58OnChild still differs by one word).

## Watch out
The register order of the entry moves (SetFloat4AfterInit, CallCallback8) is not fixed by reordering C statements.

In the code: src/shared/core/HandSmall22.cpp, HandSmall23.cpp.
