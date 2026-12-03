---
title: "Skid marks: retail layout is RuffKing's shifted by 0x34 plus a vertex-declaration word, and the debug-page vtable is only three slots"
author: Gamerscruffy
date: 2026-12-03
branch: main
cost: { minutes: 18, tokens: 214124 }
id: l-af16a489
scope: repo
status: active
src: agent
touches:
  - src/shared/graphicaldebug/cDebugPageHandler.h
  - src/shared/vfx/cShader.h
  - src/shared/vfx/cSkidMarks.h
  - src/shared/fundamental/cClass.h
  - src/shared/rwlegacy/src/plcore/bastream.h
  - src/shared/vfx/cSkidMarks.cpp
  - functions.csv
  - src/shared/rws/attributes.h
---

## Decided
- VFX::cSkidMarks (0x350) = RuffKing's member list with every offset +0x34 (cNonGameBase is 0x100 here, 0xCC there), plus one extra word at +0x128 (the D3D vertex declaration, released in the destructor). GDb::cDebugPageHandler sits at +0x100 and is only a vptr in CD1.
- The cDebugPageHandler-base table of a derived class has three slots (RetClass, IsA and the deleting-dtor thunks). The words after it belong to the next vtable (cSkidMarksShader's: deleting dtor, reload-callback getter, ...), not to extra debug-page virtuals.
- CAttributeHandler slot +4 is HandleAttributes(const CAttributePacket&). cExplosionLevelInfo is unaffected because it still uses its own stub CAttributeHandler.
- HandleEvents is the only tick handler, and it calls no frame-time function, so Update() takes no argument in CD1.
## Watch out
- Putting a class in its real namespace renames its matched static initialisers (class cache, inheritance registrar, RWS registrar). Check the map names after the build and rename the functions.csv rows.
- The 23 global-namespace `class cDebugPageHandler { static RetClass(); }` stubs still exist beside the new GDb header. Moving them onto the header means renaming row 823CED60 too.
In the code: src/shared/vfx/cSkidMarks.h/.cpp, src/shared/graphicaldebug/cDebugPageHandler.h, src/shared/rws/attributes.h, retail vtables 820D9220/820D9374/820D9380.
