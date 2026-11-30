---
title: "Retail memory classes follow Burn's names but not its layouts; Final operator new still takes file and line"
author: Gamerscruffy
date: 2026-11-30
branch: main
cost: { minutes: 6, tokens: 134169 }
id: l-c8ff9525
scope: repo
status: active
src: agent
touches:
  - tools/ilt.py
  - src/shared/fundamental/Memory.h
  - src/shared/fundamental/Memory.cpp
  - HANDOFF.md
---

## Decided
- The allocator classes take their names from Burn's PDB (Fun_Runtime::cMemoryBlock, cMemoryAttributes_Normal/_Contiguous/_XTL, cMemoryHeader_*, eMemoryAttributeType 0x53/0x74/0xC5). Burn's vtable order matches retail.
- Retail operator new (82381650) has the signature (size, eMemType, file, line). Final callers still pass __FILE__ and __LINE__ in r5/r6, and the body ignores them.
## Watch out
- The layouts differ from Burn and from the Apr 2007 build. In retail, Normal is 0x14 bytes with a 32-bit alignment, and cMemoryBlock puts Contiguous at +0x1c and XTL at +0x30 (2007 uses +0x18 and +0x2c). The block header is packed (MemType sits at +0x11) and takes 0x18 bytes. Always take the layout from the retail code.
- Burn's eMemType is reliable only up to 31: retail's MemoryPool switch matches Burn's GFX categories there, and the two diverge after that.
- Prototype Release/Test builds call through incremental-link thunks. Resolve them with tools/ilt.py before you disassemble the target.
In the code: src/shared/fundamental/Memory.h, src/shared/fundamental/Memory.cpp, tools/ilt.py
