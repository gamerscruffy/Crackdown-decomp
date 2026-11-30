---
title: Leaf functions without unwind data are reported as the previous function by the lookup tool
author: Gamerscruffy
date: 2026-11-30
branch: main
cost: { minutes: 3, tokens: 88817 }
id: l-6b83ad4f
scope: repo
status: active
src: agent
touches:
  - tools/fn.py
  - src/shared/fundamental/Memory.cpp
---

## Watch out
- fn.py looks addresses up by .pdata ranges, so a leaf function without .pdata (e.g. retail 82380BC0, cMemoryBlock's pointer constructor) is reported as the function before it. When fn.py names a different start address than the one asked for, disassemble the address itself with ppcdis and a count.

## Decided
- Retail 823807D0 (provisional MemoryManager_HeapLock) matches Burn's cAllocationTypeSize::Instance(): a lazily built singleton whose first member is the Doug Lea heap lock (Mutex, 0x1c bytes). Rename it when the memory manager is decompiled.

In the code: tools/fn.py, src/shared/fundamental/Memory.cpp
