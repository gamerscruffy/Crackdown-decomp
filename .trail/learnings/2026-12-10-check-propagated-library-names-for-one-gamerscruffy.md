---
title: "Check propagated library names for one symbol on two addresses, and keep global delete for classes without a destructor"
author: Gamerscruffy
date: 2026-12-10
branch: main
cost: { minutes: 9, tokens: 33503 }
id: l-6323da58
scope: repo
status: active
src: agent
touches:
  - HANDOFF.md
  - functions.csv
  - tools/libapply.py
  - README.md
  - src/xui/XuiClassRegister.cpp
  - tools/libmatch.py
  - tools/libprop.py
  - tools/objdiff_map.txt
  - src/shared/fundamental/Memory.h
---

## Decided
After naming functions by following relocations, treat one decorated symbol landing on several addresses as a mistake and revert those names. Header inlines such as the XUI message wrappers are the exception, because each translation unit really has its own copy.

In the code: `tools/libapply.py` now drops these; the tracker stores names without signatures, so repeated plain names from overloads are fine.

## Tried and ruled out
- Giving the XUI element base class its own operator delete that builds a memory block and deallocates it: the destroy body shared by classes without a destructor went from 1 differing word to 11. It did not fix the other destroy functions either.

## Watch out
- Dropping duplicates only inside the byte matcher is not enough; the relocation pass votes separately.

In the code: `XuiDelete` and `CXuiElementAlloc` in `src/xui/XuiClassRegister.cpp`, retail 826DBE58.
