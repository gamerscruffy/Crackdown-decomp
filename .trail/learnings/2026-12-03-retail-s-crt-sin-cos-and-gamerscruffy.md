---
title: "Retail's CRT sin, cos and pow have no functions.csv rows; their addresses are known from the link map order"
author: Gamerscruffy
date: 2026-12-03
branch: main
cost: { minutes: 16, tokens: 223575 }
id: l-c258efcd
scope: repo
status: active
src: agent
touches:
  - src/shared/gamerenderer/cMovableLight.h
  - HANDOFF.md
  - src/shared/gamerenderer/cMovableLight.cpp
---

## Decided
- 82AB6010 is sin and 82AB60E0 is cos (double CRT, libcmt sincos.obj): our linked build places sin then cos 0xD0 apart, the same gap as retail. 82AB57F8 is pow (called with 10.0 as the base). Write them as sinf/cosf/powf in source; MSVC expands the float forms to the double calls retail makes.
## Watch out
- Calls to sin/cos whose results are unused still appear in retail (the compiler keeps them for errno), e.g. four at the start of 823A4E40: they are original dead code, not a decompiler artefact.
- work/*.draft files may have CRLF endings; Python edits with newline='' then silently miss '\n' patterns. Run sed -i 's/\r$//' on a draft before installing it under src/.
In the code: src/shared/gamerenderer/cMovableLight.cpp (sScatteringParams::HandleAttribute uses powf), HANDOFF.md notes for 823A4D68/823A4E40.
