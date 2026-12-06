---
title: "std::map find != end compiles to a double cntlzw"
author: Gamerscruffy
date: 2026-12-06
branch: main
cost: { minutes: 15, tokens: 196631 }
id: l-ab4ccb67
scope: repo
status: active
src: agent
touches:
  - HANDOFF.md
  - README.md
  - docs/BLOCKED.md
  - functions.csv
  - src/shared/ai/Team/cEnemyInfo.h
  - src/shared/ai/Team/cMemberInfo.h
  - src/shared/ai/Team/cTeam.cpp
  - src/shared/ai/Team/cTeam.h
  - src/shared/ai/Timer/cAiTimerManager.cpp
  - src/shared/ai/Timer/cAiTimerManager.h
---

## Decided
Retail code that looks up a std::map and branches on the result (cAiTimerManager IsTimerFinished/Paused/Looping/RetTimerPeriod 82172828..821729A8) shows `subf; cntlzw; extrwi; cntlzw; extrwi; cmplwi; beq`: the iterator `!=` is `!(==)`. Write `if (it != m.end()) return it->second.x; return default;`. The `if (it == end) return default;` form drops the second cntlzw and loses the match. Fixed 4 functions in session 90.
## Watch out
`IsTimerDeleted` (return it == end) still differs in load order (retail loads end before the found iterator).
