---
title: Small source shapes that make AI script method code match retail
author: Gamerscruffy
date: 2026-12-10
branch: main
cost: { minutes: 1, tokens: 1818 }
id: l-b1850f91
scope: repo
status: active
src: agent
touches:
  - src/shared/ai/cAiPlayer.cpp
---

## Decided
Retail idioms that closed diffs in cAiPlayer script methods (src/shared/ai/cAiPlayer.cpp):
- A bool return that materialises 1/0 through a branch and is not merged with an earlier similar return came from writing '? true : false'.
- A by-value vector copied through float loads z,y,x then stored came from a by-reference inline wrapper that rebuilds it with the three-float constructor.
- A status value kept in a register across an update-if-changed block came from a local copy updated inside the if.
- Two cases returning the same call with two separate compares came from a switch, not a range test.
## Watch out
Scripted source edits anchored on a short line can hit an earlier function; check the git diff for removed lines.
