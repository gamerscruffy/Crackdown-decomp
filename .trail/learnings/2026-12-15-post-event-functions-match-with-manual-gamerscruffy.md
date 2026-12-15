---
title: Post-event functions match with manual operator new plus guarded placement new; singleton accessors need function-local statics
author: Gamerscruffy
date: 2026-12-15
branch: main
cost: { minutes: 46, tokens: 211975 }
id: l-c76e2832
scope: repo
status: active
src: agent
touches:
  - src/shared/hud/HUD_SingletonInstances.cpp
  - src/shared/ai/cCharacterEntityIF.cpp
  - src/shared/live/utility/XL_SingletonInstances.cpp
  - HANDOFF.md
  - src/shared/core/AllocConstructFactories.cpp
  - src/shared/fundamental/cClass.cpp
  - src/shared/ai/aieventmanager/cAIEvent.h
  - src/shared/ai/aieventmanager/cNPCEvent.h
---

## Decided
- cAIEvent post functions: write `T* p = (T*)cAIEvent::operator new(sizeof(T)); if (p) ::new((void*)p) T(...); mgr->Post(p);` with the derived ctor __forceinline in the header. A plain `new T(...)` emits a separate li r4,0 for the null path and misses by 20 bytes.
- Lazy singleton accessors (guard & 1 / guard |= 1 pattern) are MSVC function-local statics: `void* pMem; static void* s = (pMem = new(...) char[N]) ? sub_X(pMem) : 0; return s;`. Hand-written guard globals never match.

## Watch out
- Cluster 9 accessors (8268xxxx) construct inline (vtable store), each needs its own class with matching vtable; not generic.
In the code: src/shared/ai/cCharacterEntityIF.cpp (OnEndFire), src/shared/live/utility/XL_SingletonInstances.cpp, work/singfix.py.
