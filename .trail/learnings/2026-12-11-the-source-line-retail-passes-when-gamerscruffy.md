---
title: The source line retail passes when registering a script function gives its parameter count
author: Gamerscruffy
date: 2026-12-11
branch: main
cost: { minutes: 1, tokens: 0 }
id: l-11acf76b
scope: repo
status: active
src: agent
touches:
  - src/shared/script/exposure/cFunctorFactory.h
---

## Decided
Read the script function's parameter count from the line number retail passes to the allocator in the registration code, because the function body never reads unused trailing parameters, so its registers undercount them.

## Tried and ruled out
Declaring only the three arguments the ambient VFX spawn functions read, because that is all the assembly shows; the registration function then failed to match, with two words differing in the line number. Adding two unused parameters restored the match.

## Watch out
A float parameter uses up an integer register slot too, otherwise later arguments are read from the wrong register.

In the code: src/shared/script/exposure/cFunctorFactory.h (lines 0xA2 for none up to 0xC0 for five), src/shared/vfx/cAmbientVFXManager.h
