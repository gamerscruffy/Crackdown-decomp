---
title: "Retail's list insert inlines the size check but keeps the length_error throw helpers out of line, and a few small functions only match without LTCG"
author: Gamerscruffy
date: 2026-12-01
branch: main
cost: { minutes: 26, tokens: 198844 }
id: l-75241209
scope: repo
status: active
src: agent
touches:
  - src/shared/fundamental/cThread.cpp
  - src/shared/fundamental/cLog.cpp
  - tools/tuflags.txt
  - tools/objdiff_map.txt
  - src/shared/fundamental/cString.cpp
  - src/shared/fundamental/cString.h
  - src/shared/fundamental/cFile.cpp
  - src/shared/fundamental/cHashTable.h
  - src/shared/fundamental/cRandManager.cpp
---

## Decided
- cString's number constructors (821E8C20, 821E8C80) match only compiled without /GL: under LTCG our build gives them a 0x80 frame with a dead 16-byte slot, retail has 0x70. They live in their own file with /GL- in tools/tuflags.txt.
- list<cLog*>::_Insert pinned noinline in cLog.cpp (like cRandManager's list<cRandGen*> copy) matched cLog::AddNewLog.
- cHashTable::Insert matches when the bucket is indexed twice (m_aLists[nReduced].GetHead() / .AddHead()) instead of through a `ListType&` local.
- cMultiThreadingObject::TryWaitOn: valid-handle branch first and `(x == WAIT_OBJECT_0) ? true : false` (no clrlwi).
- Unmapped functional rows: cStringc(const cString&) and the list-node cAllocator::allocate were free matches once named in objdiff_map.txt.

## Tried and ruled out
- list<T*>::_Insert (82384160, 823844B8): retail inlines _Buynode and _Incsize, and within the throw inlines length_error's ctor and ~basic_string, but calls basic_string(const char*), exception::_Raise, logic_error ctor/dtor out of line. Writing _Incsize out inlines all of them; -Ob1 on the file is worse (332 bytes); #pragma inline_depth(0) with a hand-written body gets close but cannot inline the length_error ctor. Left as the stock body.
- cString/cAllocator: making cAllocator's copy ctor trivial did not remove the number constructors' dead stack slot.
- ThreadEntry TLS offset: a placeholder __declspec(thread) array before t_nThreadID is dropped by LTCG (unreferenced), so the offset stays 4.
- LockAccessToThreads: initialiser list or local temporaries for the handle array do not change retail's load-load-store-store order.

## Watch out
- cParser::InitString needs cLexer::InitString __forceinline; the last word is retail passing the cString temporary's ctor return value (mr r4,r3) to push_back rather than recomputing its address. push_back(pText), a named local and a cast all give addi.

In the code: tools/tuflags.txt, src/shared/fundamental/cStringNumCtors.cpp, cLog.cpp, cHashTable.h, cMultiThreadingObject.cpp, cLexer.h, tools/objdiff_map.txt
