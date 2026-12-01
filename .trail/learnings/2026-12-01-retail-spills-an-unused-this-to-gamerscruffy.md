---
title: Retail spills an unused this to its home slot in global-specialised methods; not reproducible from source yet
author: Gamerscruffy
date: 2026-12-01
branch: main
cost: { minutes: 14, tokens: 128068 }
id: l-8177f1da
scope: repo
status: active
src: agent
touches:
  - src/shared/fundamental/cRandManager.cpp
  - src/shared/fundamental/cLexer.h
  - src/shared/fundamental/Memory.cpp
---

## Tried and ruled out
Retail cRandManager::Register/Unregister (and cLocalisedString::LookupString) store the unused `this` to its home slot (stw r3,0x84(r1)) and read the global instead. Writing the bodies on `this`, opting them out of anchors and giving them real callers (global cRandGen + placement new) makes our LTCG fold `this` into a load of the global, so the original likely used `this`, but the home spill never appears. Also no spill from: binding `this` to a const reference, __noop(this), __assume(this==g), a static Register with an explicit manager parameter, inline accessors, constant-folded single callers.

## Decided
cRandManager::Create matches with `cRandManager* pMgr = g_pRandManager = new(...) cRandManager;` then using pMgr: the global is stored in both arms of the null check and never reloaded. list<cRandGen*>::_Insert is pinned noinline (retail 82384160, shared by 4 callers).

In the code: src/shared/fundamental/cRandManager.cpp
