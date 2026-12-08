---
title: "Don't register functions in the tracker while a full build with --update is running: it overwrites them"
author: Gamerscruffy
date: 2026-12-07
branch: main
cost: { minutes: 12, tokens: 107644 }
id: l-e915b0ab
scope: repo
status: active
src: agent
touches:
  - functions.csv
  - HANDOFF.md
---

## Watch out
`runbuild.py --all --update` reads functions.csv at start and writes it back at the end, so any `work/reg.py` registrations made while it runs are lost (they revert to todo/sub_ names). Register first, then start the build; re-check with grep on functions.csv if a registered function is missing from the build log.

In the code: work/reg.py, work/runbuild.py --all --update, functions.csv.
