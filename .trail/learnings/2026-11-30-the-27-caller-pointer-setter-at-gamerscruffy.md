---
title: The 27-caller pointer setter at 8237DAB8 is not the safe-deletable pointer
author: Gamerscruffy
date: 2026-11-30
branch: main
cost: { minutes: 1, tokens: 10727 }
id: l-a6e55a7f
scope: repo
status: active
src: agent
touches:
  - HANDOFF.md
  - functions.csv
  - src/shared/fundamental/Memory.cpp
  - src/shared/fundamental/Memory.h
  - src/shared/fundamental/dlmalloc.cpp
  - src/shared/fundamental/dlmalloc.h
---

## Tried and ruled out
Matching 8237DAB8 to Fun_Runtime::cSafeDeletablePointer<T> (csafedeletablepointer.h, the old handoff's guess). Burn's PDB gives that class as a cLinkedListItem with m_pPtr at +0xc and a vtable. 8237DAB8 works on a plain one-word holder: the pointer is at +0, with no list links.
Burn's Fun_Runtime has no other pointer, ref or handle class (pdb_types --list over Fun_Runtime::c*Pointer|Ptr|Ref|Handle|Observ|Watch|Link only finds cSafeDeletablePointer, its Base, and cLinkedListItem).

## Watch out
Its behaviour: bool Set(T* p). If p equals the stored pointer it returns false. Otherwise it calls old->vf[1](old, holder), stores p, calls p->vf[0](p, holder), and returns true. So the pointee registers the holder (Add/Remove of observer-style slots at vtable 0/4). Name it from a caller's class, not from Fun_Runtime.

In the code: caller cEquipment 82353BF8 calls it with (obj+0x480, obj->vf[0x468]()).
