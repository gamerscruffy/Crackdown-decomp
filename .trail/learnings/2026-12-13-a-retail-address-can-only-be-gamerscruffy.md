---
title: A retail address can only be mapped to a library symbol if the tracker lists a function there
author: Gamerscruffy
date: 2026-12-13
branch: main
cost: { minutes: 29, tokens: 152442 }
id: l-b592d07c
scope: repo
status: active
src: agent
touches:
  - HANDOFF.md
  - work/libreloc.py
  - tools/pediff.py
  - README.md
  - src/shared/zonemanager/cPopulationZone.cpp
  - src/shared/fundamental/Vector.h
---

## Decided
When a library function calls a stub the tracker does not list, add a tracker row for that address first, then map the symbol to it, rescan and rerun the matching rounds.

## Tried and ruled out
Mapping the symbol alone: the build links, then the comparison crashes, and the matching loop reports it as a link failure with no culprit, which sends you looking for a collision that is not there.

## Watch out
The library scan is cached, so rows added afterwards are invisible to matching until it is rerun.

In the code: work/libunlisted.py --add, work/libscan.py, work/libiter.py; tools/pediff.py raises KeyError on an unlisted address.
