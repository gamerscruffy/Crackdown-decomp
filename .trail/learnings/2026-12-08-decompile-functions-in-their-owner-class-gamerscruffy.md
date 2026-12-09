---
title: Decompile functions in their owner class with real types; no placeholder stand-ins or address-named functions
author: Gamerscruffy
date: 2026-12-08
branch: main
cost: { minutes: 1, tokens: 5040 }
id: l-797f6a76
scope: repo
status: active
src: agent
touches:
  - docs/BLOCKED.md
  - src/shared/script/ScriptMethodExposures.cpp
---

## Decided
The user ruled that functions are worked on directly in their owner class's own source file, with real types and names. Matching through stand-in classes and address-named functions is no longer done, even though it was faster: it leaves unresolved targets and a backlog of functions to move that nothing tracks.

## Watch out
The earlier exposure learnings (base-class name, per-vtable return types) still describe what the compiler needs. Apply them with the real classes, not stand-ins. If the owner is unknown, find it (vtable, script type registration, callers, strings) or leave the function todo and log it in docs/BLOCKED.md.
In the code: rule "No placeholder stand-ins" in .claude/CLAUDE.md; legacy files src/shared/script/ScriptMethodExposures.cpp and src/shared/fundamental/FunctorFactories.* take no new functions.
