---
title: "Cheap near-miss fixes: positional float/int arg order, member address vs load, bool-from-bitfield, struct out buffers"
author: Gamerscruffy
date: 2026-12-09
branch: main
cost: { minutes: 38, tokens: 118610 }
id: l-0edf091c
scope: repo
status: active
src: agent
touches:
  - src/shared/core/HandSmall1.cpp
  - HANDOFF.md
---

## Decided
- `mr r31,r3` vs ours `mr r31,r4` with a float arg: the callee/function takes the int FIRST (retail passes int in r3, float in f1). Swap the declared parameter order (int, float) at the extern and at the call site.
- Ours `lwz r3,off(r31)` where retail has `addi r3,r31,off` before a virtual call: the object is an embedded sub-object; pass `(void*)(p+off)` as both vtable source and this.
- Retail `extrwi r11,r11,1,N` + cmplwi where ours folds to a mask test: read an `unsigned` 1-bit bitfield into a `bool` local, then `if (b)`. Direct `if (bf)`, `!= 0`, `== 1` and bool bitfields do not work.
- Retail cmplwi on a call result where ours has cmpwi: declare the extern return type `unsigned`.
- Stack offset of a read-back local differs by 4: the 4-byte buffer and the value are one struct `{int u; int v;}` passed by address.
- Frame 0x20 too large: shrink the char buffer (s[96] -> s[64]); 0x10 -> buf[16] -> buf[8].
## Tried and ruled out
- Pointer-typed members for the cr6 vs cr0 diff in ReleaseOwnedPair: no change.
In the code: HandSmall12/15/20/22/23/26/28/31/32.cpp, S130. work/near24.txt is stale (many already matched).
