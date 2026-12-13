---
title: A drop in the match count can mean a source file was overwritten or moved aside
author: Gamerscruffy
date: 2026-12-13
branch: main
cost: { minutes: 28, tokens: 238638 }
id: l-4a766862
scope: repo
status: active
src: agent
touches:
  - HANDOFF.md
  - work/pn/refs.py
  - work/pn/vt.py
  - work/pn/factories.py
  - work/pn/csvdiff.py
  - src/shared/fundamental/Memory.cpp
  - src/shared/audiologic/Logic/cAudioBaseProfile.cpp
  - src/shared/core/SingleBaseCtors.cpp
  - src/shared/vfx/cGlobalLightManager.cpp
  - src/shared/ai/cAiPlayer.cpp
---

## Decided
When the full build loses matches, compare the match+diff total with the previous run first: if the total fell, functions vanished from the build rather than starting to differ.
## Tried and ruled out
Bisecting by reverting tracker names and new code did not help, and a lost-status comparison against HEAD showed nothing, because the lost matches had only been marked in the uncommitted session.
## Watch out
Before writing a "new" class file for a constructor, check whether that file already exists; matched factory code may live there.
In the code: cCWFirearm.cpp and cBulletData.cpp under src/shared/equipment/Weapon held StaticCreateClass/MakeNew; `git status --porcelain src` showing ` D` exposes it.
