---
title: Retail bodies can ignore their arguments because LTCG folded constants in; recover the signature from the caller
author: Gamerscruffy
date: 2026-11-30
branch: main
cost: { minutes: 10, tokens: 225284 }
id: l-2ac6d0db
scope: repo
status: active
src: agent
touches:
  - src/shared/fundamental/Memory.h
  - src/shared/fundamental/cParser.h
  - src/shared/fundamental/cThreadSyncEvent.h
  - src/shared/fundamental/cThread.h
  - src/shared/fundamental/cLog.h
  - src/shared/fundamental/Timers.h
  - src/shared/fundamental/cSpew.h
  - src/shared/fundamental/cSpew.cpp
  - src/shared/fundamental/Fundamental.cpp
---

## Decided
- Retail 82377278 looks like `void f(void)` but is Burn's FundamentalInit(bool, const wchar_t*, const wchar_t*): the only caller (Core.cpp 823225C0) loads r3=1, r4=L"D:\\", r5=L"" and LTCG propagated those constants into the body. Same for every cSpew member (they read G_Spew at 8306F450 instead of r3) and RemoveCrashHandler (handler constant 825604B0). Always check the call site before declaring a retail function parameterless.
- The object at 8306F450 (right after G_Fundamental) is G_Spew, retail's 0x30-byte cSpew from cSpew.cpp: a std::vector<std::wstring> category inclusion list at +0, the crash-handler vector at +0x10, cLog* m_pLog at +0x2c. Burn's cSpew (0x1c) lacks the inclusion list.
- 82377DC0 is Burn's cSpew::Default_SpewHandler (exact 7-argument signature) and 82377CD0 is ShowSpewDialog (Final: commit logs + run crash handlers for ev_ASSERT/ev_EXCEPTION).

## Watch out
- Two wide string types exist. cString (cAllocator, _Tidy 8213BFF8) frees with cMemoryBlock(p, 0); std::wstring (std::allocator -> inlined global operator delete, _Tidy 8231CB90, ctor 8231D5C0) frees with cMemoryBlock(p, 1 = eMemCtorType_New). A call to 8231D5C0 on a cString's c_str() means a std::wstring temporary, e.g. a parameter typed const std::wstring&.

In the code: src/shared/fundamental/Fundamental.cpp (FundamentalInit), cSpew.h/.cpp
