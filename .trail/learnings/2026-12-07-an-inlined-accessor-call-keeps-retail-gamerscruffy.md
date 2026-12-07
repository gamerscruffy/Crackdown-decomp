---
title: "An inlined accessor call keeps retail's load order where a direct ++member gets hoisted"
author: Gamerscruffy
date: 2026-12-07
branch: main
cost: { minutes: 2, tokens: 5742 }
id: l-57745b2b
scope: repo
status: active
src: agent
---

## Decided
When a constructor ends with a counter bump on another object (m_nID = ++pSingleton->m_nCounter), write it as a call to a small inline member (pSingleton->NewID()) rather than the expression itself. Retail kept the counter load after this object's member stores; the direct expression lets MSVC hoist the lhz above them.

## Tried and ruled out
Moving the member stores into the initializer list made no difference.

In the code: cDynamicInterestingObject ctor 821FD4D0 uses cAIInterestingObjectManager::NewDynamicID (PROVISIONAL name, +0x23E counter); MATCH.
