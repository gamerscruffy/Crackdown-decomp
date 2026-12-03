---
title: An unnamed 8-byte Live singleton blocks the monitored-player list and several other Live updates
author: Gamerscruffy
date: 2026-12-03
branch: main
cost: { minutes: 18, tokens: 135651 }
id: l-be14118a
scope: repo
status: active
src: agent
touches:
  - src/shared/live/XL_cMonitorPlayer.h
  - src/shared/live/XL_cMonitorPlayer.cpp
  - src/shared/live/XL_cFriend.cpp
---

## Tried and ruled out
- Identifying the singleton whose Instance() is retail 82458CB8 (8 bytes: the generic empty-destructor vtable 820E5958 plus a bool at +4 that starts false, allocated through XL_U_cSingleton.h line 47). Checked: CD2 decomp has no Live library at all (no cUpdateManager), no pdbref header, the 2007 test/final builds give no names, and its 37 callers mostly call Instance() and discard the result. Only two callers read the bool, as a gate (82420C88, and the session search 82421760 L"Begin search for specific session"); none writes it, so it is probably a never-written debug toggle object. About 10 tool calls; don't repeat them without new evidence.

## Watch out
- A Live class whose Update calls it can't have its constructor or destructor written either: both store the vptr, which emits the vtable, which needs Update. Declare them with "todo" comments and never define them (the cFriendBanList precedent), and leave a matched legacy deleting destructor where it is until then.
- Don't invent a placeholder class for it: its module is unknown, so the PROVISIONAL-name exception doesn't apply.

In the code: src/shared/live/XL_cMonitorPlayer.h (ctor 82436F88, dtor 824370E8, Update 82437518 and helpers 82437678/82437940/82437AE0/82437C20 blocked); also gates cPreferenceManager::Update 8241B608. Scan callers via work/retail_info.csv plus ghidra/decomp files, not grep over ghidra/decomp (times out).
