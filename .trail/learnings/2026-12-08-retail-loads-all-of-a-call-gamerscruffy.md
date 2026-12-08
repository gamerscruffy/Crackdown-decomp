---
title: "Retail loads all of a call's simple arguments before a by-value Vec3 virtual call; pre-loading them into locals matches"
author: Gamerscruffy
date: 2026-12-08
branch: main
cost: { minutes: 26, tokens: 172793 }
id: l-e752ae02
scope: repo
status: active
src: agent
touches:
  - src/shared/ai/Team/cTeam.cpp
  - HANDOFF.md
---

## Decided
When retail loads every plain argument (fields, globals, the scalar index) before an argument's virtual call that returns a class by value, write those arguments as locals before the call statement. It looks like the original passed them through an inlined helper. Written inline as call arguments, MSVC loads the left-hand ones after the virtual call and keeps the object pointer alive across it, so register allocation and frame size differ.

## Watch out
cEnemyInfo::m_nStatus and cTeam status parameters compare with cmplwi in retail (unsigned), but m_nStatus stays int because matched functions compare it with int: cast to unsigned at the compare. A retail argument copied float by float from a returned Vec3 is not our Vec3 (ours copies as two doublewords); it is likely an unmodelled 3-float type.

In the code: cTeam::SortEnemiesByPriority 8216F568, cTeam::CanReplaceEnemy 8216FF58 (nScalars local), cTeam::CanAddEnemy 82170068, cTeam::AddEnemy 8216E9A0 (functional only).
