---
title: "cManagerBase is the game object manager's per-class factory (Burn's cGOMFactory), not a separate manager"
author: Gamerscruffy
date: 2026-12-02
branch: main
cost: { minutes: 30, tokens: 255276 }
id: l-77d34edb
scope: repo
status: active
src: agent
---

## Decided
Retail's cManagerBase (class ID 1949478750, size 0x44) is Burn's GOM::cGOMFactory: the allocation in InitMemoryBlocks 8239ABA8 carries the path cManagerBase.cpp (line 0x160), its object layout ends at +0x44 with the memory block list vector, and its functions (8239A198..8239B3B0) follow cManagerBase::RetClass. cLimboListManager (size 0x54) derives from it (inheritance registrar 82B21A18). The GOM keeps these objects in m_Factories; the GOM's own functions say "factory" only because that is Burn's name.
cMemoryBlock {bool bFree; void* pMemory} and cMemoryBlockList (CD1: 0xC bytes, +0 block array, +4 count) follow Burn.
The first vtable slots are RetClass/IsA (+0/+4), then the destructor at +8 (not +0), Init, Term, InitMemoryBlocks (+0x14), the tick handlers at +0x18/+0x1C/+0x20/+0x24, Spawn +0x28, DeleteGameObject +0x30, RegisterGameObject +0x3C, UnRegisterGameObject +0x40, GetMemoryBlock +0x44.

## Tried and ruled out
Naming the class cGOMFactory in GOM:: (the previous layout): no retail string supports it and the matched RetClass is the global cManagerBase.

## Watch out
The files cGOMFactory.h/.cpp are now empty legacy stubs; delete them.
In the code: src/shared/gameobjectmanager/cManagerBase.{h,cpp}, cLimboListManager.cpp, GOMManager.h (m_Factories).
