---
title: "XUI runtime functions already come from the linked XDK library, so writing them in our code breaks the link"
author: Gamerscruffy
date: 2026-12-14
branch: main
cost: { minutes: 4, tokens: 70796 }
id: l-0012fdd7
scope: repo
status: active
src: agent
touches:
  - src/xui/XuiClassRegister.cpp
  - HANDOFF.md
---

## Decided
- Do not write Xui:: runtime bodies (text common defaults, SetFont, SetStyle, destructor) in our sources; leave them todo.

## Tried and ruled out
- Defining them in XuiClassRegister.cpp: the build ends with LNK1169 (the LNK2005 line is not printed by runbuild, only the summary), because the shipped xuirun objects define the same symbols.
- Just naming the rows so the library copy is compared: the non-LTCG copy we link differs from retail (retail inlines the property value constructor, 120 bytes against 104).

## Watch out
- build/cd.map lists these under xuirun:xuibase.obj; check it before writing any library-namespace function.
In the code: grep "XuiTextCommon" build/cd.map
