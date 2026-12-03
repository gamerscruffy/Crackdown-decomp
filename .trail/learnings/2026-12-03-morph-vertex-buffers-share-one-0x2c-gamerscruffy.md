---
title: Morph vertex buffers share one 0x2C vertex-buffer struct with mesh resources
author: Gamerscruffy
date: 2026-12-03
branch: main
cost: { minutes: 19, tokens: 271273 }
id: l-98d5dc98
scope: repo
status: active
src: agent
touches:
  - src/shared/gamerenderer/cMorphVertexBuffer.h
  - src/shared/gamerenderer/cMorphBufferManager.h
  - src/shared/gamerenderer/cMorphBufferManager.cpp
  - src/shared/gamerenderer/cMorphVertexBuffer.cpp
  - HANDOFF.md
  - src/shared/gamerenderer/cFrameManager.cpp
---

## Decided
- The 0x2C struct inside cMorphVertexBuffer (two of them, indexed by the morph buffer parity byte) is the same type the mesh resource holds at its vertex data block +0x14: a D3DVertexBuffer header plus stride (+0x20, u16), vertex count (+0x24) and a vertex descriptor pointer (+0x28, byte +9 = vertex size). 8224BF70 copies a mesh's one into a morph one, and AllocateBuffer sizes from count * descriptor[9].
- cFrameData's methods belong in cFrame.cpp (Burn's cFrame.obj), not cClump.cpp, even though their retail addresses follow cClump's.
## Tried and ruled out
- Skate's renderengine::VertexBuffer (0x28 bytes) and Burn's headers have no matching wrapper, so the struct name is PROVISIONAL.
## Watch out
- The frame pool's Reset never calls cFrameData::Term, so cFrameData must not get a destructor; cClump::Term calls Term itself and again in the inlined ShutDownClump.
In the code: src/shared/gamerenderer/cMorphVertexBuffer.h (sMeshVertexBuffer), src/shared/gamerenderer/cFrame.cpp, src/shared/gamerenderer/cFrameManager.cpp (ShutDownClump).
