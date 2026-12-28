---
title: Fix near-matching functions by reading the pattern of the differing instructions
author: Gamerscruffy
date: 2026-12-28
branch: main
cost: { minutes: 116, tokens: 349965 }
id: l-f047bf03
scope: repo
status: active
src: agent
touches:
  - src/havok/utilities/actions/mousespring/hkMouseSpringAction.cpp
  - HANDOFF.md
  - src/middleware/kynapse/PathFinder.cpp
  - src/middleware/kynapse/EntityInfos.cpp
  - src/middleware/kynapse/Managers.cpp
  - src/middleware/kynapse/Graph.cpp
---

## Decided
Small diffs mostly come from a few source habits, so fix them by pattern, in batches:
- signed vs unsigned compare: make the source value unsigned
- clrlwi in retail vs extsb in ours: the callee returns unsigned char, not char
- inverted branch: swap the if/else
- static descriptor constructors: assign members in the body to get retail store order
- null-checked downcast (compare, subtract offset, else zero): use static_cast between local base/derived structs
- retail is a single branch where ours returns: the empty thunk forwards to its base
## Tried and ruled out
Register allocation, scheduling and vcall thunk diffs do not respond to source edits; skip them.
## Watch out
Scripted text replacement can hit the first of two similar functions, and source files mix line endings; check the edited span.
In the code: work/near.py, work/md.py.
