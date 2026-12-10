---
title: "Check for lost matches by comparing build results, because the tracker only ever gets promoted"
author: Gamerscruffy
date: 2026-12-10
branch: main
cost: { minutes: 2, tokens: 13719 }
id: l-45f17b5a
scope: repo
status: active
src: agent
touches:
  - HANDOFF.md
  - README.md
  - functions.csv
  - src/shared/ai/Team/cTeam.cpp
  - src/shared/ai/Team/cTeam.h
  - src/shared/ai/cAiPlayer.cpp
  - src/shared/ai/cAiPlayer.h
  - tools/build.py
---

## Decided
To prove a change lost no matches, compare the set of matching addresses from a full build before the change with one after it. Take the before-log from a build whose total agrees with the last known good state.
## Tried and ruled out
Reading the tracker diff: the update step promotes rows and never demotes them, so a lost match does not show there. Using the last session's numbered log as the baseline: it was an intermediate run with far fewer matches, so the comparison meant little. Comparing only totals: a link-order shift can lose one match and gain another.
## Watch out
Check the total line of a log before trusting it as a baseline.
In the code: tools/build.py --all --update, work/build_*.log (local only), compare the lines starting with MATCH.
