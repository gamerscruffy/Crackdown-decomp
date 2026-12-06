# Blocked functions and open regressions
One line per blocker: what it needs. Delete a line once it is resolved. `HANDOFF.md` holds only the current session's status and next step.

## Regressions
- `LoadPlayerChunk` `8254DFF0`/`8254DDC8` lost MATCH (LTCG no longer folds `nPlayer=0`); bisect `src/shared/savegame/` changes.

## Script
- 825649E0..82564F98 Lua glue/expose helpers: owner file unknown (`CreateReadOnly` 82564E10, enum setter 82564F98 with 38 callers).
- `cScriptManager` ctor 8255E348: needs the class layout (uses a vector<cStringc> push_back at 825633C0).
- `OnEndPlay` `8255FBF0` + `82561F40` + dtors `82560628`/`82561A68`; `82561268`; `cScriptManager` callstack dump `8255FF30`/`82560008`/`825604B0`.
- `8217xxxx` Lua glue thunks.
- `cScriptProfiler::Stop(const char*)` 82563078 builds `cString` inline (retail calls 8213C638 out of line). Start/Stop(wchar)/OnHook/map insert/_Insert/dynamic initializer still differ.
- Map rows missing from functions.csv: find 825637D0, const_iterator::_Inc 82563878 (no .pdata). Don't add objdiff_map lines for them: pediff raises a KeyError.

## Sim
- `cTODNotification`/`cTimeOfDay` 825652B8..82567340: need the `cFunctorFactory.h` expose registration and the cTimeOfDay base chain.

## Savegame
- Save `8254E1A0`; `cIORequestQueue::Update` `8254F348`; `ShowSelector` `82551A88`; `Skip` `82553D10`.

## Other
- `MakeNew` of `cDemoSettings`/`cPersistenceProfile`/`cAudioLogicRWSScriptObjectInterface`.
- `rtwubershader.cpp`, `cGameManager` game modes, `cNavigationManager`/`cMission` layouts.

## SpeedTree
- `cSpeedTreeForest` dtor 82568420 (inlined CAttributeHandler dtor), `TickUpdate` 82568798, loader 825684C8 and 825680E0..825699C8: need the tree class (0x246A0 bytes, `g_SpeedTrees` elements), cBundleReader and the Havok entity calls.

## AI Team
- `cTeam` ctor 8216D0D0: needs the type of 82DE23B4 (array of 0x19C-byte records at +0x20). `IsEntityMemberOfTeam` 8216D820: entity vtable slot +0x1C8 (RetTeam) unmodelled. `AddEntity`/`RemoveEntity`/enemy functions: need cMemberInfo/cEnemyInfo ctors, AI event classes and cCharacterEntityIF helpers (82155BB8). `OnEvent` 82170928 (slot +0x08): event type unknown; cScriptHost slots +0x04..+0x14 (RetExposeTables, OnEvent, +0x0C, RetName, RetDebugString) not declared yet.
