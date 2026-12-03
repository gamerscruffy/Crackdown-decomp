---
title: "Key-switch attribute parsers without .pdata are mapped by simulating their compare tree, and the registration script takes addresses without 0x"
author: Gamerscruffy
date: 2026-12-03
branch: main
cost: { minutes: 20, tokens: 229216 }
id: l-28a674e6
scope: repo
status: active
src: agent
touches:
  - src/shared/gamerenderer/cMovableLight.cpp
  - src/shared/vfx/cSkybox.h
---

## Decided
- cMovableLight's small key parsers (823A7318 LightParams, 823A86E8 sky scattering, 823A8D60 cloud block) have no .pdata, so Ghidra gives no C for them. Map each four-letter key to its stores by running the branch tree on the key value: tools/keysim.py <ppcdis dump> 0 <key hex...> prints key -> case address -> stored offsets. The keys come from the callers' arguments in HandleAttributes' Ghidra C.
- The 663-case HandleAttributes switch (823AB038) was generated from its Ghidra C. Each case is one of: a LightParams/scattering/sky/cloud HandleAttribute call (the block index comes from the base offset), a float read, or a colour read (823A41D8 = ColourToRGB). The command ids have no names, so the case labels are numbers.
- The globals Update publishes are named by the member they copy (g_fUnknown14F8 <- m_fUnknown14F8), placed by where their data sits: 82BA8EE8.. this file, 82C64074.. cSkybox.
## Watch out
- work/reg.py matches the address without the 0x prefix. Given 0x823AB038 it silently changes nothing.
- One of the four scattering blocks ([1]) is inlined in HandleAttributes, so its stores look like raw member writes. They are still m_Scattering[1].HandleAttribute(key) in source.
- SaveParams writes only the first 0x34-byte cloud block, not all four.
In the code: src/shared/gamerenderer/cMovableLight.cpp, tools/keysim.py, src/shared/vfx/cSkybox.h
