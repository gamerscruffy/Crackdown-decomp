---
title: "The object at cFrameData+0x50 is a morph vertex buffer owned by the morph buffer manager, and import thunk 82742560 is MmQueryAddressProtect"
author: Gamerscruffy
date: 2026-12-03
branch: main
cost: { minutes: 21, tokens: 250816 }
id: l-cfe06902
scope: repo
status: active
src: agent
touches:
  - src/shared/rws/resourcehandler.h
  - src/shared/rwlegacy/src/plcore/bastream.h
  - src/shared/crowd/hierarchy/hierarchyrtw.h
  - src/shared/crowd/hierarchy/hierarchyrtw.cpp
  - src/shared/crowd/rwstudio/cCrowdAnimResourceHandler.cpp
  - src/shared/crowd/rwstudio/cCrowdSkinResourceHandler.cpp
  - HANDOFF.md
  - src/shared/gamerenderer/cClump.h
---

## Decided
- The frame's +0x50 pointer is a cMorphVertexBuffer and the global pointer 82DE2770 is the cMorphBufferManager: source_paths lists cmorphbuffermanager.cpp and cmorphvertexbuffer.cpp under gamerenderer, and the creation site 82322F28 passes the cMorphBufferManager.cpp file string to operator new(0x6A90). That module (823BBD50..823BC498) unblocks cClump::ShutdownGraphics, cFrameData::Term and two damage-morph functions.
- Import thunk 82742560 (library 1, ordinal 0xC4) is MmQueryAddressProtect, found by scanning the XDK's xboxkrnl.lib short import headers for ordinal 196. The `& 0x600` test after it is PAGE_NOCACHE|PAGE_WRITECOMBINE; when neither is set the code picks D3DUSAGE_CPU_CACHED_MEMORY.
## Tried and ruled out
- Burn's PDB has no morph buffer classes, and its SHierarchyGlobal layout does not match CD1's (CD1 reads a vector at 83058D00+0x5190), so the crowd hierarchy fixups cannot be typed from Burn.
## Watch out
- When a module owner is unknown, grep the source_paths file names for the area (e.g. all gamerenderer files) before marking functions blocked.
In the code: src/shared/crowd/rwstudio/cCrowdSkinResourceHandler.cpp (MmQueryAddressProtect extern), HANDOFF.md (manager layout).
