---
title: "Shared-constant externs must be declared as arrays so byte stores keep retail's load order"
author: Gamerscruffy
date: 2026-12-01
branch: main
cost: { minutes: 28, tokens: 150274 }
id: l-9904d4f6
scope: repo
status: active
src: agent
touches:
  - src/shared/fundamental/cClass.cpp
  - src/shared/fundamental/cHashTable.h
---

## Decided
Retail code that reloads a word of the shared constant block (0,1,2,100,0.f,...) after a byte store needs the
extern declared as an array (`extern int g_nZero[];`, read as `g_nZero[0]`). An array is an addressable object,
so the compiler assumes the preceding unsigned-char store may alias it and keeps the load after the store, as
retail does. A plain `extern int` (even `volatile`) lets our LTCG hoist the load above the store.

## Tried and ruled out
`extern int g_nZero;` and `extern volatile int g_nZero;`: both hoist the load. `#pragma inline_depth(1..4)`
around a function has no effect on LTCG inlining (tried to keep std::map _Inc out of line in OutputClassList).

## Watch out
Retail keeps std::map const_iterator::_Inc out of line when the map's erase(first,last) (from ~map) is a second
caller; our LTCG still inlines it into cClass::OutputClassList. Same whole-program inlining gap as cLog::AddNewLog.

In the code: src/shared/fundamental/cClass.cpp (g_nZero, retail 82C3E3F0); cExplosionEffect.cpp has its own copy
at 82C3E364 that may need the same change.
