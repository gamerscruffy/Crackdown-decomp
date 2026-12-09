---
title: XUI class registration code belongs in its own xui folder and builds size-optimized
author: Gamerscruffy
date: 2026-12-09
branch: main
cost: { minutes: 20, tokens: 156288 }
id: l-89827b0a
scope: repo
status: active
src: agent
touches:
  - functions.csv
  - src/xui/XuiClassRegister.cpp
  - tools/objdiff_map.txt
  - tools/tuflags.txt
  - src/middleware/kynapse/ClassRegistrar.h
---

## Decided
The XUI runtime is a statically linked XDK library, but its XDK import libraries expose the real names (Xui::CXuiClassBase<XuiXxxElement>), so its wrappers are written as a template with those names and matched from source. Size optimisation is needed: default flags differ only in the compare register.
## Tried and ruled out
Putting the source under a folder named xdk: the ignore rule for the XDK silently drops it from commits.
## Watch out
The element method factories (create, destroy, message proc) are the same template and small; every element class needs a common base holding the handle before the template compiles.
In the code: src/xui/XuiClassRegister.cpp, tools/tuflags.txt (/Os), tools/objdiff_map.txt; symbol names found in xdk/lib/xbox/xuirunltcg.lib.
