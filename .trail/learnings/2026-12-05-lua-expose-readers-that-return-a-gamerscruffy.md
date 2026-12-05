---
title: Lua expose readers that return a struct evaluate field reads right to left
author: Gamerscruffy
date: 2026-12-05
branch: main
cost: { minutes: 7, tokens: 109291 }
id: l-1e1e731b
scope: repo
status: active
src: agent
touches:
  - src/shared/script/cExposeManager.cpp
  - src/shared/savegame/cSaveGame.cpp
---

## Decided
Retail's Lua table readers in the exposure helpers build their result through a constructor call. MSVC evaluates the constructor's arguments right to left, so a vector reader reads "z", then "y", then "x". Keep that read order when writing these readers with plain float* outputs. The unmodelled vector and matrix types are passed as float* for now.

## Watch out
- The leading unused argument of the ExposeGet* readers (one slot, or two for the struct-returning ones) is a type tag whose type is unknown. lua_Number is float in this build, so do not cast lua_tonumber to float.
- The factories in RWS attribute handlers, such as the inlined MakeNew of cDemoSettings, cPersistenceProfile and the audio-logic RWS script object, derive from CAttributeHandler. Their vtables add one slot over the base table 82075144, so the base's documented 10-slot extent is uncertain. Model the vtables before writing those factories.

In the code: src/shared/script/cExposeManager.cpp (ExposeGetTableVector3 825615 40, ExposeGetMatrix 82561090), src/shared/script/ExposeHelper.cpp.
