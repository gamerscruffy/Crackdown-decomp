---
title: Script method tables reuse existing stand-in names when targets share an address
author: Gamerscruffy
date: 2026-12-18
branch: main
cost: { minutes: 9, tokens: 68118 }
id: l-b2fc32db
scope: repo
status: active
src: agent
touches:
  - src/shared/ai/agents/vehicleagents/cTrafficDrivingAgent.cpp
  - src/shared/ai/agents/vehicleagents/cEnterVehicleAgent.cpp
  - src/shared/ai/agents/vehicleagents/cDriveToAgent.cpp
  - src/shared/ai/agents/vehicleagents/cGenericVehicleAgent.cpp
  - src/shared/ai/aieventmanager/cDamageEvent.cpp
  - HANDOFF.md
  - src/shared/script/ExposedStandIns.h
  - src/shared/script/ScriptMethodExposures.cpp
  - tools/pestr.py
  - src/shared/ai/aieventmanager/cAIAnimEventProfile.cpp
---

## Decided
When an ExposeMethods_ table points at a method address already declared in ExposedStandIns.h (identical-body folds), reuse the existing member name instead of adding a second struct; a duplicate gives C2011.

## Watch out
Several unrelated script names (CanReload, IsEmpty, IsAmmoLow, RetMaxOptimalRange) fold onto vehicle-method addresses, so the member names look wrong but are correct.

In the code: src/shared/script/ExposedStandIns.h, src/shared/script/ScriptMethodExposures.cpp (ExposeMethods_82368910).
