---
title: Name STL and library callees by pairing call sites of matched functions
author: Gamerscruffy
date: 2026-12-01
branch: main
cost: { minutes: 16, tokens: 196139 }
id: l-bb548d0a
scope: repo
status: active
src: agent
touches:
  - src/shared/fundamental/Interpolators.h
  - src/shared/fundamental/Interpolators.cpp
  - tools/objdiff_map.txt
  - functions.csv
---

## Decided
Retail's statically linked STL instantiations, XDK/CRT functions and COMDAT helpers have no names, but every
matched function of ours calls them at the same offsets. Pairing those `bl` targets names the retail callee
with our symbol, and the build then compares it for free: 169 -> 270 matched in one pass, with no hand work.

## Watch out
Pairing calls by order in non-matched callers ("loose") gives wrong pairs often (inlining differences shift
the call list); only keep a loose pair if the build then reports MATCH, revert the rest. Retail folds
identical COMDATs (e.g. two map allocators share 82711D00), so a retail address claimed by two of our
symbols is skipped.

In the code: tools/callpairs.py [--apply] [--loose]; results land in tools/objdiff_map.txt and functions.csv.
