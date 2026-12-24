---
title: Owner-neighbour scan prints nothing when given 0x-prefixed addresses
author: Gamerscruffy
date: 2026-12-24
branch: main
cost: { minutes: 143, tokens: 265367 }
id: l-9aec2e46
scope: repo
status: active
src: agent
touches:
  - 0x82084EC0
  - HANDOFF.md
  - README.md
  - docs/BLOCKED.md
  - docs/MIGRATE_ONLY.txt
  - functions.csv
  - src/middleware/kynapse/Agents.cpp
  - src/middleware/kynapse/Avoidance.cpp
  - src/shared/activitymanager/WorldMap/cOctree.cpp
  - src/shared/ai/DangerousObjectManager/cDangerousObject.h
---

## Watch out
The neighbour scanner (work/nbr2.py LO HI) takes bare hex. With a 0x prefix it silently prints nothing, which made several sweeps look like "no candidates" and wasted agent passes. Same for reg.py: ADDR without 0x, or the registration is silently ignored.

In the code: `python work/nbr2.py 82100000 82140000`; `python work/reg.py 82524BA8=Class::Method`; verify with `grep -n "^0xADDR" functions.csv`.

## Decided
Subagents must not commit; one subagent committed mid-session against the "commit only at wrap-up" rule, so prompts now say never git add/commit.
