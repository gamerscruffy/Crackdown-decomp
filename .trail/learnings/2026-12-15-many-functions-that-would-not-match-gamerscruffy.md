---
title: Many functions that would not match were simply built for size; sweeping one setting over every file finds them in one build
author: Gamerscruffy
date: 2026-12-15
branch: main
cost: { minutes: 60, tokens: 194374 }
id: l-721ce0b5
scope: repo
status: active
src: agent
touches:
  - work/nearfiles.py
  - work/attrib.py
  - work/applyprag.py
  - work/scan_near.py
  - src/shared/vfx/cSkidMarks.cpp
  - work/mutate.py
  - src/shared/ai/targeting/cAiTargetObjectInfo.cpp
  - HANDOFF.md
---

## Decided
- Apply a compiler pragma to all source files at once, build once, and keep it only on functions that newly match. The size-optimisation setting alone gained over 200 matches, mostly deleting destructors and pooled factories.
- Smaller wins came from turning off inlining on single functions.

## Tried and ruled out
- Sweeping floating-point model settings and no-optimisation settings: nothing gained.
- Flipping int/char/short signedness and small rewrites across every near miss at once: nothing matched, so do not repeat it.

## Watch out
- A pragma line shifts __LINE__ and breaks asserts or allocations; put it on an existing comment line.
- Functions much closer under a setting but not matching are worth a look: they often need one more source fix.

In the code: #pragma optimize("s", on) / optimize("", on); work/sweep.py, work/attrib.py, work/applyprag.py, work/improve.py, work/mutate.py (work/ is local).
