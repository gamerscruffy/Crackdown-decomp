---
title: "Find an animation request handler's owner class from vtables and callers before writing it"
author: Gamerscruffy
date: 2026-12-17
branch: main
cost: { minutes: 29, tokens: 382246 }
id: l-ae1e3b6c
scope: repo
status: active
src: agent
touches:
  - HANDOFF.md
  - README.md
  - functions.csv
  - src/shared/animation/cAnimActions.cpp
  - src/shared/animation/cAnimActions.h
  - work/vtowner.py
  - work/disp.py
  - work/dispgen.py
  - work/dispemit.py
  - work/disp2.py
---

## Decided
Take the owner of each request handler from the vtable it sits in, or failing that from its callers, then add it to that request class in address order. This avoids putting a body on the wrong class.
A track-rate helper used by two request classes (5 and C) lives on a shared base class, not on either one.
In the code: src/shared/animation/cAnimActions.cpp, cAnimRequestTrackActions::SetTrackRate 82215568.

## Watch out
The handlers for requests 0x1A and 0x1B (822253A8, 82245DA8) are still todo, and their dispatchers (82225350, 82245D50) sit in HandSmall20/32. The session's edit to add them was blocked by the auto-mode classifier, so ask the user before doing it.
