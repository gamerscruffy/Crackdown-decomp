---
title: Registration silently skipped when compile output is piped through head
author: Gamerscruffy
date: 2026-12-28
branch: main
cost: { minutes: 176, tokens: 3145843 }
id: l-6790fe28
scope: repo
status: active
src: agent
touches:
  - work/vtri.py
  - work/fetch.py
  - work/blk3.py
  - work/blines.py
  - work/ext.py
  - work/app.py
  - work/s1.txt
  - work/s2.txt
  - work/s38.py
  - work/s39.py
---

## Decided
Chain registration with an inverted match: `compile_one.py F | grep -i error || python work/reg.py ...` (cap output separately).
## Watch out
Putting `| head` before `||` makes head exit 0, so reg.py silently never runs and finished functions stay todo.
ParticleNodeReaders.cpp is an invented-name, migrate-only file: no new functions there.
