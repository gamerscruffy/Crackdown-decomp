---
title: How to get the XUI element factory functions to inline like retail
author: Gamerscruffy
date: 2026-12-13
branch: main
cost: { minutes: 19, tokens: 162537 }
id: l-60bc1d0c
scope: repo
status: active
src: agent
touches:
  - src/xui/XuiClassRegister.cpp
  - src/shared/fundamental/cLocalisedString.cpp
  - src/shared/fundamental/Memory.cpp
---

## Decided
- The factory template destroys with an explicit qualified destructor call plus the delete helper. Why: a plain delete expression calls the deleting destructor out of line, retail has it inlined. Classes whose destructor is too big keep a specialisation using delete.
- Element constructors and destructors need __forceinline, otherwise the build calls them out of line.

## Tried and ruled out
- Unqualified p->~T(): still routed through the deleting destructor.
- Routing the delete helper through global operator delete: lost matches.
- Inlining the constructors of the progress bar and slider elements: the runtime library already defines them, so the link fails with duplicate symbols.

## Watch out
- Functions with two or three frees differ only in stack offsets: retail gives each free its own slot, ours shares one. Not solved.

In the code: src/xui/XuiClassRegister.cpp
