---
title: "Script exposures move into their owner class files; exposed virtuals need their real signatures to keep retail's separate vtables"
author: Gamerscruffy
date: 2026-12-08
branch: main
cost: { minutes: 13, tokens: 74816 }
id: l-c778572a
scope: repo
status: active
src: agent
touches:
  - HANDOFF.md
  - README.md
  - docs/BLOCKED.md
  - functions.csv
  - src/shared/gameobjectmanager/cGameBase.cpp
  - src/shared/gameobjectmanager/cGameBase.h
  - src/shared/script/ScriptMethodExposures.cpp
  - work/exposure_owners.py
---

## Decided
Script method exposure functions belong in their owner class's file; the shared exposures file is only a staging area for owners that aren't modelled yet. The owner shows up as the named functions just before/after the exposure in retail (link order is kept per source file) and as the classes its targets are named under. Many targets are MSVC vcall thunks (lwz r12,0(r3); lwz r11,SLOT(r12); mtctr; bctr): taking &Class::Virtual on the real class makes the compiler emit the same thunk, so these become real members instead of stand-ins.

## Watch out
Two exposed methods with identical member-pointer types share one exposure template instantiation and one vtable; the compiler then keeps that vtable address in a register and the function comes out 8 bytes short. Retail had separate vtables, so give each virtual its real signature (cNonGameBase's SetGameImportance(eGameImportance) and float RetSpeedSquared() const fixed 82398350 from 1180/1188 to MATCH).
eGameImportance's values come from retail's enum exposure: nCritical 0, nHigh 1, nDefault 2, nLow 3.

In the code: src/shared/script/exposure/cFunctorFactory.h (Create* helpers, CreateMethodAt<LINE, C>), src/shared/script/ExposedStandIns.h, src/shared/gameobjectmanager/cGameBase.cpp / cNonGameBase.cpp, work/exposure_owners.py, work/genexpose.py (both gitignored helpers).
