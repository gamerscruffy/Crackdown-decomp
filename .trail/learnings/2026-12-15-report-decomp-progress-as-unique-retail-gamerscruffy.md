---
title: "Report decomp progress as unique retail functions, not the build's match total"
author: Gamerscruffy
date: 2026-12-15
branch: main
cost: { minutes: 29, tokens: 232354 }
id: l-ea90ae83
scope: repo
status: active
src: agent
touches:
  - work/cd2scan.py
  - work/declared2.py
  - work/regscan.py
  - work/cycle.py
  - tools/pediff.py
  - functions.csv
  - HANDOFF.md
---

## Decided
Quote progress from the "marked matched" figure (unique retail addresses). The "total: N match" figure counts our compiled symbols, so identical folded template bodies count once per copy and it runs about 1,000 higher.
In the code: tools/pediff.py prints both; the total is per symbol, the marked count is len(set(matched)).

## Tried and ruled out
Judging a bulk template-instantiation pass by the total: it rose by over 800 while unique functions rose by under 50.

## Watch out
The tracker can overstate "matched": the update step promotes rows but never demotes them, so rows that stop matching stay marked.
In the code: functions.csv status column, pediff.py --update.
