---
title: "AI event change posts are two independent ifs, not if/else, and the tool misreports hoisted r24 bases"
author: Gamerscruffy
date: 2026-12-08
branch: main
cost: { minutes: 32, tokens: 150355 }
id: l-6c580840
scope: repo
status: active
src: agent
touches:
  - src/shared/ai/targeting/cAiTargetInfo.cpp
  - src/shared/ai/ProximityCheck/cProximityCheck.cpp
  - src/shared/ai/aieventmanager/cProximityEvent.h
  - tools/pediff.py
  - HANDOFF.md
  - src/shared/ai/Team/cTeam.cpp
  - src/shared/fundamental/Memory.h
---

## Decided
Retail's "state changed" event posts (cAiTargetInfo::Update*Info, cProximityCheck::Update) test `if (!bWas && bNow) post A; if (bWas && !bNow) post B;` as two separate ifs, re-testing bWas; an if/else gives different block layout and no hoisting of the pool/manager addresses into saved registers. The weapon-change post in UpdateLastKnownTargetInfo is two ifs posting the same event type (lost first, then gained). cProximityCheck::Update instead is `if (m_bIn && !bIn) post NotIn; else if (!m_bIn && bIn) post In;` with g_pAIEventManager loaded inside each branch. Five Update*Info and cProximityCheck::Update now MATCH.

For events whose base ctor sets a field (cProximityEvent m_nCheckID, the NPC events' +0x50 position), set the field in the most-derived ctor body, not in an intermediate base ctor: a base ctor body keeps intermediate vptr stores alive / reorders stores.

## Watch out
pediff's lis tracker treats `cmplwi cr6,...` (field 24) as writing r24, so a function that hoists a global's `lis` into r24 reports false DIFF words on the lo halves (cAiTargetInfo::UpdateLastKnownTargetInfo, 6 words, otherwise identical). Not a source problem.
cTeam::RemoveEntity/RemoveEnemy inline the pool allocator (and the AllocateNormal fallback) in retail while other callers call 82140960 out of line; unresolved.

In the code: src/shared/ai/targeting/cAiTargetInfo.cpp, src/shared/ai/ProximityCheck/cProximityCheck.cpp, src/shared/ai/aieventmanager/cProximityEvent.h, cNPCEvent.h, cAIEvent.cpp; tools/pediff.py compare().
