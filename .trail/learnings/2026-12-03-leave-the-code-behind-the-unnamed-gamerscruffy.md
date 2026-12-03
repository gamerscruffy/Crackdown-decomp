---
title: Leave the code behind the unnamed Live singleton as todo and work outside the Live library instead of inventing a name
author: Gamerscruffy
date: 2026-12-03
branch: main
cost: { minutes: 8, tokens: 90406 }
id: l-9f1ec4dc
scope: repo
status: active
src: agent
touches:
  - HANDOFF.md
  - README.md
  - functions.csv
  - src/shared/core/DeletingDestructors.cpp
  - src/shared/live/XL_cFriend.h
  - src/shared/live/XL_cInvite.cpp
  - src/shared/live/XL_cInvite.h
  - src/shared/live/XL_cMonitorPlayer.cpp
  - src/shared/live/XL_cMonitorPlayer.h
  - tools/objdiff_map.txt
---

## Decided
- The user chose to keep the "no placeholder when the module is unknown" rule: functions that call the unnamed 8-byte Live singleton stay todo, and the next sessions take modules outside the Live library.

## Tried and ruled out
- A PROVISIONAL class (e.g. a Live debug-settings object) to unblock the callers: it bends the rule that placeholders need a known module, and nothing names it.
- Placing it in the otherwise-unplaced system-HUD source file: only a guess. Nothing ever writes its bool, so it doesn't look like HUD state.

## Watch out
- Revisit only with new evidence for its name (a string, a reference build, a writer of the bool at +4).

In the code: singleton Instance retail 82458CB8; it gates cMonitorPlayer::Update 82437518 and helpers, cPreferenceManager::Update 8241B608, XL_cStorage, XL_cGamerTile, the session search 82421760. HANDOFF.md records the decision.
