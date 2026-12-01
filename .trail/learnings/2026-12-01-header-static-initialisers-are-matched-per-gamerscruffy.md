---
title: Header-static initialisers are matched per copy by repeating their name in the objdiff map
author: Gamerscruffy
date: 2026-12-01
branch: main
cost: { minutes: 31, tokens: 256919 }
id: l-84a1b940
scope: repo
status: active
src: agent
touches:
  - tools/pediff.py
  - tools/build.py
  - tools/objdiff_map.txt
---

## Decided
- Header statics (one dynamic initialiser per including TU, same mangled name) are matched by listing the name once per retail copy in tools/objdiff_map.txt; pediff assigns our k-th copy (by address) to the k-th listed address. Copies are identical apart from their data target, so the pairing order does not change results.
- A TU owns the header-static initialisers that precede its own (named) initialisers in the 82AF-82B5 block; the survey of all 646 is in docs/header_statics_survey.txt.
- Debug console callbacks (void(void*, wchar_t*)) registered through 82321728 are named ConsoleCmd_<command>; most are template shapes and are generated.
## Tried and ruled out
- Keying objdiff_map by object file: the LTCG link map reports every symbol as "CIL library: CIL module", so there is no per-object info.
## Watch out
- build.py passes /INCLUDE anchors in the response file: on the command line they overflowed the 32k Windows limit (WinError 206).
- The toggle-with-two-messages shape (12 phys* commands) stays 4 bytes long: retail tests the unmasked !flag, ours re-masks the bool.
In the code: tools/pediff.py (MULTI), tools/build.py link(), src/shared/ai/aiconstants.h, src/shared/graphicaldebug/console.h
