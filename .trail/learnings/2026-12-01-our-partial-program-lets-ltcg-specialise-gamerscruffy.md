---
title: "Our partial program lets LTCG specialise functions retail could not, so every function is linked as externally referenced"
author: Gamerscruffy
date: 2026-12-01
branch: main
cost: { minutes: 17, tokens: 169035 }
id: l-6006b8d0
scope: repo
status: active
src: agent
touches:
  - functions.csv
  - src/shared/fundamental/cFile.cpp
  - src/shared/fundamental/cLog.cpp
  - tools/anchors.txt
  - tools/build.py
  - tools/ourasm.py
  - tools/pediff.py
  - src/shared/fundamental/cFile.h
  - src/shared/fundamental/cSpew.cpp
  - src/shared/fundamental/Memory.h
---

## Decided
build.py passes /INCLUDE:<mangled> for every non-inline function of ours (read from the previous link's map). With only a fraction of retail's callers present, LTCG otherwise folded constant arguments and dropped tests (FunFree lost its null check and ctorType; FunMalloc became a 5-instruction tail call; cThreadSyncEvent's bool became li 0). Retail has callers everywhere, so the function stays general. Anchoring all functions broke no existing match and fixed FunFree, FunMalloc, the cThreadSyncEvent ctor.

## Watch out
- If retail's body shows a function WAS specialised (all real callers pass one constant), opt it out with "-mangled" in tools/anchors.txt.
- The first build after a clean has no map, so anchors only apply from the second link.
- pediff false negatives fixed this session: lis-register state now follows forward branches, and the (0, __CxxFrameHandler, funcinfo) words that precede the NEXT function's start (Xenon EH prefix) are stripped from our tail. Before, ~cFile/~cFileASync/RetIDList looked different but were identical.

In the code: tools/build.py anchors(), tools/anchors.txt, tools/pediff.py compare()/main()
