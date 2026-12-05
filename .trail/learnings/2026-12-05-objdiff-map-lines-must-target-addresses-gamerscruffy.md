---
title: objdiff_map lines must target addresses that have a functions.csv row
author: Gamerscruffy
date: 2026-12-05
branch: main
cost: { minutes: 7, tokens: 102150 }
id: l-10459765
scope: repo
status: active
src: agent
touches:
  - src/shared/script/cScriptProfiler.h
  - HANDOFF.md
  - functions.csv
---

## Watch out
pediff.py raises KeyError when an objdiff_map.txt line maps a mangled name to a retail address with no functions.csv row (e.g. no-.pdata helpers like map::find 825637D0, const_iterator::_Inc 82563878). Only map COMDATs whose address is a csv row.
