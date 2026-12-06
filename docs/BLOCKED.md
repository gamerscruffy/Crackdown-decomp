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
- cTeam script names (registration 8216C098, name follows its address): IsEnemy 8216D8B0, IsFriend 8216D910, RetTeamSide 8216D970, RecallDamageCaused 8216DA28 (8217AA80 lookup), IsVisible 8216D9A8, IsAnyoneWithinActivityVolume 8216DAC8, RetVehicle 8216DB70, IsAnyoneInVehicle 8216DBE8, IsEveryoneInVehicle 8216DC50, RetDriver 8216DCD8, RetNumberOfMembersWhoCanSeeEntity 8216DD58, RetBestEnemy 8216E148, RetBestEnemyDispersed 8216E240, RetBestEnemyRandDispersed 8216E3C8, RetClosestEnemyWithStatus 8216E638, RetClosestEnemyToPosition 8216E6D0, AddEnemy 8216E9A0, AddEnemyWithPosition 8216EA30, RetTotalDamageToEnemiesInflictedBy 8216F278, RetEnemyInfoMostRecentlyAdded 8216F4A8, CanReplaceEnemy 8216FF58, CanAddEnemy 82170068. IsVisible/RetNumberOfMembersWhoCanSeeEntity need the inlined cCharacterEntityIF.h helper 82155BB8 (asserts m_pAIEntity; name unknown).
- cTeam `IsEnemy`/`IsFriend`/`RetRelationship` 8216D8B0..8216D970: the argument has its side record at +0x114 (not cGameBase); cTeam +0x1C is a side-record pointer (relations at +0x110 indexed by record +0x64). `SetLeader` 8216E910 (posts AIE_TEAM_LEADER_CHANGED through an unnamed cAIEvent subclass: vtable 8207B710, script registration 82BAB250 filled by 82AFEE20), `cEnemyInfo::SetStatus` 8216B380, `SetOwnedVehicle` 82170660 and the timer `AddTimer`/tick 82171E78: need cAIEventManager (82DE23A4: post 82140A40 inserts the event's cLinkedListItem after the head at +0x84 (a sentinel event at +0x68) and counts at +0xA8; unsubscribe 821E5F20; base chain unknown) and its event pool (82BACF90, alloc 82140960, free 821409C0). cAIEvent itself is modelled (`ai/aieventmanager/cAIEvent.h`).
- cAIEventManager (RuffKing PDB AI/Event/cAIEventManager.h names; retail size 0x2208, MakeNew-like 821E5988, ctor 821E59D0, dtor body 821E5DA0 via deleting 821E5CC8, Update = primary slot +0x10 821E6488, Unsubscribe 821E5F20, RemoveEvent-like 821E6800): blocked on bases. +0x00 an unknown 8-byte base (ctor vtable 8207B8E4 with pure +0x14, dtor base vtable 8207CAEC, shared by many AI classes 82142728..821AA488), Network::cNetRoleObject at +0x08, an unknown 8-byte base at +0x60 (vtable 820E5958, +0x64 = 0). Then m_lEvents sentinel cAIEvent +0x68, m_nEventQueueSize +0xA8, 141 cAIEventSubscription (0x3C, vtable 82080C6C) at +0xAC, pending +0x21B8, current subscription +0x21F4, current event +0x21F8, flags +0x21FC..+0x21FE, frame end time +0x2200 (from 82BAC938). Subclass ctors 8213FFB0 (AIE_OBJECT_APPROACHING, RetObject/RetInstigator), 821401A8 (0x29), 82140298, 82140388..82140638 (AIE_FRIENDLY_FIRE..AIE_ENEMY_DETECTED): class names unknown (CD2's are stand-ins).
- AIUtil (`ai/AIUtil.cpp`): AngleInRad/CharacterDist/CharacterPosDist/VecToYaw need Vec3 math (dot/length) and cCharacterEntityIF's position virtual (+0x0C); IsSameObject 82141560 needs cNonGameBase +0x13FC.
- `cProximityCheck` update 82172E28 (called by 821472F8): posts AIE_TARGET_IN_PROXIMITY / AIE_TARGET_NOT_IN_PROXIMITY through an unnamed 0x44-byte cAIEvent subclass (vtables 8207B740 / 8207B764, check ID at +0x40, script method HasProximityCheckID 82172C38, registration 82BAB32C) via the event pool 82BACF90 and Post 82140A40: needs cAIEventManager.
- `cTeam::RetHighestPriorityEnemyInfo` 8216E598: retail's count test is `srawi.`, ours `&~3`; marked noinline so 8216E5F8 keeps matching.
- Subtitle module 8256A590..8256F640: almost no names (only file names); ST_cInterface = vptr 820CA434 + cConsoleCommand +0x04 + std::set<ctrl*> +0x24 + object +0x30 (map<wstring,?> plus D:\local\<lang>\Subtitle.xzp load).
- Base vtable 8207CAEC (dtor-only base 82176020; subclass ctors e.g. 8217A078 = named static-init instances ReachableStopCondition 82AFD400/SimpleStopCondition 82B50C00): derived layout name char[0x100] at +4, callback ptr +0x104, registry index +0x108 (82183218 presence check, 8217AEA0 registry, count at +0x40 minus 1). Class name unknown (no PDB/CD2 hit for StopCondition): leave todo.
- AILib SpawnNPC family (82141C08, 82141CF8, 82141D60, 82141DE8, 82141E48, 82141EA8) need cAiPlayer (class not modelled; 82159F78 = set +0xA94 (a cMission-like object, IsA test of class 82E07328 via vcall +4 on its +0x14 base) and flag +0xA90)and the exposed-function signatures (unknown stack/reg layout: r7 skipped, script arg in r8). AI::Spawn/SpawnWithMatrix/SpawnAtNamedLocation/SpawnPrototype and cInfo::RetInfoByName/RetMatrix are written.
