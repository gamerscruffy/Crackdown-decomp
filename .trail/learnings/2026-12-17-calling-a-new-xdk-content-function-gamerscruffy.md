---
title: Calling a new XDK content function can break the link with duplicate symbols
author: Gamerscruffy
date: 2026-12-17
branch: main
cost: { minutes: 1, tokens: 1929 }
id: l-8cd56e3a
scope: repo
status: active
src: agent
touches:
  - src/xdk/xapi/xcontent.cpp
  - tools/build.py
---

## Decided
When new code calls an XContent* function our XDK replica does not define, add it to the replica source, because letting the XDK library supply it fails with LNK1169.

## Watch out
This happens because the linker takes the library's whole object, which redefines the functions the replica already has. The build summary only shows the fatal line, so the duplicate names appear only in raw linker output; otherwise it just looks like the comparison printed no total.

In the code: src/xdk/xapi/xcontent.cpp (XContentCalculateSize); tools/build.py prints only "fatal error" lines, so rerun link.exe on build/cd.rsp to see LNK2005.
