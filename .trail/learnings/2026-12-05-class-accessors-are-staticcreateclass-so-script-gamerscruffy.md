---
title: Class accessors are StaticCreateClass so script classes can override RetClass and IsA
author: Gamerscruffy
date: 2026-12-05
branch: main
cost: { minutes: 9, tokens: 156470 }
id: l-477f3f54
scope: repo
status: active
replaces: l-85e7f669
src: agent
touches:
  - tools/gen_classaccessors.py
  - src/shared/script/cScriptHost.h
  - src/shared/savegame/cSaveGame.cpp
---

## Decided
The generated static per-class accessors are named `StaticCreateClass()` (the CD2/RuffKing name), not `RetClass()`. Retail also has the virtual `RetClass() const` / `IsA(const cClass&) const` pair, and a static of the same name would block it, so classes such as cScriptHost could never declare them.

## Watch out
- cScriptHost declares inline virtual RetClass/IsA (retail 82185510 / 821854A0, no .pdata) that read g_pClass_cScriptHost (830BE920). Without them, cLoadStream (which uses cScriptHost's secondary vtable 8207C2F0) is abstract, and nothing can `new` it.
- cNonGameBase is still abstract for the same reason (cRollIt is blocked). Give it the matching virtual overrides.

In the code: tools/gen_classaccessors.py templates; src/shared/script/cScriptHost.h; src/shared/savegame/cSaveGame.cpp (the cLoadStream users).
