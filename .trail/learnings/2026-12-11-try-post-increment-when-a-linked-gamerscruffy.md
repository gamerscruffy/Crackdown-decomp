---
title: Try post-increment when a linked list loop differs only in load order
author: Gamerscruffy
date: 2026-12-11
branch: main
cost: { minutes: 30, tokens: 256937 }
id: l-fa4ba342
scope: repo
status: active
src: agent
touches:
  - src/shared/ai/cCharacterEntityIF.h
---

## Decided
When a loop over a linked list differs from retail only in the order the end node and the next node are loaded, write the loop with a post-increment. The usual pre-increment does not match.
## Tried and ruled out
Swapping the operands of the loop condition made the difference larger (4 words instead of 2).
The one-word difference in the thread entry function is not a source bug: retail has other thread-local data ahead of the thread id, so the offset differs until those variables exist.
## Watch out
In the code: cRaceMission::TerminateRace (matched with it++); Fun_Runtime::ThreadEntry (retail TLS offset 0x20, ours 4).
