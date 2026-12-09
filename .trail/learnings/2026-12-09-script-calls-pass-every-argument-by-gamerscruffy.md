---
title: "Script calls pass every argument by address, and the team pool pop re-reads the free-list head to match"
author: Gamerscruffy
date: 2026-12-09
branch: main
cost: { minutes: 24, tokens: 157596 }
id: l-3647d92e
scope: repo
status: active
src: agent
touches:
  - src/shared/script/cSmallBlockAllocator.h
  - src/shared/ai/Team/cTeam.cpp
  - HANDOFF.md
---

## Watch out
cScriptHost::CallMethod/CallFunctionV read every format argument through a pointer. 'p' reads a cScriptHost**, so a caller must pass the address of a local (cScriptHost* pHost = pEntity; CallMethod(..., "p", &pHost)). Both cTeam callers passed the pointer by value, which compiled but was functionally wrong.

## Decided
cSmallBlockAllocator::AllocateInline matches retail (an extra `mr r31,r11`) only when the null/size check reads m_pFreeList and the pop re-reads the member: `void* pBlock = m_pFreeList; m_pFreeList = *(void**)m_pFreeList; return pBlock;`.
cTeam::RemoveEnemy caches m_Enemies.end() for the outer loop and reuses the same iterator for the inner erase search (ORIGINAL BUG: a miss would walk past end).
cTeam::RemoveEntity matches with a local `cVectorip<...>& members = m_Members` used for the cached end, erase and the empty test (begin still comes from m_Members), plus `if (*it) { delete *it; *it = 0; }`.

## Tried and ruled out
Single-exit pool pop (pBlock assigned in if/else): worse. A nested __forceinline pop helper: no change.

In the code: src/shared/script/cSmallBlockAllocator.h, src/shared/ai/Team/cTeam.cpp (RemoveEntity 8216D500, RemoveEnemy 8216EEE0).
