---
title: Cluster Ghidra C by normalized shape to mass-recover repeated functions
author: Gamerscruffy
date: 2026-12-02
branch: main
cost: { minutes: 36, tokens: 230833 }
id: l-f82e1144
scope: repo
status: active
src: agent
touches:
  - README.md
  - functions.csv
  - src/shared/core/ClassFactoryMakers.cpp
  - src/shared/core/TrivialVirtualClasses.cpp
  - tools/objdiff_map.txt
  - src/shared/core/LeafAccessors.cpp
  - src/shared/core/StraightLineThunks.cpp
  - src/shared/core/StraightLineThunks2.cpp
  - src/shared/core/ThunkWrappers.cpp
  - src/shared/fundamental/FunctorFactories.cpp
---

## Decided
Generate one TU per repeated shape (deleting dtors, cAllocator::allocate, functor factories, call thunks) and verify each with build.py; revert only the DIFF rows.
## Tried and ruled out
MakeNew factories (alloc + ctor) cannot be matched with either `if(!p) return 0; return ctor()` (tail call) or `if(p) p=ctor(); return p;` (merged epilogue): retail is 104 bytes.
## Watch out
Deleting-dtor thunks must call operator delete out of line via an extern sub_82381778 when retail does; LTCG inlines the defined one. Trivial virtual dtors need `??_G` lines in tools/objdiff_map.txt to be compared.
In the code: src/shared/core/DeletingDestructors.cpp, ClassFactoryMakers.cpp, TrivialVirtualClasses.cpp
