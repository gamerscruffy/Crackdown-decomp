---
title: "Retail's cNetRoleObject base is at +0x40 of cNonGameBase: the 0x34 base is 12 bytes, and calling its member through the derived pointer adds the offset without…"
author: Gamerscruffy
date: 2026-12-02
branch: main
cost: { minutes: 4, tokens: 18458 }
id: l-83b5d108
scope: repo
status: active
replaces: l-6b3de997
src: agent
touches:
  - src/shared/gameobjectmanager/cNonGameBase.h
  - src/shared/network/cNetRoleObject.h
---

## Decided
cNonGameBase's base at +0x34 is 0xC bytes in retail (vptr + 8 unknown bytes), so cNetRoleObject sits at +0x40. cNonGameBase.h now uses cRegisteredClassPadded (cRegisteredClass + 8 data bytes) as that base, and cNetRoleObject.h's first member sits at +0x08 (the compiler lays it behind an 8-byte vptr slot), giving sizeof 0x58. With that, cManagerBase::PreTickUpdate matches, and offsetof(cNonGameBase, m_pPrototype) stays 0x98 and sizeof 0x100.
Calling a base member through the derived pointer (`(*it)->ResetNetTickTime();`) adds the base offset without a null test, as retail does; a static_cast on a pointer or a dereferenced reference both emit the test.

## Tried and ruled out
A plain 8-byte non-polymorphic base placed after cRegisteredClass: the compiler lays polymorphic bases first, so it ends up after cNetRoleObject and the offset stays +0x38.

## Watch out
The 8 bytes' meaning is unknown; every absolute offset into cNetRoleObject now follows retail (e.g. +0x8C for its byte at +0x4C).
In the code: src/shared/gameobjectmanager/cNonGameBase.h, src/shared/network/cNetRoleObject.h, cManagerBase.cpp (PreTickUpdate).
