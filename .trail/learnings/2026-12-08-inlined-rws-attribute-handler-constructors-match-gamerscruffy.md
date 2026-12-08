---
title: Inlined RWS attribute handler constructors match only when the base zeroes its GUID through a Clear() call
author: Gamerscruffy
date: 2026-12-08
branch: main
cost: { minutes: 23, tokens: 112098 }
id: l-dc4ef894
scope: repo
status: active
src: agent
touches:
  - src/shared/activitymanager/persistence/cPersistenceProfile.h
  - tools/objdiff_map.txt
  - functions.csv
  - src/shared/rws/attributes.h
  - docs/BLOCKED.md
  - HANDOFF.md
---

## Decided
CAttributeHandler's inline default constructor zeroes the instance GUID by calling an inline RWSGUID::Clear() (CD2's shape), not by assigning the four words in the body. With that shape, a MakeNew that inlines a derived constructor stores +0x04..+0x14 in order and the derived vtable last, as retail does.

## Tried and ruled out
- Chained assignment (`a = b = c = d = 0`): stores came out in reverse order (+0x14 first).
- Four separate assignments in the body: right order, but the derived vtable was stored first instead of last.
- An empty user constructor on the derived class, or value-initialising it in the new expression (`new(...) T()`): no change.

## Watch out
MakeNew functions defined inline in a class are compiled as inline ("f i" in the map), so pediff only compares them once tools/objdiff_map.txt maps the mangled name to the retail address. Do not map functions that have no .pdata/no functions.csv row: pediff crashes with a KeyError on the size lookup.

In the code: src/shared/rws/attributes.h (CAttributeHandler(), RWSGUID::Clear). Matches: cPersistenceProfile 821383C8, cDemoSettings 82350870, cAudioLogicRWSScriptObjectInterface 82264138. The remaining "Profile MakeNew" functions in docs/BLOCKED.md follow the same pattern.
