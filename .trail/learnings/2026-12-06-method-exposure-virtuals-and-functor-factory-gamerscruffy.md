---
title: Method-exposure virtuals and functor factory shapes
author: Gamerscruffy
date: 2026-12-06
branch: main
cost: { minutes: 30, tokens: 304058 }
id: l-bdd475a2
scope: repo
status: active
src: agent
touches:
  - HANDOFF.md
  - README.md
  - docs/BLOCKED.md
  - functions.csv
  - src/shared/ai/AIUtil.cpp
  - src/shared/ai/AIUtil.h
  - src/shared/ai/ProximityCheck/cProximityCheck.cpp
  - src/shared/ai/ProximityCheck/cProximityCheck.h
  - src/shared/ai/ProximityCheck/cProximityCheckManager.cpp
  - src/shared/ai/ProximityCheck/cProximityCheckManager.h
---

## Decided
Method-exposure virtual (vtable+4): allocs 0x10 sScriptMethod (vtbl, name, 8-byte mfp), appends to std::list at table+0xC. 3-int functor factory stores m_nA=r4 at +4, self=r3 at +8, m_nB=r5 at +0xC; MATCH when written as struct + new((eMemType)0x37,...).
## Tried and ruled out
821655E8 stays 148/160: retail keeps pTable in r30 and zero in r31; 3 variants no help. Named-self factories (82178BA8 etc.) store name before vtable; 2 struct variants no help.
