---
title: "Crackdown's INFO resource has an old and a new layout, and only the old one is converted into a new allocation"
author: Gamerscruffy
date: 2026-12-04
branch: main
cost: { minutes: 19, tokens: 211345 }
id: l-2c291b89
scope: repo
status: active
src: agent
touches:
  - src/shared/gamerenderer/cClump.h
  - src/shared/rwlegacy/src/plcore/bastream.h
  - src/shared/gamerenderer/cLOD0Resource.cpp
  - HANDOFF.md
---

## Decided
cLOD0Resource::Load handles two INFO chunk ids. 0x1FF02 data is a cClumpInfo (0x40) laid out in place, followed by the cNodeInfo table and the names; Load only byte-swaps and turns offsets into pointers. 0x1FF01 is an older layout with a 0x30-byte header and node records whose type is a 16-bit field at +0x6C; Load allocates a real cClumpInfo and cNodeInfo array and copies each record through cNodeInfo's compiler-generated operator=.
Burn lists two CalculateNodeType procedures in this object: the out-of-line one types old records from their names, and a second one, inlined into Load, retypes in-place nodes (BREACH, BULBPOINT, PROPLIGHT only).

## Watch out
The old-layout buffer is never freed on unload (the node names point into it). That is marked as an original bug, not fixed.
The cParticleEffectManager layout is not RuffKing's shifted by the same 0x34 that cSkidMarks uses: the enable_particles command shows +0x30 at m_EffectSpawnEnabled.

In the code: src/shared/gamerenderer/cLOD0Resource.cpp, cClump.h (cNodeInfo, cClumpInfo), retail 823A2518/823A2720/823A2DD8, vtable 820A40D0.
