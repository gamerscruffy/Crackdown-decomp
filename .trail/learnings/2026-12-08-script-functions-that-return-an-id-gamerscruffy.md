---
title: Script functions that return an ID use the shared sScriptID; list-walk-with-strcmp lookups need the list end cached
author: Gamerscruffy
date: 2026-12-08
branch: main
cost: { minutes: 26, tokens: 166130 }
id: l-5a946ac6
scope: repo
status: active
src: agent
touches:
  - HANDOFF.md
  - README.md
  - docs/BLOCKED.md
  - functions.csv
  - src/shared/ai/ProximityCheck/cProximityCheck.cpp
  - src/shared/ai/ProximityCheck/cProximityCheck.h
  - src/shared/ai/Team/cTeamManager.cpp
  - src/shared/ai/Team/cTeamManager.h
  - src/shared/ai/Timer/cAiTimerManager.cpp
  - src/shared/ai/Timer/cAiTimerManager.h
---

## Decided
Script statics that hand back a timer/check ID return it through a hidden result pointer, so they return the existing sScriptID struct (not unsigned int and not a new per-module wrapper). Event accessors like RetTimerID do the same.

## Tried and ruled out
For a std::list walk comparing each element's virtual RetName() with strcmp (cTeamManager::RetTeamWithName), caching end() before the loop fixes the frame and the end reload. Putting the strcmp arguments in the other order, or keeping the element in a local first, did not remove the remaining diff: retail copies both string pointers into scratch registers after the virtual call, and ours keeps pName in a saved register. Left functional.

## Watch out
In the code: sScriptID lives in src/shared/ai/ProximityCheck/cProximityCheck.h (cAiTimerManager.h includes it). Retail 82171410 RetTeamWithName, 82172520 AddTimer, 82171D70 RetTimerID.
