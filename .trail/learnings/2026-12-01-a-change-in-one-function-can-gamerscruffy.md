---
title: "A change in one function can stop LTCG inlining elsewhere; fix by pinning what retail keeps out of line, not by reverting"
author: Gamerscruffy
date: 2026-12-01
branch: main
cost: { minutes: 23, tokens: 184326 }
id: l-c842a1ba
scope: repo
status: active
src: agent
touches:
  - src/shared/fundamental/cSpew.cpp
  - src/shared/fundamental/cParser.h
  - tools/anchors.txt
---

## Decided
Inlining cParser::HaveString/IsString into cSpew::LoadInclusions (retail does) made three unrelated matched functions regress: LexState::operator= stopped inlining Copy, ??_GcThread stopped inlining ~cThread, and BuildLogfileName stopped inlining the stream's vbase dtor. Each was fixed by making our inlining match retail's own evidence: __forceinline where retail has no separate copy (LexState::Copy, ~cThread), __declspec(noinline) where retail has an out-of-line function (~basic_cStringStream1024 = 8231BE00, ~cLexer, SpewString, ShowSpewDialog, std::transform 82385D78, vector<wstring>::_Destroy 82386368).
## Tried and ruled out
Reverting single pins (transform, _Destroy, ~cLexer, the anchor opt-out) or a global -Ob change did not explain it; the regressions came only from the bigger LoadInclusions body. Map-based anchor hysteresis was also ruled out (a stashed baseline built from the same map matched).
## Watch out
- After any matching session run `build.py --all` and check every row csv marks `matched` still matches; regressions show up far from the edited file.
- cSpew members called only from game code (RemoveCrashHandler <- 823238A8, Default_SpewHandler/ShowSpewDialog <- 82320CE8) cannot match until those callers exist: retail folds this=G_Spew there.
In the code: src/shared/fundamental/cSpew.cpp/.h, cParser.h (HaveString_Inlined), cLexer.h, cThread.cpp, cStringStream.h, tools/anchors.txt
