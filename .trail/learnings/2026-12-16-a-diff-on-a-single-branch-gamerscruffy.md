---
title: A diff on a single branch-and-link usually means we call the wrong function
author: Gamerscruffy
date: 2026-12-16
branch: main
cost: { minutes: 30, tokens: 28718 }
id: l-05f57ee1
scope: repo
status: active
src: agent
touches:
  - src/shared/hud/cHud.cpp
  - src/shared/ai/missionmanager/cCheckPointMission.cpp
  - src/shared/hud/base/HUDElementClones.cpp
  - tools/pediff.py
  - src/shared/activitymanager/SpawnPoint/cGlobalLightSpawnPoint.cpp
  - src/shared/core/HandSmall33.cpp
  - HANDOFF.md
  - src/shared/ai/AIUtil.cpp
---

## Decided
When a near-miss differs only in a call target, read the retail callee before touching codegen. Retail often calls a sibling: a different Win32/CRT string compare, or a narrow/wide-string push helper instead of the object push.

## Watch out
A wide-string compare that returns -1/0/1 from its own loop is lstrcmpW, not the CRT wcscmp (which is a different retail address).

In the code: cConsoleCommand::Add (AddCommand in cCommandProcessor.h); script glue thunks in ScriptGlue.cpp.
