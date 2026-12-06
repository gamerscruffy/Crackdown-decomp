---
title: cNonGameBase +0x20 base is cScriptHost
author: Gamerscruffy
date: 2026-12-06
branch: main
cost: { minutes: 29, tokens: 403430 }
id: l-f91dd609
scope: repo
status: active
src: agent
touches:
  - HANDOFF.md
  - README.md
  - docs/BLOCKED.md
  - functions.csv
  - src/shared/SpeedTree/cSpeedTree.cpp
  - src/shared/SpeedTree/cSpeedTree.h
  - src/shared/ai/Team/cEnemyInfo.cpp
  - src/shared/ai/Team/cEnemyInfo.h
  - src/shared/ai/Team/cMemberInfo.cpp
  - src/shared/ai/Team/cMemberInfo.h
---

## Decided
cNonGameBase's sub-object at +0x20 is cScriptHost (0x1C), not bare cSafeDeletable + padded cRegisteredClass: vtable 820A15DC has cScriptHost's six slots (RetScriptTypeRegistration 8213ACD8, OnEvent, RetScriptPosition, RetName 8213ACC8, RetDebugString), 820A15F4 is its cRegisteredClass. cNetRoleObject is 8-aligned so it lands at +0x40 either way. Entity code reaching script names/positions (cTeam RetMemberWithName, RetClosest*) goes through it.
## Watch out
Done in session 90: `cNonGameBase : CAttributeHandler, CEventHandler, cScriptHost, cNetRoleObject` compiles once cNonGameBase.cpp's local stub `class cScriptHost { static StaticCreateClass(); }` is removed (that stub, not the base swap, caused the session-89 ambiguity). No MATCH was lost. cNonGameBase declares a non-const `RetName()` at primary +0x2C that hides cScriptHost's const slot +0x10: entity code must call `static_cast<cScriptHost*>(p)->RetName()`. CEventHandler slot +0x04 is `RetUniqueID` (script name via thunk 8239D6F8, this-adjust 0x18); cNonGameBase returns m_nUniqueID.
