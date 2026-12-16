---
title: Zero and other common constants that retail loads from a data table should not be written as literals
author: Gamerscruffy
date: 2026-12-16
branch: main
cost: { minutes: 66, tokens: 274834 }
id: l-d5305020
scope: repo
status: active
src: agent
touches:
  - work/timebuild.py
  - src/shared/ai/AIUtil.cpp
  - src/shared/character/cCharacterInterface.cpp
  - tools/build.py
  - tools/pediff.py
  - src/shared/ai/targeting/cAiTargetObjectInfo.cpp
  - src/shared/ai/navigationmanager/cRoute.cpp
---

## Decided
Retail keeps a per-source-file table of common values in writable data: ints 0,1,2,100 then floats 0,1,2,100, then pi, epsilon, a quarter and -1. Model a load from it as a member of one shared plain global instead of a literal or a made-up per-class "default" global. Names are provisional.

In the code: `Fun_Runtime::g_Numbers`, `g_f2Pi`, `g_fHalfPi` in `src/shared/fundamental/cNumbers.h`, defined in `src/shared/ai/AIUtil.cpp`. 2*pi and pi/2 are separate objects because retail reloads their address. `work/numrefs.py` lists diffing functions that reference a table.

## Tried and ruled out
- Putting 2*pi inside the struct: the compiler reused the base register, retail does not.
- Replacing every use of the older `g_nLuaIntDefault` extern (same table) with the struct member: two functions stopped matching, so those keep the plain extern.

## Watch out
Signs of a table load: `lis` + `subi` to a `.data` address followed by `lfs/lwz` at offset 0x0 or 0x10. A float argument loaded from it takes a register slot, so check the callee's parameter list too.
