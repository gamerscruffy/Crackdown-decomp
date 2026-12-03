---
title: "cMovableLight's light parameter block is named from its attribute parser's keys, and its big worker is a free function, not a method"
author: Gamerscruffy
date: 2026-12-03
branch: main
cost: { minutes: 16, tokens: 218668 }
id: l-c0be4180
scope: repo
status: active
src: agent
touches:
  - src/shared/gamerenderer/cMovableLight.cpp
  - src/shared/fundamental/maths.h
  - src/shared/gamerenderer/cMovableLight.h
  - src/shared/fundamental/Vector.h
---

## Decided
- The 0x154-byte LightParams block is named field by field after the four-letter attribute keys its parser (823A7318, no .pdata) stores to: AMB/DIR/SPEC/BACK/SHAD(RGBA)/AON/AONB/AOX/AOXB/BRI/CTR/CAMB/CDIR/CBKL/CCTR/SGLO/V*/N*/P*/CTNT/RFLD/RFLL. Offsets 0x80..0x88 have no key.
- The 7.8K worker 823A5480 takes fTime in the first slot and member pointers as arguments, and never reads r3: write it as a static free function, not a cMovableLight method.
## Watch out
- Colour keys hold a packed ARGB word read straight from the big-endian stream: R = bits 8..15 of the raw word, G = 16..23, B = 24..31, A = 0..7 (times 1/255).
- The pow exponent in 823A5368 is the double 1/(1-0.4f), not a decimal literal.
In the code: src/shared/gamerenderer/cMovableLight.h (LightParams), cMovableLight.cpp (WarpTimeOfDay).
