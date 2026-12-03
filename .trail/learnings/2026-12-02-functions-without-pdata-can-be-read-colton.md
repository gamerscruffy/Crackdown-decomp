---
title: Functions without .pdata can be read with the disassembler directly; fn.py shows the wrong function for them
author: Colton
date: 2026-12-02
cost: { minutes: 1, tokens: 0 }
id: l-c78cc77c
scope: repo
status: active
src: agent
touches:
  - tools/ppcdis/target/release/ppcdis.exe
  - orig/default.pe
  - src/shared/gameobjectmanager/cGameObjectManager.cpp
---

## Decided
For helpers that have no .pdata row (e.g. the factory-index and spawnable-class lookups next to the game object manager), disassemble from the address with the ppcdis tool instead of fn.py.

## Tried and ruled out
- fn.py 0xADDR on such an address prints the enclosing earlier function, which looks plausible but is the wrong code.

## Watch out
Ghidra's parameter lists for these functions can be off by one (r3 is `this`; a member that ignores `this` and reads the global still spills r3). Check the asm prologue before deciding static vs member.
In the code: tools/ppcdis/target/release/ppcdis.exe orig/default.pe 0xADDR; src/shared/gameobjectmanager/cGameObjectManager.cpp.
