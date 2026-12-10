---
title: Trivial accessors with no modelled class match as free functions named by their retail address
author: Gamerscruffy
date: 2026-12-10
branch: main
cost: { minutes: 23, tokens: 125471 }
id: l-ab148f8c
scope: repo
status: active
src: agent
touches:
  - src/shared/character/cCwTransCharacter.cpp
---

## Decided
- Short getters, setters and one-virtual-call wrappers whose class is not modelled yet were written in the owner source file as free functions taking a raw pointer, with virtual calls done through the vtable offset. Most matched on the first build, and the build maps them by name with no extra map lines.
- The owner file is taken from the neighbouring functions, since retail keeps link order per source file.
## Tried and ruled out
- Returning a callee's byte result as "not zero" compiles one instruction away from retail in every spelling tried (negating twice, comparing with false). Left functional.
## Watch out
- Neighbour-based ownership is a guess; move a function when the real class gets modelled.
In the code: e.g. sub_82299258 in src/shared/character/cCwTransCharacter.cpp; xori diff on 82160E38, 82165C68, 82617EC8.
