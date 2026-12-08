---
title: A zero word ends a vtable; slots vt.py prints after it belong to the next table
author: Gamerscruffy
date: 2026-12-08
branch: main
cost: { minutes: 19, tokens: 176492 }
id: l-bf0ea614
scope: repo
status: active
src: agent
touches:
  - HANDOFF.md
  - README.md
  - docs/BLOCKED.md
  - functions.csv
  - src/shared/ai/DangerousObjectManager/cDangerousObject.h
  - src/shared/ai/DangerousObjectManager/cDangerousObjectManager.cpp
  - src/shared/ai/DangerousObjectManager/cDangerousObjectManager.h
  - src/shared/ai/Team/cTeam.cpp
  - src/shared/ai/aieventmanager/cTeamMemberRemovedEvent.h
  - src/shared/core/DeletingDestructors.cpp
---

## Watch out
vt.py prints however many words you ask for, so a vtable can look like it has slots it doesn't. Retail puts a 0 word after the last slot. cDangerousObjectManager's table 8207C5B0 is only its destructor: the "+0x08/+0x0C" entries after the 0 (82161520, 82161580) are the next table's. Modelling them as virtuals would have put an unknown base class on it.

## Decided
A grab-bag DeletingDtor_<addr> whose class gets a real header can be deleted outright. The class's virtual destructor makes the compiler emit the deleting destructor. Rename the tracker row to Class::`scalar deleting destructor' and map ??_G with comdat_map.py; it stays matched.

In the code: python -I work/vt.py 8207C5B0:4; python -I tools/comdat_map.py cDangerousObjectManager 1=0x82173720 (row 82173720 back to matched after the build).
