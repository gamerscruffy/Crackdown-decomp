---
title: "The +0x20 base of cNonGameBase looks like cScriptHost, not cSafeDeletable"
author: Gamerscruffy
date: 2026-12-02
branch: main
cost: { minutes: 19, tokens: 106462 }
id: l-576f58ab
scope: repo
status: active
src: agent
touches:
  - HANDOFF.md
  - src/shared/gameobjectmanager/cNonGameBase.h
---

## Decided
Treat the base subobject at cNonGameBase+0x20 as cScriptHost (script-handle target), to be confirmed when the cScriptHost module is decompiled.

## Watch out
Script glue subtracts 0x20 from the Lua userdata pointer, and the +0x20 vtable (820A15DC) has OnEvent at slot 2; the base destructor 8255CF80 sits in the cScriptHost address range. cNonGameBase.h still names that base cSafeDeletable.
In the code: src/shared/gameobjectmanager/cNonGameBase.h, vtable 820A15DC, retail 82399E88 (IsInsideAnyActivityVolume calls its slot 3).
