---
title: "NPC report handlers are shared in shape by the team and player classes, but only the team copy inlines the AI time-cost helper"
author: Gamerscruffy
date: 2026-12-10
branch: main
cost: { minutes: 15, tokens: 156026 }
id: l-67346e96
scope: repo
status: active
src: agent
touches:
  - work/pick.py
  - src/shared/ai/cAiTimeEstimate.h
  - src/shared/ai/Team/cTeam.h
  - src/shared/ai/Team/cTeam.cpp
  - src/shared/ai/cAiPlayer.cpp
  - src/shared/ai/cAiPlayer.h
---

## Decided
The four NPC report script handlers exist twice, on the team class and on the player class (the player hands off to its team when it has one). Both bump a running AI time estimate: the team copy inlines it, the player copy calls the helper out of line, so write them that way. The singleton behind it has no known name, so it stays as address-named externs.
## Tried and ruled out
Inventing a class and header for the timer singleton: dropped, the project does not allow files that have no retail original. Inlining the helper in the player copies: made each 52 bytes too big.
## Watch out
All eight are still functional only, each 4 to 12 bytes longer than retail.
In the code: src/shared/ai/Team/cTeam.cpp (AddEstimatedAiTime), src/shared/ai/cAiPlayer.cpp (sub_82163F88), retail 82170190..82170538 and 8214E338..8214E668.
