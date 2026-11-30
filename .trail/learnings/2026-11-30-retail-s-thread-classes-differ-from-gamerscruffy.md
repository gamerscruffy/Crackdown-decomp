---
title: "Retail's thread classes differ from Burn's: 8-byte cMultiThreadingObject and a mutex+event read/write lock"
author: Gamerscruffy
date: 2026-11-30
branch: main
cost: { minutes: 10, tokens: 199927 }
id: l-a224d3e9
scope: repo
status: active
src: agent
touches:
  - src/shared/fundamental/cReadWriteLock.h
  - src/shared/fundamental/cReadWriteLock.cpp
  - src/shared/fundamental/cVectorip.h
  - src/shared/fundamental/cMultiThreadingObject.h
  - src/shared/fundamental/cMultiThreadingObject.cpp
  - src/shared/fundamental/cThreadSyncEvent.h
  - src/shared/fundamental/cThreadSyncEvent.cpp
  - src/shared/fundamental/cThread.h
  - src/shared/fundamental/cThread.cpp
  - HANDOFF.md
---

## Decided
Retail cMultiThreadingObject is only vtable + handle (8 bytes); Burn's m_ThreadId at +8 does not exist, because retail cThread's own fields (m_bSystemThread, m_bToBeShutDown) start at +8. Retail cReadWriteLock is not Burn's critical section: it is access mutex, reader count, writer mutex, no-writer event, no-readers event (0x14).

## Watch out
Lock/UnlockAccessToThreads and UnRegisterThread call RetTM()/RetIDList() once more than needed and drop the result; keep the extra call. cThreadManager iterates via RetTM() even inside its own destructor.

In the code: src/shared/fundamental/cReadWriteLock.h, cMultiThreadingObject.h, cThread.cpp (retail 82378EC0..8237A168).
