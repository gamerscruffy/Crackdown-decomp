---
title: Writing the body of a previously external function can un-match its callers
author: Gamerscruffy
date: 2026-12-21
branch: main
cost: { minutes: 136, tokens: 1167155 }
id: l-2003ba36
scope: repo
status: active
src: agent
touches:
  - work/repl.py
  - functions.csv
  - src/shared/camera/cVirtualCamera.cpp
  - HANDOFF.md
  - src/shared/xuifrontend/Screen/XUIFE_S_cScreen.cpp
  - src/shared/live/utility/XL_SingletonInstances.cpp
  - src/shared/fundamental/cPool.h
  - src/shared/fundamental/Memory.h
  - src/shared/physics/cWaterZone.cpp
---

## Decided
When a full build's match count drops after adding bodies for `sub_` functions that were only declared before, mark the new body `__declspec(noinline)`.
## Watch out
`/GL` + `/LTCG` can inline the new body across translation units into small callers that matched while it was external. The drop is silent: `functions.csv` rows matched at HEAD show no change in `git diff`, only the build totals move.
In the code: `sub_8228B440` in `src/shared/camera/cVirtualCamera.cpp` un-matched `ConsoleCmd_isocam` and `ConsoleCmd_attogocam` (40 B became 128 B) until marked noinline.
