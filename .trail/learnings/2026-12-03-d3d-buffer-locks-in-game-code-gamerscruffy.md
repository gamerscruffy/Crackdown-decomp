---
title: D3D buffer locks in game code appear as D3D LockResource and UnlockResource calls
author: Gamerscruffy
date: 2026-12-03
branch: main
cost: { minutes: 19, tokens: 238302 }
id: l-b48028ea
scope: repo
status: active
src: agent
touches:
  - tools/build.py
  - src/middleware/lua/lua.h
  - src/shared/damage/cDamageMorphManager.cpp
  - src/shared/script/cScriptHost.cpp
---

## Decided
- Retail game code that locks vertex/index buffers calls 826AC8F0 and 826ACB80. These are D3D::LockResource(D3DResource*, _D3DBLOCKTYPE, ...) and D3D::UnlockResource(D3DResource*, void*, void*), named from the symbols in the XDK's d3d9ltcg.lib. LTCG inlined D3DVertexBuffer_Lock/Unlock into the game code, so the source just calls pVB->Lock(0, 0, &p, flags) / Unlock(). Block type 10 is D3DBLOCKTYPE_VERTEX_BUFFER_LOCK and 12 is D3DBLOCKTYPE_INDEX_BUFFER_LOCK.
## Watch out
- tools/build.py doesn't link d3d9ltcg.lib, so these callers stay functional until it does.
- src/middleware/lua/lua.h has no extern "C" guard. C++ game code must wrap the include in extern "C" { }, or its Lua calls get C++-mangled and never resolve.
In the code: src/shared/damage/cDamageMorphManager.cpp (CopyMorphVertexBuffer), src/shared/script/cScriptHost.cpp
