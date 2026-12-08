---
title: Calls to the shared out-of-line functor factories get inlined by link-time codegen unless declared noinline
author: Gamerscruffy
date: 2026-12-08
branch: main
cost: { minutes: 8, tokens: 45238 }
id: l-3b5fb651
scope: repo
status: active
src: agent
touches:
  - HANDOFF.md
  - README.md
  - functions.csv
  - src/shared/fundamental/FunctorFactories.cpp
  - src/shared/fundamental/FunctorFactories.h
  - src/shared/script/ScriptMethodExposures.cpp
  - src/shared/script/cScriptMethodTable.h
  - work/expose_gen4.py
---

## Decided
Retail always calls the shared functor factories out of line, so their declarations carry __declspec(noinline). This changes nothing in the factories' own code (all 106 still match).

## Tried and ruled out
Plain declarations: LTCG inlined the static (owner, name, function) factories into the callers, so the callers grew by 56-152 bytes and stopped matching. The member factories, which take the 64-bit method pointer, happened not to be inlined.

## Watch out
Member factories take the 8-byte member function pointer as one __int64. Converting it through a union gives retail's stw/stw/ld sequence.
In the code: src/shared/fundamental/FunctorFactories.h; MethodPayload in src/shared/script/ScriptMethodExposures.cpp.
