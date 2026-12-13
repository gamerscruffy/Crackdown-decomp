---
title: "A short function that should save registers across a call needs the real callee in the build, not a stand-in"
author: Gamerscruffy
date: 2026-12-13
branch: main
cost: { minutes: 2, tokens: 18451 }
id: l-a4348621
scope: repo
status: active
src: agent
touches:
  - work/pn/fb.py
  - HANDOFF.md
  - work/families.py
  - work/externs.py
  - src/shared/script/ScriptGlue.cpp
  - src/middleware/lua/lapi.c
  - src/shared/fundamental/cParser.cpp
  - src/shared/commandprocessor/cConsoleCommand.cpp
  - src/shared/commandprocessor/cCommandProcessor.h
---

## Decided
Script glue kept arguments in volatile registers across the Lua userdata call. Retail knows that callee's register use (whole-program optimisation) but did not inline it, so call the real function and mark it noinline.
In the code: src/shared/script/ScriptGlue.cpp calls lua_touserdata; __declspec(noinline) in src/middleware/lua/lapi.c. Gained 26 matches.
## Watch out
Placeholder externs for functions already implemented cause the same kind of diff; work/externs.py lists them.
