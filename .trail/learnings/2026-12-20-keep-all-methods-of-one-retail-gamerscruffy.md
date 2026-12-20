---
title: "Keep all methods of one retail class in a single source file, never one file per function"
author: Gamerscruffy
date: 2026-12-20
branch: main
cost: { minutes: 1, tokens: 738 }
id: l-d10830a4
scope: repo
status: active
src: agent
touches:
  - src/shared/xuifrontend/XUI/XUIFE_XUI_cElement.cpp
---

## Decided
All functions of one original class/file go in one .cpp in address order, because retail has one source file per class and the project rule is a 1:1 layout. The user corrected a per-function split.

## Tried and ruled out
Separate XUIFE_XUI_cElement_<Fn>.cpp files per function: they break the one-file-per-class layout, otherwise they build the same. Merging compiled with no codegen change.

## Watch out
Add new cElement functions to the existing file, not a new one.

In the code: src/shared/xuifrontend/XUI/XUIFE_XUI_cElement.cpp
