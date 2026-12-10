---
title: "Script overloads with one demangled name need explicit map lines, and local init order decides the match"
author: Gamerscruffy
date: 2026-12-10
branch: main
cost: { minutes: 29, tokens: 123851 }
id: l-4c8fc4dc
scope: repo
status: active
src: agent
touches:
  - tools/objdiff_map.txt
  - HANDOFF.md
---

## Decided
When a script wrapper and its by-reference form share a demangled name, list both mangled names with their retail addresses so the compare does not silently skip one.
Declare the out-value locals of the hit-test methods as hit count, then hit vector, then surface byte.
In the code: tools/objdiff_map.txt; cCharacterEntityIF::CanAttackTarget and cDynamicBody::IsTargetBlocked.
## Tried and ruled out
Other declaration orders left 8 to 120 differing words. Passing the second script argument as float is wrong: retail keeps it in a plain register across calls, so it is the target object pointer.
## Watch out
Position copies must be built target first, then start, and a flag guard must wrap the call (not return early).
