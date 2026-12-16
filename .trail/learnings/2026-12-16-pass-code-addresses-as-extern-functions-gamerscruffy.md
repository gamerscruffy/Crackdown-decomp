---
title: "Pass code addresses as extern functions, and member pointers as base+offset, to match static-init calls"
author: Gamerscruffy
date: 2026-12-16
branch: main
cost: { minutes: 18, tokens: 57291 }
id: l-d75a4351
scope: repo
status: active
src: agent
touches:
  - src/shared/ai/cAiPlayer.cpp
  - src/shared/script/ScriptGlue.cpp
  - src/shared/core/StaticCallInits.cpp
  - HANDOFF.md
  - src/shared/props/Constrained/cAgencyGaragePlatformList.cpp
  - src/shared/fundamental/cAllocatorInstances.cpp
  - src/shared/ai/AIUtil.cpp
---

## Decided
The "correction" flagged was only the session-continuation summary, not a user correction. The finding below is still worth keeping.
Static init stubs that pass a code address to a StaticCall_ helper must declare the target as `extern void StaticFn_XXXXXXXX();` and pass `(void*)StaticFn_XXXXXXXX`. Retail then gets interleaved lis/subi scheduling. Declaring it as `extern char g_Data_XXXX[]` gives sequential lis/addi and a DIFF.
A data argument that retail builds as base (lis/addi) then `addi r3,r11,4` is a member at +4 of an object. Write `(void*)(g_Data_<base> + 4)`.

## Tried and ruled out
Reordering locals and `#pragma optimize("s")` had no effect.

## Watch out
In the code: src/shared/core/StaticCallInits.cpp. About 132 StaticInit_Call functions went from DIFF to MATCH with this.
