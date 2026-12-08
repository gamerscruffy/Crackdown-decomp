---
title: Static script function exposures match with an abstract intermediate base and one instantiation per retail vtable
author: Gamerscruffy
date: 2026-12-08
branch: main
cost: { minutes: 18, tokens: 118597 }
id: l-746022d6
scope: repo
status: active
src: agent
touches:
  - work/expose_gen3.py
  - src/shared/script/cScriptMethodTable.h
  - src/shared/script/ScriptMethodExposures.cpp
---

## Decided
Static-function exposures (second list at table +0x18, cFunctorFactory.h lines 0xA2/0xA8/0xAE/0xB4/0xBA/0xC0 = 0..5 args) store owner (table +4) at +8 and the function at +0xC. They match only when owner/function are set in an abstract intermediate base ctor, so the final vtable store comes last (retail lis order: name, function, vtable). Multi-arg member overloads use lines 0x44 (2 args), 0x4A (3), 0x56 (5).

## Tried and ruled out
A single template with owner/function in the most-derived class: lis for the vtable is scheduled before the function (4 words differ per entry). Stand-ins all returning void: every entry shares one instantiation, the compiler CSEs the vtable address and the function shrinks by 8 bytes.

## Watch out
Give each static stand-in a return type keyed by the retail exposure vtable (sExposedRet_<vtable>*), so distinct retail vtables stay distinct instantiations.
In the code: src/shared/script/cScriptMethodTable.h (sScriptFunctionBase/sScriptFunction, m_Functions), src/shared/script/ScriptMethodExposures.cpp (CreateFunction overloads); generator work/expose_gen3.py.
