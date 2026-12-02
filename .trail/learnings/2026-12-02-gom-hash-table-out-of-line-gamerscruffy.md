---
title: GOM hash table out-of-line instances match only with Insert/Erase kept out of line and the pool/list unlink inlined
author: Gamerscruffy
date: 2026-12-02
branch: main
cost: { minutes: 44, tokens: 489534 }
id: l-4ea62599
scope: repo
status: active
src: agent
touches:
  - src/shared/fundamental/cHashTable.h
  - tools/objdiff_map.txt
  - HANDOFF.md
  - src/shared/gameobjectmanager/GOMManager.h
---

## Decided
The prototype tables of the game object manager (GUID- and name-keyed cHashTable, 2048 nodes, 1024 buckets) are compiled out of line in retail: Insert/Erase/begin/postfix ++ are __declspec(noinline) in cHashTable.h, while cQList::RemoveNode and cPoolBase::ReturnOne are __forceinline (retail Erase is 368/380 bytes with both inlined). With that, the name table Insert/Erase and the GUID Erase byte-match.
The spawn function table accessor (823935F8) is a function-local static and matches.

## Tried and ruled out
Defining the cProtoRegistrar constructor (82393670) in cProtoRegistrar.cpp: LTCG inlines it into the 73 registrar initialisers and un-matches 71 of them. Left todo.
Using `this->` instead of the global in RegisterPrototype/UnRegisterPrototype: retail loads the global (and still spills r3 to its home slot), ours then keeps this in a register: worse.

## Watch out
Retail passes the same cNonGameBase pointer through a pointer cast to the +0x40 base (cNetRoleObject) in the factory tick without a null test; a static_cast on a pointer or a reference both emit the test (cGOMFactory::PreTickUpdate differs by 12 bytes).
In the code: src/shared/fundamental/cHashTable.h, cQList.h, cQPool.h, src/shared/gameobjectmanager/cProtoRegistrar.cpp, tools/objdiff_map.txt (4 GOM table instances added).
