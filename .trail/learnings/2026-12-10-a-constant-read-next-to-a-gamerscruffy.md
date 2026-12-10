---
title: A constant read next to a member store needs a non-const source or the compiler loads it first
author: Gamerscruffy
date: 2026-12-10
branch: main
cost: { minutes: 10, tokens: 137539 }
id: l-31a18413
scope: repo
status: active
src: agent
touches:
  - HANDOFF.md
  - src/shared/ai/cCharacterEntityIF.h
  - src/shared/ai/cCharacterEntityIF.cpp
  - tools/pediff.py
  - README.md
---

## Decided
Read the shared zero constant as an offset from the Lua int default global (not a const struct) in code that also writes a member first.
In the code: cCharacterEntityIF::SetMovementType (g_nLuaIntDefault + 0x10).
## Tried and ruled out
Declaring the constant block extern const: the load is scheduled above the member store, 5 words differ.
Initialising the second speed from the constant again: no change; it is copied from the first.
