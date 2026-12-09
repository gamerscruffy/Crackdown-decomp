---
title: A spawn-finish function stays a near miss until the object owner setter is written in full
author: Gamerscruffy
date: 2026-12-09
branch: main
cost: { minutes: 16, tokens: 151025 }
id: l-d6302708
scope: repo
status: active
src: agent
touches:
  - src/shared/gameobjectmanager/cManagerBase.cpp
---

## Watch out
cManagerBase::Virtual_38 (retail 8239AA98) calls cNonGameBase::SetOwner (retail 82399B58, 400 bytes). Our SetOwner is only 132 bytes, so LTCG inlines it into the caller and register allocation changes (retail keeps the spawner in r31 across the call). Fix SetOwner first; don't fiddle with Virtual_38's source for it.
The 82DE3EA8 global that game object code compares with 0 is the debug console's g_pHelicamBlocker (void*): an int declaration produced cmpwi where retail has cmplwi.
## Decided
Retail materializes `g_pGameManager82DE3EA0 != 0` as a bool (cntlzw/extrwi/xori) before testing it; a local `bool bHaveGameManager = pGameManager != 0;` reproduces that.
In the code: src/shared/gameobjectmanager/cManagerBase.cpp, cNonGameBase.h (game manager placeholder and g_pHelicamBlocker extern now live there), cSpawner.h (m_nUniqueID is unsigned).
