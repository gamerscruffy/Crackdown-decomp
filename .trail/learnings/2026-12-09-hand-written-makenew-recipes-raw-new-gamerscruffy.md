---
title: "Hand-written MakeNew recipes: raw new + base ctor, string Tidy as a call, handler stand-in struct"
author: Gamerscruffy
date: 2026-12-09
branch: main
cost: { minutes: 55, tokens: 221969 }
id: l-0253a066
scope: repo
status: active
src: agent
touches:
  - HANDOFF.md
---

## Decided
MakeNew with an out-of-line base constructor: allocate with `new((eMemType)N, path, line) sRaw_ADDR` (raw struct of the retail size), call the base ctor as an extern `sub_ADDR`, then store vtables by offset; return pMem / 0 in two exits.
An inlined std::string default ctor is a call to _Tidy (8213BFF8, args 0,0): declare it extern and call it. A real std::string member inlines Tidy and mismatches.
An inlined CAttributeHandler ctor (zeroed GUID, vtable stored last) matches with a stand-in struct deriving RWS::CAttributeHandler with one inline virtual and a __forceinline ctor, allocated with a new-expression (include fundamental/Memory.h so the null check folds).
A MakeNew returning `ptr + 0x40` (multiple inheritance) is: new raw, call ctor, return p ? p+0x40 : 0.

## Tried and ruled out
Inlining GameRenderer::cLODClumpManager::RetLODClumpToUse inside a MakeNew changes the prologue style; retail calls it, so declare it extern.
Placement-new of a member struct adds a null check retail lacks; `__assume` does not remove the +0x60 base-register shape.

In the code: Decomp/src/shared/live/achievements/cAchievementAndLeaderBoardInfoHandler.cpp, physics/cGenericCarDamageProfile.cpp, character/cStrengthSkillProfile.cpp.
