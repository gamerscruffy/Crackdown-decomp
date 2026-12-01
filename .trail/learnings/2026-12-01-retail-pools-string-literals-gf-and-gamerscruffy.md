---
title: "Retail pools string literals (/GF), and the cLog matches came from out-of-line memory and event constructors"
author: Gamerscruffy
date: 2026-12-01
branch: main
cost: { minutes: 17, tokens: 144835 }
id: l-18601375
scope: repo
status: active
src: agent
touches:
  - tools/xdkenv.py
  - src/shared/fundamental/cThreadSyncEvent.h
  - src/shared/fundamental/cLog.cpp
  - src/shared/fundamental/Memory.h
---

## Decided
- XDK cl gets -GF in LTCG_FLAGS. Without it the compiler loads one base address for adjacent literals (L"w" and the banner in the cLog ctor) and reuses it; retail loads each literal on its own. Globally it changed no other match and matched ~cLog.
- cThreadSyncEvent(bool) and cMemoryBlock(void*, eMemCtorType) are __declspec(noinline): retail calls both out of line everywhere (8237A090, 82380BC0), while our small program inlined them into RetCommit*Event and into list::erase's deallocate.
- cLog::LogThread matches with `cLog* pLog = *it; iterator current = it; ++it; ... erase(current)` and FlipBuffers swapping through a temporary of the in buffer.

## Tried and ruled out
- OutputString's last word (sthx operand order in the copy loop): index, pointer-arithmetic, byte-offset, while-loop, temp-char and signed-index forms all give the same code. Swapping the compare to `avail > nLen` fixed the other two words.
- cLog ctor (31 words): only scheduling of the size store inside the inlined AllocateNormal differs. Size written as *2, <<1, sizeof first, FunMalloc instead of AllocateNormal and -Ob1 change nothing.
- AddNewLog: retail keeps list::_Insert out of line (823844B8) because _Incsize is inlined into it. `#pragma inline_depth(1)` also pushes push_back's end() out of line, so it is not the fix.

## Watch out
- Move `m_pInsertPoint = m_pInBuffer` after the second allocation in the cLog ctor; retail stores it last.

In the code: tools/xdkenv.py LTCG_FLAGS, src/shared/fundamental/cThreadSyncEvent.h, Memory.h (cMemoryBlock ctor), cLog.h FlipBuffers, cLog.cpp
