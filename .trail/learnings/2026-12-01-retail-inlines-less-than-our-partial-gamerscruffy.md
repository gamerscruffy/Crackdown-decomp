---
title: "Retail inlines less than our partial LTCG build, so cParser.cpp gets per-file /Ob1 instead of a global flag change"
author: Gamerscruffy
date: 2026-12-01
branch: main
cost: { minutes: 22, tokens: 165290 }
id: l-83958cef
scope: repo
status: active
src: agent
touches:
  - tools/build.py
  - tools/anchors.txt
  - src/shared/fundamental/cParser.cpp
  - src/shared/fundamental/Memory.cpp
  - src/shared/fundamental/Memory.h
---

## Decided
Retail is /Ox /GL (/Ob2) under LTCG, but its whole-program inlining (over the full game) left calls out of line that our small partial program inlines: cParser's Have* call Is* out of line even where Is* has one caller. A per-file override fixes it without touching the source: tools/tuflags.txt adds -Ob1 to shared/fundamental/cParser.cpp. Then cParser went 5 -> 15 of 18 matched.
Source shapes that matched: Is*/Have* use the early-return form (`if (m_eToken != X) return false; ...`); MustBe* is Have's body inlined into a bool flag then `if (!bOk) return false; return true;`; Burn's cParser::Is(const wchar_t*) is header-inline and must be written `0 == wcscmp(...)` (the `== 0` order costs one mr).
cMemoryBlock::Attributes() moved inline into Memory.h (retail inlines it everywhere).

## Tried and ruled out
Global /Ob1: 40 -> 46 matches (also UnRegisterThread, cLog::RetCommitEvent/RetCommittedEvent), but it cannot match ~cFileASync: retail auto-inlines the non-inline ~cFile there while 14 other callers call it out of line, which only /Ob2 does. Making ~cFile inline (header, or `inline` in cFile.cpp) or moving cFileASync into cFile.cpp did not fix it.

## Watch out
- Try tuflags -Ob1 for cThreadManager.cpp / cLog.cpp next (global /Ob1 matched UnRegisterThread and the two RetCommit*Event); check ~cFileASync and cLog::Term stay matched.
- Have(etToken, text) is specialised in retail (compares to constant 2): it is opted out of anchors, but it cannot match until its only caller (8239F178) is decompiled.
- Overloads with the same csv name need tools/objdiff_map.txt (mangled -> address), or pediff compares the wrong one.

In the code: tools/tuflags.txt, tools/build.py tuflags(), tools/objdiff_map.txt, tools/anchors.txt, src/shared/fundamental/cParser.*, Memory.h
