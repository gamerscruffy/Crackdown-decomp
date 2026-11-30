---
title: "Crackdown 1's localised string table is not Burn's cLocStringManager; its lookup passes the string ID as the bsearch key pointer"
author: Gamerscruffy
date: 2026-11-30
branch: main
cost: { minutes: 8, tokens: 153837 }
id: l-e6400401
scope: repo
status: active
src: agent
touches:
  - src/shared/fundamental/cString.h
  - src/shared/fundamental/cString.cpp
  - src/shared/fundamental/LocString.h
  - src/shared/fundamental/cLocalisedString.h
  - src/shared/fundamental/cLocalisedString.cpp
---

## Decided
- CD1 retail uses cLocalisedString (0x30: blob pointer, cString name, vector<cString*>), not Burn's map-based cLocStringManager. Burn's NLocString structs are a later format; CD1 entries are 6 bytes (u16 ID + unaligned u32 offset) and the entry count is at header +4, not +0x0c.
- Language 16 (eLastLanguage, the initial value of the global) means "localised text disabled": lookups return the ID formatted with L"%d", cached per ID in the vector.
- The string lookup reads the global instance instead of `this` (this is spilled, never used). Kept that way in the source.

## Watch out
- The bsearch key is the ID value cast to a pointer, not a pointer to the ID; the comparator (in LocString.cpp) casts the key back. Don't "fix" it into &id.
- The owner destructor at 8261AD78 calls the out-of-line Term() and then inlines the member destructors, so Term() itself never frees the vector storage or the name.
- 82382158..82382488 is cString.cpp (bounded printf wrappers), not cLocalisedString.cpp.

In the code: src/shared/fundamental/cLocalisedString.cpp, src/shared/fundamental/LocString.h, src/shared/fundamental/cString.cpp; retail 82381FF8 (lookup), 82382EC8 (comparator), 82BA9C6C (language global), 835D3C80 (instance).
