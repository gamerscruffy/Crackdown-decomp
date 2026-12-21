---
title: Stand-in container element types are only safe when retail copies elements as plain data
author: Gamerscruffy
date: 2026-12-21
branch: main
cost: { minutes: 1, tokens: 0 }
id: l-631a816b
scope: repo
status: active
src: agent
---

## Decided
Container instantiations in `src/shared/core/StdVectorReserve.cpp` (vector reserve, list insert, map head setup) with plain-struct element stand-ins are registered as functional only when the retail body just moves words.
## Tried and ruled out
Matching on memory type and element size alone: several retail copies write a vtable into each element or bump a reference count while copying, so a plain struct behaves differently. Those were put back to todo.
## Watch out
Check each retail body for a rodata address stored into the element, an indirect call, or a count increment before registering.
In the code: src/shared/core/StdVectorReserve.cpp
