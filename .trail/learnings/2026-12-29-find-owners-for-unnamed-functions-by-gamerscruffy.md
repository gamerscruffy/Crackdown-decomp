---
title: Find owners for unnamed functions by the class on both sides of them
author: Gamerscruffy
date: 2026-12-29
branch: main
cost: { minutes: 1, tokens: 890 }
id: l-e022bf88
scope: repo
status: active
src: agent
touches:
  - functions.csv
---

## Decided
A todo function whose nearest named neighbours on both sides belong to one class is a good candidate for that class, because the linker keeps a source file's functions together.

## Tried and ruled out
The neighbour alone is not proof: some such functions turn out to be Havok library code (listener notify loops, array teardown, error-report switches). Check callers before writing.

## Watch out
The vtable lookup helper can print exception-table rows (address neighbours), not a real vtable.

In the code: `functions.csv` supplies the neighbours; `work/s232_sand.py` writes `work/s232_sand.txt`. In `work/vtref.py` output, flag words like 40008E06 mean .pdata.
