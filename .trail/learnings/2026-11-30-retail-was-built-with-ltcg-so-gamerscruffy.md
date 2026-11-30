---
title: "Retail was built with LTCG, so byte matching must compare a linked LTCG image, not objects"
author: Gamerscruffy
date: 2026-11-30
branch: main
cost: { minutes: 12, tokens: 166160 }
id: l-f73c8fcf
scope: repo
status: active
src: agent
touches:
  - tools/objdiff.py
  - tools/flagsearch.py
  - tools/xdkenv.py
  - tools/pediff.py
  - tools/build.py
  - HANDOFF.md
---

## Decided
Retail Crackdown is LTCG: compile with XDK cl `/Ox /GL` and link `/LTCG`; compare functions in the linked image. Flags: -D_XBOX -DNDEBUG -D_SECURE_SCL=0 /EHsc /Gy.

## Tried and ruled out
Plain object compiles (/O1, /O2, /Ox with every /Ob, /Os, /Ot, /Ou, /Oy- combination) matched 0 functions; inlining and parameter homing never fit. Under LTCG, dlmalloc and dlfree matched byte for byte on the first try.

## Watch out
- /GL objects are IL, so they can't be diffed. The XDK linker writes an XEX, plus a plain .pe beside it that you can parse. dumpbin rejects Xbox images.
- Link every TU into one image with /OPT:NOREF. A fake caller would change what LTCG inlines.
- Retail std::list iterators are one pointer, which needs _SECURE_SCL=0.

In the code: tools/xdkenv.py, tools/build.py, tools/pediff.py
