---
title: "AI event posts match with an explicit pool allocate, a null-checked placement construct and force-inlined event constructors"
author: Gamerscruffy
date: 2026-12-08
branch: main
cost: { minutes: 36, tokens: 184194 }
id: l-524ac738
scope: repo
status: active
src: agent
touches:
  - src/shared/script/cSmallBlockAllocator.h
---

## Decided
Retail posts AI events (and allocates cAIEventSubscription) by calling the pool Allocate (82140960) out of line, constructing the event inline (cAIEvent ctor call + three vtable stores), and passing the same register to Post for the null case. A plain `new cXxxEvent(...)` doesn't reproduce that: our LTCG outlined the class operator new and the derived ctor, and a new-expression makes it duplicate the Post tail with `li r4,0`. The form that matches is: `T* p = (T*)g_AIEventPool.Allocate(sizeof(T)); if (p != 0) { ::new (p) T(args); } pManager->Post(p);` plus `__forceinline` on every cAIEvent-derived constructor and `__declspec(noinline)` on cSmallBlockAllocator::Allocate. This matched cTeam::SetLeader, sAiTimer::Update, cScriptHost::Subscribe and cScriptHost::NotifyCustomEvent.

## Watch out
Once Subscribe got smaller, LTCG inlined it into cTeam/cAiPlayer::AcquireOwnedVehicle, so it needs `__declspec(noinline)` (retail calls it from all 4 callers). The 0x60-byte NPC events (82140388/498/568/638, types 131..134) have out-of-line ctors in retail, so don't force-inline those when you model them. They derive from cTeamEntityEvent (slot +0x1C is 82140458) and add a w=1 position at +0x50.

In the code: src/shared/script/cSmallBlockAllocator.h, src/shared/ai/aieventmanager/*Event.h, the Post sites in cAiTargetInfo.cpp, cTeam.cpp, cProximityCheck.cpp, cAiTimerManager.cpp, cScriptHost.cpp. The rewrite script is work/s120_events.py.
