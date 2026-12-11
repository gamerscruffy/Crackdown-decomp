---
title: "The attribute loop's extra zero register is unexplained, so don't retry the iterator shapes"
author: Gamerscruffy
date: 2026-12-11
branch: main
cost: { minutes: 26, tokens: 213416 }
id: l-380f4040
scope: repo
status: active
src: agent
touches:
  - src/shared/rws/attributes.h
---

## Decided
Leave attribute handlers `functional` when the only difference is the loop test. Retail hoists a zero into a register and tests the next-offset by subtracting it; ours compares directly, 8 bytes shorter.

## Tried and ruled out
Nested chunk iterator (the CD2 shape), reference/template/subtraction forms of IsFinished, a for loop, and comparing against an empty packet object (makes it larger). All left the same output or worse, because the compiler folds the zero away.

## Watch out
Header edits do reach the object: a deliberately wrong test changed the output, so identical results are real.

In the code: RWS::CAttributeCursor::IsFinished in src/shared/rws/attributes.h.
