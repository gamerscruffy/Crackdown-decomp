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
- AILib SpawnNPCWithScript 82141DE8 / SpawnNPCAtNamedLocationWithScript 82141E48 need the cNonGameBase -> cScriptHost (+0x20) conversion; SpawnNPCIntoVehicle 82141EA8 needs 8213C980, 822B74A8 and vcalls +0x150/+0x178 of the character. (SpawnNPC, ...WithMatrix, ...AtNamedLocation are written.)
- S93 triage: enum exposers 82153D38/82153DE0/82153F08/82153F98/82154008 (+8214A690/8214A778/8214A858, 38 callers of 82564F98 total): helper args (r3 unused ctx, r4 lua_State*, r5 name, r6 len, f1 value); no direct callers (table-referenced), owner file unknown.
- S93 triage: 821424D0 ShouldScaleSpeedWithDistance needs script-host +0x124 safe-ptr type and the class at 830A33AC; 82142090/82142158/82142228 are default-arg thunks (Linear_82AFB7D0/820/870, names unknown); 821331A8/82132F38/82134008/82134448/821383C8 MakeNew need inlined ctors of unmodelled classes (cSpawnPoint etc.).
- cCharacterEntityIF.h / cMission.h use user-approved FILLER arrays (0xA90 / 0xD0) because their base chains are unmodelled; replace with real fields when cCharacterInterface..cCharacterEntityIF (0x150..0xAB0) and cBaseMission..cMission are modelled.
- Profile MakeNew (82207D10 cRooftopRaceProfile, 8220DB28 cCheckPointMissionProfile, 8224E1B0, 8229ACB8 ...): inline CAttributeHandler-derived ctor + vtable (825D4E18 slot0, HandleAttributes etc. unwritten) + static default arrays; need the class's virtuals first.
- Audio profiles (82263xxx MakeNews, cAudioBaseProfile 8226F168..8226F7A0): 4-vtable multiple inheritance, base ctor 8226F450, helper string/hash container 8270xxxx (8270E378/8270FD48/82710028/827101E0) unmodelled. Model the 8270xxxx container + cAudioBaseProfile first.
- Enum exposers (82153D38.. 8214A690.. ~38): each is slot 2 of a per-enum static object's vtable (triplets {821ebd70, name getter 8213F388.., enum fn} at 8207C07x/8207C10x, objects built by StaticInit_DerivedObject_* over base ctor 82564DB0). Needs the base class (825649E0..82564F98 exposure module: name unknown) and its vtable slot names before the 38 can be written; helper 82564F98 = ExposeSetTableNumber is done.
- cTimeOfDay (82565B88 ctor, 82566188, 82566D00, 82566E28/82566F20 = post AIE_TODDAWN/AIE_TODDUSK, 825665D8 attr handler): need cSmallBlockAllocator.h (alloc 82140960, free 821409C0, instances 82BACF90), cAIEventManager::Post 82140A40 (+0x84 list, +0xA8 count), cTimeOfDay base chain. Write the allocator + Post first.
- HUD_cConfig.cpp 82404E18..82405690: string-keyed map getters; need cConfig/value classes, no reference in CD2.
- S95c cTeam: CanReplaceEnemy 8216FF58 needs RecallDamageCaused 8216DA28 (calls 8217AA80 = lookup in container at character IF +0xBC8, record float +0x18; container class unknown) and the score function 821F39E8 (also used by SortEnemiesByPriority); IsAnyoneWithinActivityVolume 8216DAC8 needs cActivityManager (global 82DE2338, 821324A8 getter, 82136200 volume test, unmodelled). CanSee 82155BB8 declared only.
