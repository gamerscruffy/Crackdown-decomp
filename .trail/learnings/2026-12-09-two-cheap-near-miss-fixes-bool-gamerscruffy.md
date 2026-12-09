---
title: "Two cheap near-miss fixes: bool returns and oversized stack buffers"
author: Gamerscruffy
date: 2026-12-09
branch: main
cost: { minutes: 11, tokens: 146682 }
id: l-36726e8b
scope: repo
status: active
src: agent
touches:
  - HANDOFF.md
  - docs/REFERENCE.md
---

## Decided
When ours sign-extends (`extsb`) and retail zero-extends (`clrlwi ...,24`) before a compare, the value is a `bool`, not a `char`: change the return/param type (add a separate bool typedef instead of changing a shared char one, since other functions already match with char).
When ours has a frame 0x10 bigger than retail (`stwu r1,-0xf0` vs `-0xe0`), a local buffer is too big: size it as frame - 0x50 - saved-register area (0x18 for lr+r30+r31), rounded so the frame lands on retail's 16-byte multiple.

In the code: S127 fixed 5 of the first kind in HandSmall18-23 and 8 of the second in LinearFuncs.cpp (char s[128] -> s[112], s[48] -> s[32], s[16] -> s[8]). Triage list: work/near24.txt.
