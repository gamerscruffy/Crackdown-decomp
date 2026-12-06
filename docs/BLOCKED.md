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
- `cTeam` ctor 8216D0D0: needs the type of 82DE23B4 (array of 0x19C-byte records at +0x20). `IsEntityMemberOfTeam` 8216D820: entity vtable slot +0x1C8 (RetTeam) unmodelled. `AddEntity`/`RemoveEntity`/enemy functions: need cMemberInfo/cEnemyInfo ctors, AI event classes and cCharacterEntityIF helpers (82155BB8). `OnEvent` 82170928 (slot +0x08): event type unknown; cScriptHost slots +0x04..+0x14 are now declared.
- **cNonGameBase's +0x20 base is really cScriptHost** (vtables 820A15DC/820A15F4 match cScriptHost's 820C90B4 layout; the dtor calls ~cScriptHost 8255CF80; cNetRoleObject's 8-byte alignment puts it at +0x40). Until `cNonGameBase : ..., public cScriptHost` replaces `cSafeDeletable, cRegisteredClassPadded` (first try: unqualified `StaticCreateClass()` in cNonGameBase.cpp became ambiguous; also add overrides 8213ACD8/8213ACC8 for slots +0x04/+0x10), these stay blocked: cTeam `RetMemberWithName` 8216E798, `RetClosestMemberToPosition` 8216DF90, `RetClosestUnassignedMember` 8216E058 (entity RetName/RetScriptPosition), `sAiTimer` ctor 82171D80 (cScriptHost* -> cNonGameBase* cast).
- cTeam `IsEnemy`/`IsFriend`/`RetRelationship` 8216D8B0..8216D970: the argument has its side record at +0x114 (not cGameBase); cTeam +0x1C is a side-record pointer (relations at +0x110 indexed by record +0x64). `SetLeader` 8216E910, `cEnemyInfo::SetStatus` 8216B380, `SetOwnedVehicle` 82170660 and the timer `AddTimer`/tick 82171E78: need cAIEventManager (82DE23A4: post 82140A40, unsubscribe 821E5F20) and cAIEvent (ctor 8213FE38, size 0x40; its +0x1C base, vtable 820E5958, is the unnamed cTrivialVirtual_82459DA8).
- `cTeam::RetHighestPriorityEnemyInfo` 8216E598: retail's count test is `srawi.`, ours `&~3`; marked noinline so 8216E5F8 keeps matching.
- Subtitle module 8256A590..8256F640: almost no names (only file names); ST_cInterface = vptr 820CA434 + cConsoleCommand +0x04 + std::set<ctrl*> +0x24 + object +0x30 (map<wstring,?> plus D:\local\<lang>\Subtitle.xzp load).
