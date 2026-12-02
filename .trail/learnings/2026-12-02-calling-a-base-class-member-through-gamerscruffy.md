---
title: Calling a base-class member through a derived pointer adds the base offset without a null test; the cNetRoleObject base is at +0x40 in retail
author: Gamerscruffy
date: 2026-12-02
branch: main
cost: { minutes: 33, tokens: 213479 }
id: l-6b3de997
scope: repo
status: active
src: agent
touches:
  - src/shared/gameobjectmanager/cManagerBase.cpp
  - HANDOFF.md
  - src/shared/fundamental/cLog.cpp
---

## Decided
In the manager tick handlers, retail adds the +0x40 offset of cNonGameBase's cNetRoleObject base without a null test. Writing the call as a member call through the derived pointer, `(*it)->ResetNetTickTime();`, reproduces that (cManagerBase::PreTickUpdate went from a 12-byte diff to the same size, 1 word differing). An explicit static_cast on a pointer or on a dereferenced reference both emit the null test.

## Watch out
The one remaining word is a real layout bug: our cNonGameBase puts the cNetRoleObject base at +0x38, retail at +0x40. Retail's vtable stores at 0x18, 0x20, 0x34 and 0x40 mean the base at +0x34 is 0xC bytes there (ours: cRegisteredClass, 4 bytes). sizeof(cNonGameBase) is 0x100 and m_pPrototype is at 0x98 in both, so something earlier is shifting. Do not change it blindly: other matched functions depend on the current layout.
In the code: src/shared/gameobjectmanager/cManagerBase.cpp (PreTickUpdate), cNonGameBase.h, HANDOFF.md.
