---
title: "The 8208ABE0 vtable class is cCharacterMotion, owner of 822B7A50-822BBEB0"
author: Gamerscruffy
date: 2026-12-27
branch: main
cost: { minutes: 6, tokens: 80810 }
id: l-8a74ca37
scope: repo
status: active
src: agent
touches:
  - src/shared/character/cCharacterMotion.cpp
---

## Decided
The class with vtable 8208ABE0 (ctor 822B7A50, 16+ small methods 822BB180..822BBEB0) is cCharacterMotion: its StaticCreateClass is 822B79A8 (size 0x1080), it derives cDynamicBody, and cCwCharacter base dtor 822B8B58 installs the same vtable. Its methods go in cCharacterMotion.cpp.

## Watch out
In the code: cCharacter.cpp already holds some cCharacter virtual slots in 822B92F8..822BB548. Functions at 822B5700..822B76A8 precede StaticCreateClass and are still unowned.
