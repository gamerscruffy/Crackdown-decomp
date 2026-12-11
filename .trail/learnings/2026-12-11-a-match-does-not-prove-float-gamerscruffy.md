---
title: A MATCH does not prove float constant values are right
author: Gamerscruffy
date: 2026-12-11
branch: main
cost: { minutes: 8, tokens: 108001 }
id: l-bf477807
scope: repo
status: active
src: agent
touches:
  - src/shared/ai/cCharacterEntityIF.cpp
  - src/shared/ai/cCharacterEntityIF.h
  - src/shared/fundamental/cLinkedListItem.h
  - src/shared/character/cCharacterInterface.h
  - src/shared/gangmanager/cGangInfo.h
  - src/shared/character/cCharacterInterface.cpp
  - src/shared/ai/missionmanager/cRaceMission.cpp
  - src/shared/ai/missionmanager/cRaceMission.h
  - src/shared/character/cGameDamageProfile.cpp
---

## Decided
After a MATCH that uses a float literal or other constant-pool value, read the value at the retail address from orig/default.pe before trusting it.
## Tried and ruled out
Relying on MATCH to validate constants: a factory reported MATCH with 1.0f where retail holds 0.0f, because constant addresses are masked in the comparison.
## Watch out
In the code: cGameDamageProfile::MakeNew, retail constant 820722DC = 0.0f (1.0f sits 0x10 below at 820722CC).
