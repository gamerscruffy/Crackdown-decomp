---
title: About a quarter of the remaining functions are byte-identical to code already in the XDK libraries
author: Gamerscruffy
date: 2026-12-12
branch: main
cost: { minutes: 39, tokens: 320586 }
id: l-5d793698
scope: repo
status: active
src: agent
touches:
  - src/xdk/xapi/xuser.cpp
  - src/xdk/xonline/xmute.cpp
  - work/genst.py
  - work/genmisc.py
  - work/genpic.py
  - work/libscan.py
  - tools/build.py
---

## Decided
- Nothing yet: whether library-identical functions count as matched is the owner's decision. Do not mark them without it.
- Before hand-writing a library function, check the scan: copying bytes from the XDK library is possible for a large share.

In the code: `python -I work/libscan.py` writes work/libscan.csv (address, size, status, name, name count, lib, symbol). On 2026-12-12 it found 4440 of 18540 todo functions (2.3 of 8.6 MB), mostly xgraphics and d3dx9.

## Watch out
- Matching masks relocated words, so small wrappers can match several symbols or a coincidental one (a game method matched an XUI sound symbol).
- orig/default.pe is laid out as in memory: index it by RVA, not by the section header's raw offset.
- The *ltcg.lib files were not scanned.
