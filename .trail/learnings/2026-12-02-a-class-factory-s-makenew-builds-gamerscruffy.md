---
title: "A class factory's MakeNew builds the prototype, and writing it beside the prototype constructor breaks its match"
author: Gamerscruffy
date: 2026-12-02
branch: main
cost: { minutes: 30, tokens: 104109 }
id: l-867c6fc7
scope: repo
status: active
src: agent
touches:
  - HANDOFF.md
  - src/shared/fundamental/cRegisteredClass.h
  - src/shared/fundamental/result.h
  - src/shared/gameobjectmanager/GOMManager.h
  - src/shared/gameobjectmanager/cNonGameBase.cpp
  - src/shared/gameobjectmanager/cNonGameBase.h
  - src/shared/gameobjectmanager/cObjectPrototype.h
  - src/shared/network/cNetRoleObject.h
  - src/shared/rws/attributes.h
  - src/shared/rws/eventhandler.h
---

## Decided
The retail MakeNew registered for a GOM class allocates and constructs that class's prototype (not the object). Its owner stays in the legacy makers file until the prototype constructor is kept out of line.
The retail Init/Term-style virtuals return a status through a hidden pointer in r3 with this in r4, so they are not constructors.
## Tried and ruled out
Defining MakeNew in the class's own source file: the link-time optimiser inlines the prototype constructor into it and it shrinks from 104 to 80 bytes and stops matching.
Treating the first three virtual-table slots after the destructor as a constant shift from Burn's list: it only holds for a few slots.
## Watch out
In the code: Python text writes on Windows add CRLF and mangle backslash escapes in paths (a header's first line became a control character and broke every file including it); write headers with the Write/Edit tools or run sed -i 's/\r$//' afterwards. The RWS_REGISTERCLASS macro needs a MakeNew declaration in the class header even when the definition lives elsewhere.
