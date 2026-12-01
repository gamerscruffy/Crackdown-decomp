---
title: "Retail inlining in the thread module is reproduced with noinline accessors and forceinline lock helpers, not per-file /Ob1"
author: Gamerscruffy
date: 2026-12-01
branch: main
cost: { minutes: 37, tokens: 237436 }
id: l-6302778a
scope: repo
status: active
src: agent
touches:
  - tools/build.py
  - tools/pediff.py
  - src/shared/fundamental/cReadWriteLock.h
  - tools/anchors.txt
  - tools/objdiff_map.txt
  - src/shared/fundamental/cThread.cpp
---

## Decided
- Retail calls function-local-static accessors out of line at every site (cThreadManager::RetTM/RetIDList, cLog::RetLogList/RetCommitEvent/RetCommittedEvent), so they are declared __declspec(noinline).
- cReadWriteLock: the TryTo* bodies, LockRead/ReleaseRead and the ctor/dtor have no out-of-line copy in retail, so they are __forceinline in the header. LockWrite is noinline: all 6 retail sites call it. TryTo* keep the result in a bool (`bool bOk = Wait...() < N; if (bOk) {...} return bOk;`), which is the subfc/subfe/clrlwi sequence retail shows.
- Burn's inline cThread::IsRunning() (GetExitCodeThread == STILL_ACTIVE, returned as a bool) explains the bool sequence and the shared stack slot in ShutDownThread.
- The global operator new and new[] (eMemType, file, line) are noinline (1500 retail callers, never inlined). new[] is now defined with the same body; retail folded the two into 82381650.
- Scalar deleting destructors (~cThread, ~cThreadSyncEvent, ~cMultiThreadingObject) are retail's tracked rows. pediff now accepts compiler-generated "f i" symbols named in objdiff_map.txt, and a name match no longer claims an address that objdiff_map assigns.

## Tried and ruled out
tuflags -Ob1 for cThread.cpp: with the changes above, /Ob2 does better (it matches SuspendAllThreads; Ob1 leaves LockRead and the lock ctor out of line).

## Watch out
- Blocked until callers are decompiled: CreateThread (retail folds pParam=0 and the suspended flag over 11 callers), RetThread (L"Sockets"), AddSystemThread (L"MainLoop").
- RetCurrentThread reads t_nThreadID at TLS +0x20. Retail code also uses TLS offsets 4, 8, 20 and 24 from other modules, so the slot cannot match until those __declspec(thread) variables exist in link order.
- The cThreadManager ctor (823790B0, specialised to the static, anchors opt-out) needs _Tree::_Init inlined around an out-of-line allocate (82711D00). Our partial program leaves _Init out of line.

In the code: src/shared/fundamental/cReadWriteLock.h, cThread.h/.cpp, cLog.h, Memory.h/.cpp, tools/anchors.txt, tools/objdiff_map.txt, tools/pediff.py
