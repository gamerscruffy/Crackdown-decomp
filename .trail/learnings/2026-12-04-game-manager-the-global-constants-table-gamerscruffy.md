---
title: "Game manager: the global-constants table, the RWS send idiom, and header inlines placed in other files' ranges"
author: Gamerscruffy
date: 2026-12-04
branch: main
cost: { minutes: 38, tokens: 414883 }
id: l-b257723a
scope: repo
status: active
src: agent
touches:
  - src/shared/gamemanager/cGameManager.h
  - src/shared/fundamental/tGlobalConstants.h
  - functions.csv
  - src/shared/rws/message.h
  - tools/objdiff_map.txt
  - src/shared/vfx/ParticleSystem/cParticleEffectManager.cpp
  - src/shared/core/LinearFuncs.cpp
  - src/shared/gamemanager/cGamePrototype.h
---

## Decided
- The zero-filled table at retail 82C3E4C4 is Fun_Runtime::tGlobalConstants g_GlobalConstants (RuffKing/Burn: a struct with a constructor, `static` in the header so each including TU gets its own copy and initialiser). Only cGameManager.cpp includes fundamental/tGlobalConstants.h; cGameManager.h must not, or every game-type TU gains an extra dynamic initialiser.
- Retail's message send is always inlined: build a CMsg {Id, pData 0, nDataSize -1, nToId 0, bSendNetworked 0}, skip if Id == the sentinel at 82E08EB4 or Id's linked-handler head is null, else call 82710498. Modelled after CD2's decomp as RWS::CMsg(const CEventId&, int), RWS::g_pNullMessage, RWS::_SendMsg and inline RWS::SendMsg in rws/message.h.
- The global-namespace cGameManager (size 0x2C0, cNonGameBase + GDb::cDebugPageHandler) is not Burn's/RuffKing's 0x10-byte GMan::cGameManager; only the timer statics and message names carry over.

## Watch out
- A cGameManager vtable slot whose code sits in another game type's address range (Virtual_124 8238D428 is in cSphereGame.cpp's range) is a header inline; define it inline in cGameManager.h.
- Several cGameManager slots (82389238/58/70, 8238A8B0) have no functions.csv row (no .pdata), so the build cannot score them.
- Game-type spawn functions (823876D0 cDeathMatch, 82387880 cSpectatorGame, 82387A30 cDemoGame) pass pProto straight in as the constructor's attribute-packet argument; the prototype/packet type relation is unresolved, and derived deleting destructors (e.g. cDemoGame 8238C120) only get emitted once those constructors exist.

In the code: src/shared/fundamental/tGlobalConstants.h, src/shared/rws/message.h, src/shared/gamemanager/cGameManager.h/.cpp, cDemoGame.h/.cpp; tGamePrototype<T>'s folded deleting destructor 8238CE50 is mapped in tools/objdiff_map.txt.
