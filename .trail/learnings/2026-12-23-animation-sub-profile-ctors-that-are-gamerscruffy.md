---
title: "Animation sub-profile ctors that are inlined into the common profile ctor get forceinline class ctors, not addresses"
author: Gamerscruffy
date: 2026-12-23
branch: main
cost: { minutes: 45, tokens: 346803 }
id: l-a27aafbd
scope: repo
status: active
src: agent
touches:
  - HANDOFF.md
  - README.md
  - docs/BLOCKED.md
  - functions.csv
  - src/shared/ai/missionmanager/cDistributionMission.cpp
  - src/shared/ai/missionmanager/cRaceMission.cpp
  - src/shared/ai/missionmanager/cRegion.cpp
  - src/shared/ai/missionmanager/cRegion.h
  - src/shared/ai/missionmanager/cRooftopRaceCheckPoint.cpp
  - src/shared/ai/missionmanager/cRooftopRaceMission.cpp
---

## Decided
Ten of the 34 cCommonAnimProfile sub-profile classes have no standalone retail constructor: they are inlined into the common profile constructor (82224708). They derive from cProfileData and get `__forceinline` ctors in the owner file. The common ctor placement-news all 34 members by raw offset (+0x5C..+0x138). Three members share a placeholder class for vtable 820E6234.
A destructor body that an existing deleting-destructor file already externs keeps that extern's name (Dtor_82204008) so the link keeps working.

## Watch out
The vtable stores for the placeholder members and the +0x00/+0x18 stores of the common ctor are not modelled, so those functions may not byte-match.
Sub-profile ctors write all map `m_nUnknown00` values first, then all `m_nFlag` values.

In the code: src/shared/animation/cCommonAnimProfile.cpp, src/shared/ai/missionmanager/cDistributionMission.cpp
