---
title: XDK header inline functions build but the match report skips them
author: Gamerscruffy
date: 2026-12-11
branch: main
cost: { minutes: 1, tokens: 1009 }
id: l-38f6504f
scope: repo
status: active
src: agent
touches:
  - tools/pediff.py
---

## Decided
Emit XDK header inlines by taking their addresses in `src/xui/XuiElementInlines.cpp` and `src/xui/XuiMessageInlines.cpp`, and track them as functional, because the build never reports them as matched even when the code is identical.
## Watch out
- `tools/pediff.py` shows neither MATCH nor DIFF for them, because it only compares symbols the link map attributes to an object file and these land in the link-time codegen module.
- Verify them by hand against retail through the PE section table, because our linked file offsets are not address minus base and a naive read shows every word differing.
- A matched mark would need an entry under tools/, which is off limits without the owner's say because project rules forbid editing tools.
In the code: compare with work/xuicmp.py (19 of 26 identical).
