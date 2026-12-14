---
title: Defining the class registrar constructor makes about 190 static initialisers stop matching
author: Gamerscruffy
date: 2026-12-14
branch: main
cost: { minutes: 6, tokens: 39336 }
id: l-47d6de99
scope: repo
status: active
src: agent
touches:
  - work/pn/genchar.py
  - work/pn/slots.py
  - work/pn/spawn.py
  - HANDOFF.md
  - src/shared/activitymanager/persistence/cPersistenceProfile.cpp
  - src/shared/rws/attributes.h
---

## Tried and ruled out
Writing the RenderWare class registrar's constructor and destructor: both match on their own, but once the constructor is in the linked build, link-time code generation drops its unused arguments at every registration's static initialiser, so about 190 previously matching initialisers turn into diffs. Single-function diffs do not show this.
## Watch out
After defining any widely called function whose arguments it ignores, compare the full build's match total, not just the new function. The retail library was evidently not link-time optimised, so matching this would need a per-file compile flag under tools/, which project rules do not allow editing.
In the code: src/shared/rws/classfactory.cpp (bodies kept under #if 0).
