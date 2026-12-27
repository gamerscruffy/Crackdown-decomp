---
title: "VMX code is written as scalar C and ownerless functions are logged, not parked"
author: Gamerscruffy
date: 2026-12-27
branch: main
cost: { minutes: 30, tokens: 373645 }
id: l-5623e890
scope: repo
status: active
src: agent
touches:
  - HANDOFF.md
  - src/shared/character/cCharacter.cpp
  - src/shared/character/cCharacterManager.cpp
  - src/shared/equipment/Weapon/cCWFirearm.cpp
  - src/shared/gameobjectmanager/cGameBase.cpp
  - src/shared/character/cCwCharacter.cpp
---

## Decided
VMX-heavy functions are written as scalar float C (vmsum3fp = dot3, normalize = *1/sqrtf, vmaddfp = a*b+c). They are marked functional but will not MATCH retail VMX; fix after the build.

## Tried and ruled out
Parking ownerless functions (past 822B5700) in cCharacterController.cpp: rejected, owner-file-only rule. They are logged in BLOCKED.md instead.

## Watch out
In the code: cCharacterController.cpp covers 822A6xxx-822B3C30. A duplicate sub_ extern with a different return type gives C2556; a different arg list silently overloads. grep for an existing extern first.
