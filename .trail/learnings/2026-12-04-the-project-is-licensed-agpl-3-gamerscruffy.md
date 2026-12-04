---
title: "The project is licensed AGPL-3.0-only and its copyright names the contributors, not a person"
author: Gamerscruffy
date: 2026-12-04
branch: main
cost: { minutes: 5, tokens: 201872 }
id: l-15a4d8e0
scope: repo
status: active
src: agent
touches:
  - LICENSE
  - README.md
  - HANDOFF.md
  - functions.csv
  - src/shared/gamerenderer/cMovableLight.cpp
  - src/shared/gamerenderer/cMovableLight.h
  - src/shared/vfx/cSkybox.cpp
  - src/shared/vfx/cSkybox.h
  - tools/keysim.py
---

## Decided
- The user moved the project's own code from MIT to AGPL-3.0-only. The copyright holder is "the Crackdown decompilation contributors". The user doesn't want their name or handle on the copyright.
## Watch out
- Third-party licence notes (for example powerpc-rs, MIT OR Apache-2.0, in the Ghidra generator) describe someone else's code. Leave them unchanged.
In the code: LICENSE (SPDX AGPL-3.0-only text), README.md "Legal and copyright"
