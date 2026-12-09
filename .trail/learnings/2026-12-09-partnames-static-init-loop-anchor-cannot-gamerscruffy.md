---
title: PartNames static-init loop anchor cannot be moved by source reshaping
author: Gamerscruffy
date: 2026-12-09
branch: main
cost: { minutes: 51, tokens: 159833 }
id: l-010ac1b7
scope: repo
status: active
src: agent
touches:
  - src/shared/core/PartNameStatics.cpp
  - HANDOFF.md
---

## Decided
Stop permuting StaticInit_PartNames loop after ~5 builds; log in BLOCKED.md.

## Tried and ruled out
Reordering stores, char* base, nested string struct, std::wstring placement-new: all keep anchor at +0xbc (or change size). Anchor follows the last 32-bit store.

## Watch out
runbuild --diff does not flag d-form displacement-only differences, so "1 word differs" undercounts.

In the code: src/shared/core/PartNameStatics.cpp StaticInit_PartNames_*.
