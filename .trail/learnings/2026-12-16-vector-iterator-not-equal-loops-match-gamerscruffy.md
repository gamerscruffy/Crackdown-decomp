---
title: Vector-iterator not-equal loops match with two bool temporaries
author: Gamerscruffy
date: 2026-12-16
branch: main
cost: { minutes: 33, tokens: 123428 }
id: l-38bef3a4
scope: repo
status: active
src: agent
touches:
  - src/shared/gamemanager/cGameManager.h
  - src/shared/core/cDebugConsoleCommands3.cpp
  - src/shared/commandprocessor/cConsoleCommand.cpp
  - src/shared/hud/base/HUD_cTimer.cpp
  - src/shared/core/DeletingDestructors.cpp
  - src/shared/fundamental/cLexer.cpp
  - src/shared/camera/cCameraManager.cpp
---

## Decided
Retail loops over a pointer vector (`while (end != it)`) compile to double cntlzw/extrwi. Write them as `bool bEqual = end - it == 0; bool bNotEqual = bEqual == 0; if (bNotEqual) do {...; recompute both} while (bNotEqual);` with the difference taken on unsigned byte addresses.

## Watch out
A float-first free function puts the next arg in r4; make it a real member so `this` is r3. Casting a floor() result as `(int)(__int64)` gives retail's fctidz; `(int)` alone gives fctiwz.

In the code: src/shared/hud/base/HUD_cElement.cpp (sHUDElementList::NotifyAll 823D8328 matches with this idiom; sHUDLoopTween::Update 823D6668).
