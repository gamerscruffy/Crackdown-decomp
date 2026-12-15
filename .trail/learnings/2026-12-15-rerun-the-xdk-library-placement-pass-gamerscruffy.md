---
title: "Rerun the XDK library placement pass after naming work, it keeps finding free matches"
author: Gamerscruffy
date: 2026-12-15
branch: main
cost: { minutes: 12, tokens: 104267 }
id: l-1981c30c
scope: repo
status: active
src: agent
touches:
  - HANDOFF.md
  - src/shared/ai/AIUtil.cpp
  - README.md
---

## Decided
After a session that names more functions, run the library identification and placement scripts again before hand-writing anything. One rerun added about 80 matches with no source work, because new tracker names break ties between identical library functions.

In the code: python -I work/libscan.py, then work/libplace.py <libs>, work/libfix.py (switches off objects that collide at link), work/libiter.py (tries ambiguous candidates by building).

## Watch out
- libplace can leave the link failing with multiply defined symbols; run libfix before judging the result.
- libreloc only prints suggestions; the two D3DDevice shader-constant ones were already ruled out.
