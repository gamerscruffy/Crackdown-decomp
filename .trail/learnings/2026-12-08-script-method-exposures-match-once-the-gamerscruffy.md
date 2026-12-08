---
title: Script method exposures match once the name lives in a base class and the functor holds a typed member pointer
author: Gamerscruffy
date: 2026-12-08
branch: main
cost: { minutes: 18, tokens: 126151 }
id: l-34cc287c
scope: repo
status: active
replaces: l-bdd475a2
src: agent
touches:
  - src/shared/script/cScriptMethodTable.h
  - src/shared/script/ScriptMethodExposures.cpp
  - HANDOFF.md
---

## Decided
The per-class script method exposure virtuals (vtable +4 of a script type registration; CD2 calls them cScriptTypeRegistrar<T>::RegisterMethods) MATCH when the 0x10 exposure object is modelled as: a base holding the name (base ctor), and a derived template holding a typed member function pointer, under #pragma pack(4). The base split is what gives retail's store order (name before vtable); the typed member pointer (not an unsigned long long copy) is what gives retail's register use (zero kept in r31, table in r30).
The exposed method's class must be multiply derived: retail copies an 8-byte member pointer (function + this adjustor). A stand-in target with one base gives a 4-byte pointer and a 140/160 diff; give stand-ins two bases.
The 3-int functor factory shape (MakeFunctor_*) still matches as one flat struct; the named-self ones store their first field before the vtable too, so they got the same base split.

## Tried and ruled out
Before this, 821655E8 stayed 148/160 with a flat struct copying the pointer as unsigned long long (3 variants). __multiple_inheritance on a stand-in with no bases is a compile error (C2292).

## Watch out
cFunctorFactory.h line numbers pick the overload: 0x38 non-const no-arg, 0x3E const one-arg, 0x70 const no-arg returning a class by value; each has its own (folded) vtable.
In the code: src/shared/script/cScriptMethodTable.h (sScriptMethodBase, sScriptMethod, sScriptConstMethod, sScriptConstMethod0), src/shared/script/ScriptMethodExposures.cpp.
