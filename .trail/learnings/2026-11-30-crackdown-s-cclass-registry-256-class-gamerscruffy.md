---
title: "Crackdown's cClass registry: 256 class bits, child is the first argument of cInheritanceRegistrar, and lookups return a constant null class"
author: Gamerscruffy
date: 2026-11-30
branch: main
cost: { minutes: 9, tokens: 207825 }
id: l-df071753
scope: repo
status: active
src: agent
touches:
  - src/shared/fundamental/cQPool.h
  - src/shared/fundamental/cQList.h
  - src/shared/fundamental/cHashTable.h
  - src/shared/fundamental/cVector.h
  - src/shared/fundamental/cClass.h
  - src/shared/fundamental/cClass.cpp
  - src/shared/fundamental/cLog.h
  - src/shared/fundamental/cFileASync.h
  - src/shared/fundamental/cFileASync.cpp
  - functions.csv
---

## Decided
- Retail cClass is 0x54 (Burn 0x5c): CD1 has eMaxBitID 256 (32 bytes of parent bits), not Burn's 320. The two vectors are m_Parents (+0xc) and m_Children (+0x1c); the static initialisers (e.g. 82AF9540) push the parent into the child's +0xc vector, so cInheritanceRegistrar(child, parent) and right-to-left argument evaluation explain why retail fetches the parent class first.
- Name lookups go name -> ID (cHashTable<const char*, unsigned, 10, 1024, cstrhash FNV-1, cstrequal>) -> cClass* (std::map). Both are function-local statics; failure returns the null class at 82C3E470 (ID -1, name "").

## Watch out
- 82C3E3F0 is the first word (int 0) of a shared constants block (0,1,2,100, 0.f,1.f,...). RecursivelyAddParent reloads it as its loop start, so it must stay an extern variable (g_nZero), not a literal 0.
- cQList::AddHead (82713328) and the hash ctor (823835A8) are leaf functions without .pdata, so they have no functions.csv rows.

In the code: src/shared/fundamental/cClass.cpp, cHashTable.h, cQList.h, cQPool.h, cVector.h.
