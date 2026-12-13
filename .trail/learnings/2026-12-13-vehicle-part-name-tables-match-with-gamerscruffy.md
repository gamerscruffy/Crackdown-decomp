---
title: Vehicle part-name tables match with a separate string type so the stock cleanup gets inlined
author: Gamerscruffy
date: 2026-12-13
branch: main
cost: { minutes: 16, tokens: 215832 }
id: l-d948cdce
scope: repo
status: active
src: agent
touches:
  - work/scandd.py
  - work/strnames.py
  - work/pn/plan.py
  - work/pn/apply.py
  - src/shared/physics/vehiclepartnames.h
  - HANDOFF.md
  - src/shared/core/PartNameStatics.cpp
  - src/shared/fundamental/cString.h
  - tools/build.py
  - tools/pediff.py
---

## Decided
Retail's loops inline the string's cleanup, but our cString has an out-of-line one. The tables use a separate instantiation (cPartName, different allocator tag) whose string-literal constructors are declared only.
In the code: src/shared/physics/vehiclepartnames.h; 98 TUs include it (45 includers are provisional, real ones unknown).
## Tried and ruled out
Hand-written init functions with struct, traits, placement-new or loop variants: always 1 word off. Inline constructor: inlines assign and grows the code.
## Watch out
Initialisers and atexit destructors count only when listed in the diff map as ??__E / ??__F lines.
