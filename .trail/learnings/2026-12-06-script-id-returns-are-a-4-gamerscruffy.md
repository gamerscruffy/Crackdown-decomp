---
title: Script ID returns are a 4-byte class returned through a hidden pointer
author: Gamerscruffy
date: 2026-12-06
branch: main
cost: { minutes: 12, tokens: 209945 }
id: l-e7c7cf3c
scope: repo
status: active
src: agent
touches:
  - src/shared/ai/AIUtil.h
  - src/shared/ai/AIUtil.cpp
  - src/shared/ai/ProximityCheck/cProximityCheck.h
  - src/shared/ai/ProximityCheck/cProximityCheck.cpp
  - src/shared/fundamental/cSafeDeletablePointer.h
  - src/shared/ai/ProximityCheck/cProximityCheckManager.h
  - HANDOFF.md
---

## Decided
AddProximityCheck (821731E0) and cAiTimerManager's RetTimerID (82171D70) store the ID through r3 and return r3, so retail's return type is a 4-byte class, not unsigned int. Modelled as `sScriptID` (PROVISIONAL, in ai/ProximityCheck/cProximityCheck.h); AddProximityCheck byte-matches with it.

## Watch out
cSafeDeletablePointer had no copy constructor, so vector elements holding one copied the link fields raw. It now links the copy to the target; no MATCH was lost.
