---
title: "MSVC lays out one name's virtual overloads as a group, and pediff silently skips same-named overloads of a different size"
author: Gamerscruffy
date: 2026-12-02
branch: main
cost: { minutes: 62, tokens: 222110 }
id: l-ec158c23
scope: repo
status: active
src: agent
touches:
  - tools/pediff.py
  - tools/objdiff_map.txt
  - src/shared/gameobjectmanager/cNonGameBase.h
  - src/shared/network/cNetRoleObject.h
---

## Watch out
- Declaring `Init(attr)` (an override of CAttributeHandler's slot) before the new `Init()`/`Init(proto)` overloads in cNonGameBase shifted every later virtual slot by 8 and broke EnterPhysicalState/EnterRenderableState. Declare the override after the new overloads.
- tools/pediff.py normalises names without parameter lists, so two rows named cNonGameBase::Init are only compared when our size equals retail's; otherwise both vanish from `--fn` output. Pin each overload in tools/objdiff_map.txt (mangled name + address).
- cNetRoleObject needs a 4-byte pad at +0x2C so its doubles align and the base lands at cNonGameBase+0x40; without it the whole class slid 8 bytes.
- Run tools/compile_one.py (single file, seconds) before a full build; layout checks via a temporary `typedef char chk[offset == N ? 1 : -1];`.
In the code: src/shared/gameobjectmanager/cNonGameBase.h, src/shared/network/cNetRoleObject.h, tools/objdiff_map.txt, tools/compile_one.py.
