---
title: "Don't polish the grab-bag small-function files; use them only as a source to migrate from"
author: Gamerscruffy
date: 2026-12-09
branch: main
cost: { minutes: 1, tokens: 965 }
id: l-ffd4e44c
scope: repo
status: active
src: agent
touches:
  - HANDOFF.md
---

## Decided
The user wants decomp effort on real, named functions in their owner class/module files, because the HandSmall grab-bag files are placeholders whose functions belong in owner files; they are only a place to migrate functions out of, not to chase near-miss matches.
## Watch out
work/near24.txt and the closest-misses list in build logs are dominated by HandSmall functions, so they steer toward the wrong work; skip them unless migrating the function to its owner file.
In the code: src/shared/core/HandSmall*.cpp; rule also in HANDOFF.md.
