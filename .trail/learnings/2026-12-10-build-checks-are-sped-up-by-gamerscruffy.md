---
title: "Build checks are sped up by indexing name lookup and skipping unchanged links, not by building one file"
author: Gamerscruffy
date: 2026-12-10
branch: main
cost: { minutes: 20, tokens: 118865 }
id: l-c4e1d6cd
scope: repo
status: active
src: agent
touches:
  - tools/pediff.py
  - tools/build.py
  - HANDOFF.md
  - src/shared/fundamental/cSafeDeletablePointer.h
---

## Decided
The compare step, not the compiler, was most of a build check: a per-symbol scan of every tracker name. Index the names instead, and skip the link when its input list and objects are unchanged.
In the code: resolve() in tools/pediff.py; build/cd.linked stamp written by tools/build.py (empty means relink).
## Tried and ruled out
Linking only the edited file's object is fast (about 1 s) but gives wrong results: link-time code generation needs the other files, and an already matched script method came out larger.
More compile threads would not help: compiles already run in parallel and the link-time codegen in this old linker is single threaded.
