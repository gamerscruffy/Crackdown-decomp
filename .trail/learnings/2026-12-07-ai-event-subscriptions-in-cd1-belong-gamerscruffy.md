---
title: "AI event subscriptions in CD1 belong to cScriptHost, not a separate event-handler class"
author: Gamerscruffy
date: 2026-12-07
branch: main
cost: { minutes: 26, tokens: 166903 }
id: l-f0057691
scope: repo
status: active
src: agent
touches:
  - src/shared/ai/aieventmanager/cAIEventSubscription.h
  - src/shared/script/cScriptHost.cpp
  - src/shared/script/cScriptHost.h
---

## Decided
In Crackdown 1, subscribing to AI events is a cScriptHost method (retail 8255D0B0 Subscribe, 8255D120 Unsubscribe, both inside cScriptHost.cpp's address range), not RuffKing's AI::cAIEventHandler. The 0x3C record it allocates is cAIEventSubscription: cLinkedListItem base, then two cSafeDeletablePointer<cScriptHost> (subscriber +0x0C, source filter +0x1C; their vtables fold to 8207B734), event type +0x2C, user data +0x30, a serial ID from 82DF62B0 at +0x34, and a zeroed word at +0x38. Callers pass g_nLuaIntDefault as the user data and keep the returned pointer, then later store Unsubscribe's return value back over it.

## Watch out
Retail calls the subscription constructor (821E69E0) and the pool Allocate (82140960) out of line inside Subscribe. __declspec(noinline) on the constructor reproduces the first, but our LTCG still inlines Allocate, so Subscribe stays functional. Wrapping it in an inline cAIEventManager::Subscribe made things worse (the wrapper got outlined).
For classes whose cGameBase chain isn't modelled (cAiPlayer), write the +0x20 cScriptHost cast inside each call. Hoisting it into a local makes LTCG compute it too early.

In the code: src/shared/ai/aieventmanager/cAIEventSubscription.h, cScriptHost::Subscribe in src/shared/script/cScriptHost.cpp, the cTeam/cAiPlayer *OwnedVehicle functions.
