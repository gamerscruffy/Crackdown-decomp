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
- RESOLVED S116 (CAttributeHandler ctor zeroes the GUID via RWSGUID::Clear; 9 0x18-byte MakeNews match, see work/makenew_scan.txt for the rest). Still open: 8229ACB8 cStrengthSkillProfile (cNonGameBase-derived, 0x380, std::string at +0x100, five vtables) and 82298D38 cGameDamageProfile (0x88, member ctor 8231BB08 at +0x18, two vtables); 8224E1B0 is an audio profile (see below).
- Audio profiles (82263xxx MakeNews, cAudioBaseProfile 8226F168..8226F7A0): 4-vtable multiple inheritance, base ctor 8226F450, helper string/hash container 8270xxxx (8270E378/8270FD48/82710028/827101E0) unmodelled. Model the 8270xxxx container + cAudioBaseProfile first.
- Enum exposers (82153D38.. 8214A690.. ~38): each is slot 2 of a per-enum static object's vtable (triplets {821ebd70, name getter 8213F388.., enum fn} at 8207C07x/8207C10x, objects built by StaticInit_DerivedObject_* over base ctor 82564DB0). Needs the base class (825649E0..82564F98 exposure module: name unknown) and its vtable slot names before the 38 can be written; helper 82564F98 = ExposeSetTableNumber is done.
- cTimeOfDay (82565B88 ctor, 82566188, 82566D00, 82566E28/82566F20 = post AIE_TODDAWN/AIE_TODDUSK, 825665D8 attr handler): need cSmallBlockAllocator.h (alloc 82140960, free 821409C0, instances 82BACF90), cAIEventManager::Post 82140A40 (+0x84 list, +0xA8 count), cTimeOfDay base chain. Write the allocator + Post first.
- HUD_cConfig.cpp 82404E18..82405690: string-keyed map getters; need cConfig/value classes, no reference in CD2.
- S95c cTeam: CanReplaceEnemy 8216FF58 needs RecallDamageCaused 8216DA28 (calls 8217AA80 = lookup in container at character IF +0xBC8, record float +0x18; container class unknown) and the score function 821F39E8 (also used by SortEnemiesByPriority); IsAnyoneWithinActivityVolume 8216DAC8 needs cActivityManager (global 82DE2338, 821324A8 getter, 82136200 volume test, unmodelled). CanSee 82155BB8 declared only.
- S96 cTeam ctor 8216D0D0 (name, side, destroyWhenEmpty, sideIdx): m_pSideInfo = *(82DE23B4+0x20)+idx*0x19C, owner of 82DE23B4 (AI side table) unmodelled; 8217AA80 damage-record list find (list sentinel at +4, key node+0x18, record node+8) container type unknown.
- S96 8217AA80 decoded: std::list<record> (proxy +0, head +4, size +8), node {next, prev, value@+8}; value {vptr, sdp(+4..0x14: ptr at +0x10 = key, compared with target+0x20), float}. Find = linear by key. Insert 8217A930 (list +0xBC8, record built by 8213F8F8) and merge-or-push-front 8217AAE0 (lists +0xBDC/+0xBF0; vcall slot 2 merges, then splice to front). Lists live at +0xBA8/+0xBC8/+0xBDC/+0xBF0 of the member's entity, a class PAST cCharacterEntityIF (size 0xAB0), likely cNPC/cCharacter, unmodelled: model that class first.
- S155 cAiPlayer memory methods: RememberThreatObject 8214BF30 / RememberInoperableVehicle 8214C080 differ only in store order (record vtable stored before the entity upcast); RecallInoperableVehicle 8214C140 differs in float-constant load order and register choice.
- S97 cTeam SetLeader 8216E910, AddEnemy 8216E9A0 (via cEnemyInfo 8216B380 SetStatus-like), AddEnemyWithPosition: post unnamed cAIEvent subclasses (event IDs 0x56/0x54, vtables 8207B710/8207B6C8, deleting dtors 82516C80/82484658); name/model the cAIEvent subclass family first. IsAnyoneWithinActivityVolume 8216DAC8: 82136200(mgr+0x120, pos) walks volume pointers at +0x140 (count byte +0x148) of the object at cActivityManager+0x120, which contradicts the PROVISIONAL cPersistenceController[2] at +0x120 in cActivityManager.h; fix that layout first.
- S98 cTimeOfDay TOD posters 82566E28/82566F20: source is this+0x20 (cScriptHost base) and they gate on 82DE2368+0x1CC; still need the cTimeOfDay base chain (cScriptHost at +0x20 like cNonGameBase).
- S98 cEnemyInfo::SetStatus 8216B380 (cTeam::AddEnemy blocker): posts AIE_TEAM_ENEMY_STATUS_CHANGED (0x50 bytes, vtable 8207B6C8, safe ptr to the enemy at +0x40); tail sends message {0x6C, 0} via 8258D0F0 on 82DE40A8 (96 callers; typed only as `g_pHud` PROVISIONAL in cDebugConsoleCommands7.cpp) when team side record (+0x1C)->+0x64 == 1, status 4 and the enemy's character (+0x124, -0x20) flag byte +0x234D & 0x80. Needs that broadcaster's class.
- S98 cMemberInfo dtor 8216BD30 / 8216BF20 / 8216BEA0 / 8216BB80: go through the owner's cAiTargetStack (cAiPlayer +0x994): find 821F2BB8 (target list begin/end +0x28/+0x2C, key = cAiTargetInfo slot +0x4C RetTarget) and 821F2EE8 (add target); then counters cAiTargetInfo +0x9A/+0xAA. Model cAiTargetStack's list first.
- S98 cAiTargetInfo: CanLeanOverWall 821F17C0 needs 82159258 (cCharacterEntityIF, arg pRooftopInfo + Vec3); CanUseVehicle 821F1260 needs vehicle +0xC40/+0xBC internals; Update 821EE1A0, Calc*Info 821EFDC0/821EFED8/821F01E0/821F0480/821F0998/821F0E70, slot +0x54 821EE4A8 still todo (now declared in cAiTargetInfo.h).
- S99 cAiTargetInfo: CalcFacingTargetInfo 821EFDC0 calls two unnamed helpers: 82186568 (leaf, no .pdata, owner unknown; true when two Vec3s match in x and z within 0.0001, float arg ignored) and 821F4E18 (returns {sinf(a), cosf(a)} as an 8-byte pair; RuffKing Vec2 is 16 bytes, so not Vec2). Name both first. CalcTargetPrimaryFireInfo 821EFED8 (and secondary/throw 821F01E0/821F0480) need the owner's weapon (character +0x18A0 via owner +0x124 - 0x20) and its vtable +0x3AC..+0x3BC. UpdateTargetVisibilityInfo 821EE4A8 and Update{Target*Fire,Throw,InventoryWeapon,AreaWeapon,AreaVehicle,DangerousObject}Info 821EEBD8..821EFB00 are time-sliced through 82A13D68 / 82178CA8(slot, 82DE2368+0x1F0, owner +0x9D4) / 82A13468: model that scheduler first. Events 0x32/0x33 (vtables 82081CE4/82081D08) and 0x4A..0x4D (vtables 82081FFC/82082020/82082044/82082068) still need event classes; the fire/throw updaters' events are not checked yet.
- S100 cMemberInfo: OnEnemyAdded/OnEnemyRemoved done (cCharacterEntityIF == cGameBase start; m_TargetStack +0x994; RetTarget returns cScriptHost*). Ctor 8216BB80 and dtor 8216BD30 call the member's slot +0x1C4 (SetTeam-like, (team)/(0)) on the unmodelled character vtable; the +0x40 qword is unnamed. cTeam.cpp IsVisible/RetNumberOfMembersWhoCanSeeEntity cast m_pEntity - 0x20 to cCharacterEntityIF, which now looks 0x20 off (cMemberInfo shows the entity IS the cGameBase): recheck against 8216D9A8. cAiTargetStack tick 821F29E0 needs the static counter 82DE23AC (name unknown); AddTarget 821F2EE8 needs cAiTargetObjectInfo/CharacterInfo ctors 821F5A40/821F4FE8 (object ctor stores a cScriptHost* target, character ctor converts its target +0x20).
- S101 cAiTargetObjectInfo/cAiTargetCharacterInfo headers + ctors done. cAiTargetStack::AddTarget 821F2EE8 (and 821F2D50): before allocating it reads the owner's +0x124 (cScriptHost-like, -0x20 = cGameBase), that object's +0x18A0 component (IsA class 8306BC3C at its +0x34) and clears its +0x544; none modelled. Object info slots 821F60A8/5F98/6198/6288/6450 need cGameBase vslots +0xB8/+0xBC/+0x1A8 (unnamed) and class 830747C8; 821F63A8 passes the raw cScriptHost* target to CanSee 82155BB8 (CanSee's pTarget type unclear). Char info 821F52D8/56B0/5468/5810 need owner vslot +0x1C8, 8216F3C0, 82186568/821F4E18 and cGameBase +0x104/+0x124.
- S101 cAiTargetInfo::UpdateTargetVisibilityInfo 821EE4A8: time-sliced through the unnamed singleton 82A13D68 (0x54 bytes, ctor 82A13778) with 82178CA8/82A13468 and cAiManager +0x1F0; posts AIE_TARGET_APPEARED/DISAPPEARED (event vtables 82081CE4/82081D08, slot +0x04 821EBDD0/821EBDE0). CalcFacingTargetInfo 821EFDC0 needs no-pdata vector compare 82186568, legacy GetDegrees2A0 8213EF28 and heading->direction 821F4E18 (unnamed).
- S102 AiTargetingScalars: exposure 821F3610 and the script thunks 821F4788..821F4C68 need the cFunctorFactory.h functor templates (functor vtables 820A50DC/82082134/82082138). No-pdata 821F39E8 (vector-reg args, reads a scalar set's +0x190) not identified. 82BA9090 is g_fMinusOne (defined in cDebugConsoleCommands3.cpp; HandSmall18 still externs it as g_82BA9090).
- S102 cAmbientCrimeManager (cNonGameBase, ctor 821F7C80/dtor 821F7E20, static lists at 82E03CA0): exposure 821F77D0 blocked on cFunctorFactory; SetHasEnded 821F83E8 and RetInstanceInfo 821F84C0 declared only (need the record list type, 821F9EA8 list<T>). Record creators 821F8290 (0x54 cAmbientCrimeInstanceInfo) and 821F8318 (0x50 cAmbientCrimeInstance) need the list push_backs 821F98C0/821F9DC8. Instance vtable slot +0x04 821F7010 and +0x0C 821E3748 (folded) not written; instance exposure 821F7128 blocked on cFunctorFactory.
- S103 ambient crime (EndInstance/NewType/DeleteType done S104; 821F75F0 SetUnknown4C declared only: needs clock 82DE2674). cScriptHost::OnEvent 8255D010 wraps CallMethod in a profiler counter (singleton 82A13D68, globals 82D30FE8/82D1FF20) not modelled.
- S103 interesting objects (ctor 821FD4D0 and IsInRange 821FD1C0/821FD9C8 done S105): cStaticInterestingObject ctor 821FCB08 needs RWS CAttributeHandler +0x40 / CEventHandler +0x58.
- S103 missions: cBaseMission (0x80) has bases at +0x1C (unnamed 8-byte state object, vtable 82082440: dtor 821F6E40, SetState 821F6EC8 "SetTarget", OnEnter/OnExit slots +8/+C) and +0x24 (cRegisteredClass-like, vtable 82083E20); ctor 821FF868, cMission ctor 82201230. Mission factories 821FFB68.. are cMissionManager methods (vector at +0x2C). Base class name needed first.
- S104 cAmbientCrimeManager ctor 821F7C80 / dtor 821F7E20 / spawn check 821F8848: class is cNonGameBase + m_n100; its cNetRoleObject vtable (820828EC) overrides slot +0x04 (empty) and +0x0C with 821F8DB0, a checksum accumulator (adds container sizes into +0x38, bumps +0x4A) that doesn't fit Burn's slot name OnEnterNetRoleSimulated. 821F8848 also needs 82136200 (cPersistenceController test, this = cActivityManager+0x120). NewType's inlined cSafeDeletable ctor stays out of line in ours (bl).
- S105 cAIInterestingObjectManager (cScriptHost base, ~0xBC0 bytes, singleton 82DE23BC, only +0x23C/+0x23E modelled): ctor 821FB308 / dtor 821FB518 need a pool at +0x250 (vtable 82082FB0, 0x40 x 0x1C) and 16 cSafeDeletablePointer-like entries at +0xA70, cRandGen at +0x244; 821FC060 (reaction pick) calls character vslots +0x1A8/+0x1AC; 821FD5B0 iterates a spatial query (82A17240/82A16D00, cAiManager 82DE2368+0x1C0) and needs 821FD700. cStaticInterestingObject RetScriptPosition 821FB158 reads +0xA0 (needs its RWS bases at +0x40/+0x58). cDynamicInterestingObject exposure 821FD308 blocked on cFunctorFactory.
- RESOLVED S106 (record = cAIEventSubscription, 8255D0B0 = cScriptHost::Subscribe; cTeam/cAiPlayer vehicle trios done). S105 cTeam 821706E0 (setter for m_pOwnedVehicle +0xA4, caller 82170660): after assigning, it subscribes the team to events 8 and 99 on the vehicle's cScriptHost (+0x20) via 8255D0B0 (stores results in +0xB4/+0xB8; float arg g_nLuaIntDefault 82BAAE84). 8255D0B0 allocates a 0x3C subscription record from pool 82BACF74 (ctor 821E69E0, no .pdata, args host/target/type/float) and inserts it into cAIEventManager's tree via 821E65F8; name that record class first.
- 821E61C0 (cAIEventManager::ProcessSubscription, RuffKing name) / 821E6488 (Update): need the timer API 82A13D68/82A12A98/82A12AF8/82A12B70/82A13020/82A13318/82A135F8 and replay mode 82DE3F90 + script VM 82DE403C layouts.
- S107 cAIEvent::RetDebugString 821E5610 (+ overrides 821E57B0/821E5840/821E7D50/821E8058): needs the class-membership virtual at slot +4 of cScriptHost's +0x14 subobject (checked against g_pClass_cNonGameBase 830747C8 / g_pClass_cAiTargetInfo 82DFB478) and cString append helpers 821E8CD8/821E8D28/82185618.
- S107 AI time-budget singleton: getter 82A13D68 (lazy new 0x54, ctor 82A13778, instance 82D1FF10, 90 callers incl. the cAiPlayer OnNPC* script callbacks 8214E260..8214E668 which also add a constant to float 82D1FF20). No class name found in RuffKing/CD2; callers' strings (82144440 "Total Estimated Time", 82146A98) may name it.
- S110 cEnemyInfo ctor 8216AD88 / SetStatus 8216B380 / cTeam::AddEnemyWithPosition 8216EA30: each ends with a g_pHud (82DE40A8) message post 8258D0F0 ({0x6C, entity}) when ((cTeam+0x1C)->+0x64 == 1, status 4, entity +0x124's owner byte +0x234D bit 7). cTeam +0x1C is dereferenced as a pointer here (header calls it int m_nTeamSide), the HUD class isn't modelled, and SetStatus / AddEnemyWithPosition also post 0x50-byte AIE_TEAM_ENEMY_STATUS_CHANGED / AIE_TEAM_ENEMY_ADDED events (vtables 8207B6C8 / 8207B638, cSafeDeletablePointer<cGameBase> at +0x40, shared deleting dtor 82484658).
- S110 cMemberInfo ctor 8216BB80 (cMemberInfo(cTeam*, cGameBase*): +0x34 team, +0x40 = 820ED4C0 double, then entity vslot +0x1C4(team), then OnEnemyAdded per enemy) / dtor 8216BD30: entity (cGameBase) vtable slots +0x1C4 (team setter?) and +0x1C8 (team getter, compared with the team in AddEnemyWithPosition) aren't modelled or named (no CD2/trail hit).
  Same blocker: cTeam 8216D820 (IsA(cAiPlayer) && entity vslot +0x1C8 == this; caller 82170928).
- S111 cTeam::AddEntity 8216D2E8: needs entity vslot +0xC4 (bool gate, also used by OnEvent) and 822B74A8 (character-interface setter, takes cTeam+0x1C and stores it at entity +0x114: more evidence +0x1C is a pointer), plus the blocked cMemberInfo ctor. Event side is ready (cTeamMemberAddedEvent).
- S111 cTeam OnEvent override 82170928 (vslot +0x08): needs 821501A8, 8216D8B0 (no .pdata), blocked 8216D820 and entity vslot +0xC4; its helpers 82170190 OnNPCInFriendlyFire / 82170410 OnNPCAttacked / 821702E8 / 82170538 need the S107 time-budget singleton 82A13D68 and 0x60-byte NPC events with out-of-line ctors 82140388 / 82140568.
- S112 cTeamManager: IsEntityMemberOfAnyTeam 821714D0 (no .pdata) tail-calls entity vslot +0x1C8 (entity vtable unmodeled). Exposure 82170E10 and cTeam functors 82170CD0 (RetMember) / 82170D70 (RetEnemy) blocked on cFunctorFactory (functor vtable 8207B324, list insert 82563908).
- S112 cTeamManager team update 82171570 (cAiManager::Update 821472F8 calls it: deletes m_bDestroy teams, else runs 8216B518 on each cEnemyInfo and clears +0xBE): needs 8216B518 (cEnemyInfo visibility update: entity vslots +0xC4/+0xBC/+0x0C, posts 0x50-byte team events 0x52/0x53 with vtables 8207B680/8207B6A4). 821714E0 (removes an entity from every team's enemy list via 8216F338 + RemoveEnemy) and 8216F338 (no .pdata, enemy-list contains) have no name evidence.
- S113 cTeam::AddEntity 8216D2E8: needs entity vslot +0xC4 (bool gate), unnamed 822B74A8(entity, m_nTeamSide) (11 callers), cMemberInfo ctor 8216BB80 (todo), pool alloc 82140960 (no .pdata) and a local cSafeDeletablePointer<cMemberInfo> (vtable 8207B734). Enemy list walk +0x80..+0x70 calls cEnemyInfo::AddDamageFromMemberMemory.
- S113 8214B868 is vslot +0x18 of vtable 8207BB20 (ctor 8214A900, dtor 8214ACE8; base vtable 8207BAE8, ctor 821540B0, base slot 821544E8): takes a cAiPlayer, calls its vslot +0x68, team(+0xAE8)->RemoveEntity, UnsubscribeFromEvents, ReleaseOwnedVehicle, then the base slot. No class-name evidence for the owner (spawns cAiPlayers via GOM in 8214B590).
- S113 cEnemyInfo::SetStatus 8216B380: status 5 stamps m_fLastSeenTime from game time 83071084, clears team +0xBE, sets +0xC8, posts cTeamEnemyStatusChangedEvent (pool alloc 82140960). Blocked on the tail: team +0x1C pointer ->+0x64 == 1 and status 4 reads entity +0x124 (less 0x20) byte +0x234D bit 7, then 8258D0F0(*82DE40A8, {0x6C, 0}) (96 callers, unnamed). Same sink blocks cEnemyInfo ctor? 8216AD88 and AddEnemyWithPosition 8216EA30. cMemberInfo ctor 8216BB80 needs entity vslot +0x1C4.
- 82442800 cAchievementAndLeaderBoardInfoHandler::MakeNew: ctor calls XL_U_cSingleton<?>::GetInstance (82211A68; 0x15F8-byte cUpdate-derived singleton, ctor 82440D38, vtable 820AC94C) whose class is unnamed (S117).
- S118 cAiPlayer::MakeNew 8213F968 (cAiPlayerPrototype : cCharacterEntityIF::cCharacterEntityIFPrototype, 0xD0, vtable 8207C0E4, HandleAttributes 82150810): ctor fills +0x90..+0xA0 by re-reading a non-const float global at 82BAAE94 (raw .data word 0x64; next to g_nLuaIntDefault 82BAAE84), unnamed. +0xA4..+0xB4 = 0, +0xB8 0.3f, +0xBC 1.0f; +0xC0 resource (attr 0), +0xC4 bool (attr 1).
- S118 cGameBase prototype ctor 82397BB0 (10 MakeNews: cTargetMarker 821F25D8, cPhantomBody, cAITrigger, cCharacterPickup, MakeNew_8239DCA0...; vtable 820A188C): needs 82711D98 (attribute block lookup, also called by cObjectPrototype's ctor, arg string 820848D8; result at +0x80) and 82397C80 (540-byte ctor of a +0x70 member: model/anim resource names "RX2"/"proptd"/".anm"), both unnamed. +0x84..+0x90 = float 82C3E5A4, +0xA0..+0xC4 = 82C3E5A8 (byte-counted loop of 10).
- S119 cGameBase::~cGameBase 82395F48 (5 vtables, then cNonGameBase dtor): needs 82257BE0 (releases the +0x184 audio handle; audio module unnamed). 82397C80 = per-LOD "RX2" resource table filler (4 slots, LOD index from 823A3FF8 "_lod"/"shad"); no name in 2006/2007 builds.
- S123 cTeam::AddEnemyWithPosition 8216EA30: first calls cGameBase virtual +0x1C8 (returns the entity's team; compared with this), but cGameBase's vtable is modeled only to +0x108. Rest is known: FindEnemyInfo, SetStatus 8216B380, RetNumberOfMembersAssignedToEnemy, CanReplaceEnemy, cEnemyInfo ctor 8216AD88 (cTeam*, cGameBase*, const Vec3& built from xyz, int nStatus, unsigned nOrder = m_nUnknownC4++), new(0x90, 0x26, cTeam.cpp, 0x3C2), AllocateInline event 0x50.
- S123 cEnemyInfo::SetStatus 8216B380: body is known (cTeamEnemyStatusChangedEvent post via out-of-line Allocate), but the tail calls 8258D0F0(g_pHud, {0x6C, 0}) (96 callers, HUD message post, unmodeled) when the team's +0x1C->+0x64 == 1, status == 4 and the entity's +0x124 safe pointer target has bit 0x80 at +0x234D.
- S123 cTeam::AddEntity 8216D2E8: calls 822B74A8 (script name SetTeamSide) on the entity, but that method's this has an intrusive node at +0x100..+0x110 and the side pointer at +0x114, which clash with cGameBase::m_Transform (+0x110). So it belongs to the unmodeled AI character class. cTeam::m_nTeamSide (+0x1C) is really a pointer to a side object with a list head at +0xF0. Also needs the cMemberInfo ctor 8216BB80 (todo).
- S123 cTeam OnNPCInFriendlyFire 82170190 / OnNPCHeardSuspiciousSound 821702E8 / OnNPCAttacked 82170410 / OnNPCDetectedEnemy 82170538 (script posters): each charges an AI time budget: GetInstance 82A13D68 (singleton at 82D1FF10, 0x54 bytes, ctor 82A13778; the 'Total/Estimated Time' debug page 82144440 reads it) then a static float at 82D1FF20 += a constant. The singleton class is unmodeled (only grab-bag stand-ins exist).
- S124 821716C8..82171AA0 (between cTeamManager.cpp and sAiTimer): a cubic Hermite curve (4 Vec4s at this+0x10 p0/p1/t0/t1; 821716C8 Eval(t, Vec4* out), 82171960 builds a Mtx from position + normalized tangent with up 8306F4A0). No name/file evidence (no vtable, no strings, no Burn/CD2 hit); callers 821B8808/821B84D0/82515D90/82136118.
- S124 8216A3B0/8216A460/8216A510 are helpers of the unmodelled traversal-service code (callers 82169F98/82169F38, near script Traverse/Cancel/EvaluatePosition). 8216A698/8216A700 and 8216A788/8216A7F0 are new(0x58)+deleting-dtor pairs (vtables 8207C4E0 / 8207B5C8) over unnamed 82A4xxxx/82A2xxxx bases (82A44948, Linear_82A20960); 8216A700 clears 82DE2368->+0x1C4. No class names.
- S124 UPDATE: cGameBase vslot +0x1C8 is `RetTeam` (script thunk 821848D8; slots +0x10C..+0x1C4 now placeholders in cGameBase.h). 8216D820 IsEntityMemberOfTeam MATCHED; the +0x1C8 part of the S110/S112/S123 blockers above (8216EA30, 821714D0, 82170928) is resolved. Note: IsA on a cGameBase must be `static_cast<Fun_Runtime::cRegisteredClass*>`, not via cScriptHost (extra addi).
- S124 821735F0 (new 8-byte object, vtable 8207B5B4, +4=0; allocator 82185520) and its slot +0x0C 82173648 (filter: StoreFloatFromFn, 82DE2368->+0x158->+0x50 table, 821C9170): unnamed functor class next to cDangerousObjectManager; no name evidence.
- S128 8239A748 cManagerBase::Spawn (vslot +0x28): needs unmodelled cActivityManager calls 821323C0 (likely Burn RetLowestPriorityObjectOfType(class)), 82134978 (float priority of a spawner), 82131198 (takes spawner); no CD1 names.
- XUIFE_G_cGameWorld.cpp: 82613CC8 (DynamicEntity attr parser, 1112 bytes), 82614228/82614298/82614300 need the XUIFE_U_cSingleton (8268CD00), string member +0x1A4/+0x1A4.. and the cMemoryBlock/Mtx-copy model; DynamicEntity layout only models +0x1C4 clump so far. 826141A0 TermClump is functional only (160/136): ours caches m_pClump in r30 across the calls (retail reloads 0x170(r31)), forcing a helper prologue with frame 0x70 vs retail 0x60.
- 82300AD8 (cBaseActionIF, sends msg to cActionManager 822D67C0): cActionManager/message types unmodelled
- PartNameStatics.cpp StaticInit_PartNames_* loop anchor (+0xbc vs retail +0xac): tried store reorder, char* base, nested str struct, std::wstring placement-new — all fail; anchor follows last 32-bit store. diff tool hides d-form displacement diffs.
- cMission OnLoad/OnSave 822018A8/82201908 (script wrappers, this-0x24 host) and ctor 82202B30: cBaseMission chain unmodeled (cMission is filler).
- cMission/cBaseMission MAP (S131, from retail ctors): cMission ctor=82201230 (calls cBaseMission ctor 821FF868; vtables 0:82083E28, +0x14:82083E6C(cRegisteredClass), +0x1C:82083E74, +0x24:82083F20 [slot0..: 82201650,82201698,..OnLoad 822018A8,OnSave 82201908,..]; cString@0x80 (from const char*), byte@0x9C, +0xA0=0, +0xA4=arg, +0xA8=0, floats 0xAC/0xB0, +0xB4, vector@0xB8 (begin 0xBC), +0xC8=0). cBaseMission vtable 82083DC8 ctor 821FF868, size 0x80, vtables +0:82083DC8 +0x14:82083DFC +0x1C:82083E04 +0x24:82083E20. cBaseMission(821FEFF0)=other ctor w/ vtable 82083E90 (hmm: separate class). 0x70-byte object built by 82202B30 is a spawn-info (cInfo@0x14, matrix@0x20, flags@0x64), added via vector at cMission+0xB8 by AddSpawnInfo 82201E78. CD2 layout (0x3C0) is NOT applicable.
- cCharacterEntityIF RetNearest*: all written (see ai/cSpatialQuery.h) except 82156CE0 RetNearestValuableProp, which needs the +0x34 member (slot +4, id 830A771C) modelled and vtable slot +0x420 (float).
- 82264340/822643B0/82264478/82264568 (script PlayVocal/TestSound/TestSoundByName/PlaySoundFromPosition): callees 8227C3F0/8224F580/82258440/822580A0 and their audio tables unmodeled.
- 82147E00/82147EB8/82148040/821485F8 (script SpawnAiVehicle*): need 821478E0/82147A00/82148770 and cAiManager vehicle tables; deferred.
82208908/82208A50 cRooftopRaceMission InitRace/TermRace: unmodeled 0x44-byte tracker object (two strings), registry at 82DE23CC+0x4B20 (821EB298)
826A2110/826A0550 IsInTriggerZone: owner zone classes and the entity/vehicle accessor they inline are unmodeled
- 821698C8/821699F0/82169D28 (script Traverse/Cancel/EvaluatePosition): cTraversalService request class (ctor 82168888, 0x440) and its deque (82174730/82175848) unmodeled.
825044F8 GatherNearestObjects / 824D9660 RetGetClearPosition: owner classes unmodeled (members at +0x1658; helpers 821F3AF0/8213F1A8)
- HandleAttributes: retail's loop test holds zero in a register (li/subf), ours folds it: 8 bytes short on 8220EAB0/82207DC8/824EFB90; not solved
- 821EFED8/821F01E0/821F0480 (CalcTarget Primary/Secondary/Throw): unmodelled weapon vtable slots.
- Update*Info time-budget functions: singleton behind 82A13D68 unmodelled. 822D8CA0 (CanCarry): unmodelled +0x34 interface, slot 0x3D0. 82605F08 (IsCollisionLoadedAt): template tree query 82136C90.
- 8220EA20/8220E788 (cCheckPointMission): manager 82DE3F3C unmodelled. 82298D38 (cGameDamageProfile::MakeNew): class unmodelled. 824394B0 (cStorage ctor). 825B9ED0/825B9F60/825BA370 (cGlobalLightManager). 82297560 (cMemoryBlockList::Init): allocator descriptor unmodelled.
- 2026-12-11: HandleAttributes 825896E0/82585560/825449B8/825DA358 (unmodeled profile tables); 82605F08 (tree-query template); 822D8CA0, 826A2110 (cGameBase+0x34 IsA interface); 821EF778 (4 unnamed callees); 821F6838, 82298CF0 (unknown class / inventory list); 825B9F60 (cGlobalLight ctor/reset).
- 2026-12-11: script methods with unmodeled owners/helpers: 821F1260 (cGameBase+0x34 IsA, 822B75C0, 821A93A0); 821FB870 (custom hash container, node alloc 821FDE48); 821F91B8 (unnamed singletons 821FA2D0/821FA3D8); 82147E00 (spawner 821478E0, 821858C0); 82292770 (owner unknown, VMX matrix).
- 2026-12-11 (update): the "cGameBase+0x34 interface" is just IsA(); 826A0550/826A2110/822D8CA0 are done. 821F1260 still needs unnamed 822B75C0, 821A93A0.
InitRace 82208908 (cRooftopRaceMission), mission OnGuardAlerted/OnKilled/OnFinaleMissionCompleted, TestSound(ByName): need unmodelled HUD/audio/mission types.
MakeNew todo: cTransformingTruck 82480F28, cLOD4Environment 826035C8, cBillboard 8251EFD8, XUIFE_cGameDynamicEntity 8260FF90, cAudioPositionProfile 8227D2E8: need unmodelled base ctors/interfaces.
- cCarProfile/cEightWheelerProfile handlers (824A92C0, 824A9590): base ctor chain through unmodelled 824B08B0.
- 826A3180 cPopulationZone::MakeNew: calls unnamed 826A4820 (zone creation on the manager at 82DE44F8).
- 82146E10 cAiManager handler (cString/cStringc work on string at +0x19C), 825E6E00 cParticleEffectResourceHolder (needs resource-entry types): not attempted. 825419B8 is cSkillProfile's ctor, not a handler.
- 24 XUI header inlines are functional only: build skips CIL-module symbols (work/xuicmp.py shows 19 identical to retail); needs a tools/ objdiff_map entry, user's call.
- 24 XUI header inlines are functional only: build skips CIL-module symbols (work/xuicmp.py shows 19 identical to retail); needs a tools/ objdiff_map entry, user's call.
- Xui CXuiClassBase<T> Create/DestroyInstance todos (12): element classes lack member ctors/dtors (retail calls ??_G, e.g. 826DD6D0).
- 2026-12-11 cAfterLightData::HandleAttributes 825BD0B8: cases decode with work/hcases.py, but after the loop it builds rotation matrices (Mtx::RotateSet + VMX concat) from the +0x100 angles; that post-processing is not decoded.
- 2026-12-11 cVoAProfile 82585560 (helpers 82585D08/82586170/8258D748/8258D7D0 unnamed, entry struct unmodelled) and cStaticInterestingObject 821FCE88 (8213BB60 unnamed, nested blocks + manager globals): handlers deferred.
- Script AddTargetPosition 82168E50 (table 821682E0): owner class unmodelled; inline push of {vec4, cSafeDeletablePointer} into a 1-element fixed vector at this+0x3A0.
- Script GetNextCheckpointPosition 82207A68: calls unsplit 822076D8 and walks an unmodelled checkpoint list at this+0xD4.
8227D0E0/822703B8 cAudio{EmitterGroup,ControlValue}Profile::HandleAttributes: base cAudioBaseProfile (8226F648 handler, 0x60 bytes) has unmodelled subobjects at +0x18/+0x20/+0x3C.
- 8238E230 cJammerZone / 8238F100 cRollItGoalZone HandleAttributes: chain to 8238E390 ("CSystemCommands" base handler); zone base between cZone (0x38) and +0x70 unmodelled.
- Other remaining attribute handlers (work/hinfo.txt: props, grenades, audio, cCar, weapons) chain to unmodelled base handlers (82525248, 82363238, 82139EC0, 8251B480, 82271E60).
- 8247D2C0 (cCharacterPickup proto handler, +0xD0/+0xE0/+0xE1), 82488CD8 (cDynamicBody), 82533540, 825D56D0, 8247DE28: chain to cGameBasePrototype::HandleAttributes (82397EA0, now functional) but their prototype subclasses start at an unmodelled size (>0xC8, phantom-body prototype layer unknown); not written.
- 82395F48 (cGameBase dtor body: releases audio handle +0x184 via unnamed 82257BE0, then ~cNonGameBase): cGameBase has no declared virtual dtor and 82257BE0 is unnamed; not written.
- 82397BB0 (cGameBasePrototype ctor, size 0xC8: +0xA0 array of 10 floats from DAT_82c3e5a8): needs 82397C80 (todo, LOD loader on the +0x70 sub-struct) and the +0x80 attribute name string; not written.
- 82397C80 (called by cGameBasePrototype ctor 82397BB0): 540 B, std::string/cStringc temporaries, RX2/proptd lookups, several unmodeled callees (821EBAB8, 82712858, 82AB*, 8213B*); blocks 82397BB0.
- 8247D698 (cCharacterPickup init, 580 B): physics callees 8294E030/82317F80/829887F8/8298CFB8/82981E40, unmodelled vtable slot 0x1BC and a physics-body vtable call; blocked until the physics body type is modelled.
- 82532788 (cTeleporterDoor? method, this+0x8f4 test): callees 82521990/82520EE0/82520E48 unmodeled
- 82533368 (cTeleporterDoor method, singleton 82DE2678 + callees 82390EF0/823913D0): callees unmodeled
- 82533430 (cTeleporterDoor method): same unmodeled singleton callees 82390EF0/82391118/823913D0
- 8252A4F8 cSlidingDoor Spawn: tail-calls Linear_8252A6C8 with inlined 0x910 sub-object init (0x28 bytes zeroed + vtable 8207C61C); not modelled
- 825346D8 (replay module, sends unnamed CEventId at 830B3914): module/event unmodeled; 82534000-82536000 is the replay system (.replay/.rap strings)
- 825361D0-82537xxx replay family (cReplayBinIn/BinOut/IndentedOutput): no member-name evidence in CD2/pdb_refs, cFile/ReadFile callees unmodeled; revisit if names found
- 8252B548 (cTrafficLight HandleAttributes): needs colour-unpack helper 822834D0 + cGlobalLightManager::RetTypeFlag signature; skipped S170.
- 82529EE8 (cHingedSpawnDoor HandleAttributes): needs 822834D0 vector-attribute reader signature (same as 8252B548).
- 825478C0 (cSkillPickupManager pool-resize, 0x1C-byte slots/64-byte items): class entirely unmodelled; needs 82547610 owner first.
- S170 probes, all unmodelled owners/helpers: 825821E8 (cTriggerComponent factory), 82585D08 (cVoAProfile factory), 8257F450 (cTargeting init), 825603A0 (cScriptManager realloc), 825F65C0+ (cParticleEffectNode.h factories, ctors unnamed), 821698C8 (cTraversalService deque insert), 821504C8 (cAiPlayer attack test; 82155980/822B75C0/8214BE50 unmodelled).
- 82272AD0 cAudioEngineProfile ctor: needs unmodelled sub_8213BFF8 string init, AudioPlatform helpers 82258948/82258F28; skipped (S170)
- cProfileData*/cAnimationProfile handlers (8223B6B0, 82213E88, ...): need std::map<int,...>::operator[] 82248B30 + setters 82214A80/82214AE8 (animation profile module unmodelled); skipped (S170)
- 8238E390 zone base attribute handler (shared by cJammerZone/cRollItGoalZone): base class unnamed + 8213BB60 matrix reader unmodelled; skipped (S170)
825B6F48 cTracers handler: std::vector<0x50> helpers 825FA438/8239D8F8/825F5CD0 unmodelled
824B14C0 cSixWheelerProfile handler: trailing RWS::_SendMsg 82710498 unmodelled
- 825D9E58 cVFXSurfaceProfile::HandleAttributes: cString helpers 8213C638/8213BFF8 + 825F55A8, global 0x68-byte record table.
- 82271E60 cAudioEmitterProfile::HandleAttributes (1864 B): sscanf/alloc sub-modules 82381650/82258948/82258F28/82259250/8224EF40 unmodelled; skipped.
- 8251B480 cProp::HandleAttributes (3280 B): ~40 cases fine, but tail is VMX matrix build (RotateSet + sub_82378A70 x3, 822834D0 vec reader, 825E3E60/825B9ED0 lookups) unmodelled; skipped.
82498170 cTrajectory: constructor (not handler), class unmodelled, base 8298C6C8 unmodelled
825D6A70 cAmbientVFXSpawner handler: unmodelled +0x7c effect instance vcall 0xAC, 8229AE88, 825D6BB0
82133618 cSpawnPoint handler: 1892B, unmodelled singletons/RTTI checks, 823925C0/8239E560/821305A0
825BBFA0 cLightData handler: 2908B, 822834D0 vector reader + Mtx::RotateSet + 825B9CE8
8224E3C0 cAudioSurfaceProfile handler: 2940B, 8224EF40/8224DE40 stack triples, 0x534 record table
822746F8 cAudioLandVehicleProfile handler: 2220B, 822834D0 + 8224F040 SetPair + nested slot lookups
825BD0B8 cAfterLightData handler: 822834D0 vector reader + RotateSet (same as 825BBFA0)
82492448 cPhysicsUniverse handler: VMX gravity vector store at 830987F0, 8298D768, 8248E8A8
- 824B1AD0 cCarDamageProfile::HandleAttributes (2416 B): 12 cases use 822834D0 (vector read, 16-byte aligned copy).
- 821E3508 cAIAnimEventProfile / 82213E88 cAnimationProfile handlers: resource-handle ops 827101E0/82710028/8270FD48/827102D0 unmodelled.
- 824B0A50 cRigidBodyProfile::HandleAttributes (2128 B): ~20 cases use 822834D0 vector reads plus nested switches.
- 823649D0 cShrapnelGrenade::HandleAttributes: builds a name lookup via unmodeled 8270FD48/82710028 + RWS::_SendMsg message struct.
- 82213E88 cAnimationProfile::HandleAttributes: script message lookup by name (8270FD48/_SendMsg/LinkMsgToEventHandler) not modeled.
- cTrafficSpawnPoint::MakeNew 82134008: needs the cSpawnPoint / cGlobalLightSpawnPoint base chain modelled (inlined ctor, members 0x10-0x60); it returns 0.
- 824EBA10 cWaterZone init (not an attribute parser): needs the water phantom shape class (vtable 820B3920), 8213C980, 82185FF0 and the manager at 82DE3F28.
- Audio profile virtuals 8226F000-8227A000 (e.g. 82271D78, 822725A8, 82272620): cAudioBaseProfile chain unmodelled, no name evidence.
- cWaterZone/cStuntZone/cPickup/cStaticInterestingObject ctors (824EB7A8, 824EC490, 824EFD98, 821FCB08): classes derive from cNonGameBase etc. whose intermediate base ctors are unmodelled; a derived ctor would auto-call the wrong base.
82565B88 cTimeOfDay ctor blocked: seven-class base chain and script-host members unmodelled.
82373DD8 cExplosionManager ctor blocked: second base at 0x100 plus fixed-pool containers unmodelled.
- 82510690 cPopulationManager ctor: allocates unmodeled cNetRoleObject-derived (0x1a0, sub-objects 82513DE8) and 0x600 object (82511460).
- 82220578 cCharacterAnimSetManager handler: 38-case switch is easy (deg->rad 8206F070, stores 0x100..0x1E4/0xFC8..0xFD0), but then a CSystemCommands resource walk (GUID lookup, head/body/B_PSKL names) and SIMD sprite setup on unmodelled 0x28-byte pools at +0x16C/+0x174 (8233CCF0)
- wcscmp (user decision): row/map 82ABAED0 is named wcscmp but folds A-Z (it is _wcsicmp); retail wcscmp is 82AB9D98. cParser::Is/Have (cParser.h) call 82ABAED0, so retail compares case-insensitively while our source says wcscmp. Also the only diff in 82321728 cConsoleCommand::Add. Fixing needs a tools/objdiff_map.txt edit.
- Xui::*Element::ObjectProc (18): XUI runtime internals with unnamed callees/globals (e.g. 826EFF48); not modelled, left todo.
- cGameManager::Virtual_110 823893E8: needs the character class (+0x1320, vtable +0x1EC) and callees 82503788, 82284948.
- cGameBase::Virtual_10C 82396910: builds an unmodelled event struct (ctor 82317E18, 9+ args).
- cRaceMission::cRaceMission (82205850): two 0xA18-byte sub-objects at +0x124/+0xB3C (ctor 821FE830: 10 wchar_t[128] lines filled by wsprintfW) are not modelled; existing members +0xB2C/+0xB30/+0x1544/+0x1548 fall inside them.
- 8246B5C0..8246BB50 (cSyncManager message handlers): need the unmodelled message-buffer container (8246E648/8246B318/82469BF8/8246E6D0).
- 824648E8 / 82468B90 (cNetClientManager / cNetServerManager client factories): need the client class (0x94, vtable 820AE0D0), the node pool at +0x2A0 and the 24-byte entry array at +0xD8. Senders 82468880, 82460F00, 824669C0, 82464558, 8246CD00 belong to the same unmodelled classes.
- 821324A8 ActivityManagerMissing: really the lazy-create path (operator new 0x2CC0, ctor 821309C0, stores ms_pActivityManager, registers console commands at +0x2914); needs the 752-byte ctor modeled.
- 82264340/822643B0/82264478/82264568 (sound script PlayVocal/TestSound/TestSoundByName/PlaySoundFromPosition): blocked on todo callee 8227C3F0 (1792 B, sound play request, unmodeled).
- 821C4058 SetStreetEnabled: callees 8215CAD8/821C2CF0/821C2E38 unmodeled (street manager lookup + enable); stand-in signature (int,int) is wrong (r3/r4 carry vec3 floats).
- 82605F08 cWorldManager::IsCollisionLoadedAt(Vec3): stack functor (vtbl 82605EE0/82603518) into unmodeled 82136C90.
- 821324A8 cActivityManager factory: needs ctor 821309C0 (752 B, size 0x2cc0) first; 82A13D68 cAiTimeEstimate singleton needs ctor 82A13778 (>60 insns, calls 82185520).
- 82392140 cNonGameBase::Unknown82392140: needs 821319D0 (cActivityManager: std::map find on +0x110 keyed by first word of r4, returns bool) - map instantiation not modeled.
- 825D5528 cAmbientVFX::SpawnEffect: cAmbientVFX members unmodeled (+0x98 proto, +0x184, +0x200 pos, vslot 0x150), SpawnParticleEffect args, 82257AD0, globals 82DE239E/82D57968 (0x88-byte table).
- 82710828 cRegisteredMsgTable::Remove: draft in work/remove_82710828.txt (hash table + ring pool; ignores this, uses global 831A4BE0) is 24 B short; defining it breaks ~CEventId 82710028 match (LTCG interprocedural regs), so left undefined until it matches.
- 8229D9D8, 822C19F8, 822D33E8, 823740A0, 8248DDB8: NonGameBase dtors whose owner classes (vtables 8208A588, 8208A940, 8208A7E8, 8209DEB8, 820B4D38) have no source file/registrar yet; need the class model first.
NonGameBase/GameBase dtors with unknown owner class (vt only): 824B09C0 vt=820B4EE0, 82504C18 vt=820BC228, 82510988 vt=820BCD80, 82532C90 vt=820C5110 (needs 825E3F38 + particle refcount), 825976E8 vt=820D3A20, 825AFE48 vt=820D8490
- 822F99B8/82314DF0/82347A80/8234D518 (BaseCallDeletingDtors.cpp, #if 0): retail keeps flags in r4 across the base-dtor call (custom convention), ours saves r30; unmatched.
- 82A0xxxx alloc+ctor factories (82A040F0 etc., 19 fns, AllocConstructFactories.cpp #if 0): retail uses cmplwi cr0 + shared epilogue (different codegen/lib); not matchable.
- 82165790 (exception-like class, base ctor 82A1CF58 in 82A0xxxx range): not matchable with our flags.
- 82189AD8 x6 cAIEvent 'action finished' ctors (types 2,3,0x22,0x24,0x27,0x2e; extra vptrs 8207C2F0@0x14, 820C49A0@0x1c, fields +0x40/+0x44): needs intermediate base class model, not attempted.
- PooledObjectDeletingDtors.cpp (8296CC38 family, 6 fns, functional): retail uses clrlwi. + stw before beq; ours emits clrlwi+cmpwi (104 vs 100 B). Tried unsigned/int/!=0; untested: real class with virtual dtor + operator delete.
- Pooled dtors in 8295xxxx-8299xxxx (PooledObjectDeletingDtors.cpp 8296CC38 family, 82951F90/8295D400/82980578; cPooledArrayDtors.cpp 8295BDF0): retail uses record-form clrlwi./clrrwi. + cr0 branch; ours emits clrlwi + cmpwi (+4 B). Same-shape 8213CC58/82297B10/82297EA0 MATCH, so it is the 829x codegen mode like 82A0. Left functional.
- Post-event fns with unmodeled owner: 821AB7E0/821AB710 (AIE_BRAKEAGENT_FINISHED 107, vtable 8207EC24, owner of +0x98 host unknown), 824880A8 (type 0x62), 82148C80/8214D4E8 (attribute-handler classes).
- cLog::OutputString 8237CAB0: sthx base/index operand order swapped (1 word); indexed-store rewrites (m_pInsertPoint[i], byte-offset add, int add) do not change it.
- ConsoleCmd_EnableAllVehicles 82143DA8: 292/300 B; retail hoists (nEnable!=0) into the loop preheader after the empty-list test (xori r6); every placement of the bool (inline, before list fetch, before loop) hoists it elsewhere. 82143ED8 ("Vehicle is enabled") needs the player-info chain at 82DE3F3C modelled.
- 82144168 (console cmd, "Could not find player!"): needs cInfo::RetInfoByName string plumbing, 822A30D8 and the cVehicle list at 82E523F0 modelled; 8215A430/8215AE70 custom-cc helpers (cAiManager handle dtors 82161760/82162098/8215B520) have no .pdata rows.
82407E38 owner-release dtor: needs unmodeled subobjects (823D8240 x4, DtorBodyVT7BD8, 823D6078)
824060A8 HUDTimerInit_824060A8: functional, diffs (retail keeps runtime null check on const callback 823E3688 and spills r6; InitTimer2<true> with extern consts folds it)
82407EC0/82407FC0 HUDTimerInit (InitTimer3): functional, diffs (retail hoists the constant 2nd callback address into a saved reg before the first operator_new, same as 824060A8)
HUD_cConfig getters 82404E18-82405690: need std::map<wstring,cValue*> model + unmodeled 8213BFF8/82296D88/823FFFC0/82402C88/82406B30 (skipped)
82405920/82405C10 HUDTimerInit (InitTimer4): functional, diffs (same const-callback hoisting + null check as 824060A8)
- 82404860/82404960/82404A60/82404B60/82404C60 (HUD_c*Image_GetInstance): functional; only diff is zero 9th stack arg: retail li r7,0 (hoisted before vtable store), ours li r6,0. int/void* arg type no change.
- 82400520 push_back / 824036C0 _Insert_n (game vector<T*,cAllocator<..,0x33>>): retail push_back is 320B (size==capacity -> 82402258(this,0) grow, then _Insert_n or direct store); our std::vector<void*,cAllocator<,51>> push_back is 144B, so retail uses a different (custom) vector template; mapping gives DIFF.
- 821616C8 cAiObstacleHolder::Register (retail: bne early-out to shared tail, main path falls through; ours inverted block order, 148/152), 82162098 Activate (only diff: retail loads m_pObject into r4, ours r11). 82161760 Unregister MATCH.
- 82138728 (non-physical target cmd): needs global 82DE27E4 object chain (+0x418 -> +0x1DC -> +0x124 secondary base, -0x20 adjust, +0x1420) unmodeled.
- 821388E8 (non-physical by class cmd): needs 8213BD68 (class -> object vector lookup in GOM, vector at +4/+8) and a cRegisteredClass IsA vslot (+0x34 sub-object vtable +4) unmodeled.
- 8226F7A0 cAudioBaseProfile::RequestProfile: retail loads msg.pData into r3 AFTER ~CEventId (return value read after dtor); ours saves it in r31 first (8 words). volatile read and explicit dtor call did not help. 8229A2D0 needs the state-profile list walk (82DE2584+0x3D08/0x3D10) unmodeled. 824C3828 (cRigidBodyProfile) has trailing virtual call +0x108 on +0x850 sub-object, unmodeled.
- 824B2C60 (cRigidBodyProfile loop, 5 entries stride 0x1C with wstring->cString temporaries) needs cString/std::wstring temp modelling; skipped.
- 8232B468 (Vsync toggle): needs 8232EF40/82930868 D3D present-params helpers + memcpy of 0x60 from 82D08050; 8232C328 (RunFast): needs 8213BF98/8213BFF8 (ini script exec) - unmodeled.
- 82248EC0/82249090 (bitset<N>::reference ops w/ _Xran check at 8224A340; callers unnamed, no bitset include found in xdk/include).
- 82331B48 ReleaseCrowdCharacterSlot (src/shared/crowd/crowdRTW.cpp): 236/240, 24w differ (reg alloc/scheduling); pool is one block at 82E61D30 (slots +0x18, counters +0x2340/44/48, flagged +0x17C730); 82335508 takes (ushort* flags, vec @+0x80, vec @+0x90).
- 82331198 StepCrowdCharacterMove: 140/144, 30w (reg alloc r10/r11 + one reload); sub_82331228/82330E08 externs.
- 82333730 LoadCrowdCharacterMatrix: 168/184, 42w; retail issues extra dead lvx128 at table+0x40 and different pool-relative addressing (table at pool+0xFB450, stride 0x70); volatile __vector4 not supported by compiler.
- 823D8420 HUD_cSkill_GetInstance: 176/176, 4 words (store order: retail writes fields +8/+C/+10 then vptr; compiler hoists vptr store first; volatile didn't help).
- 823E2170 HUD_cManager_GetInstance: 9 words differ, store scheduling of vptr vs field zeroing (same as HUD_cSkill 823D8420)
- 823F10C0/823F11D0 HUD_cTimer.h ctors: base ctor 823D5F98 and multi-vtable class unmodeled
- 82405DA8 XUIFE singleton (inline ctor + g_nXUIFEObjectCount 82DE44A8): retail stores static ptr before running ctor body; 38 words differ
- 824058A8 wstring substr helper: pair-struct passed in caller's home area, no owner
- 824078E8/82407CE0 HUD timer init from HUD_cConfig lookup (823CF528/823D8168/823CF038, wstring L"cycle"): config classes unmodeled
- 82329B38 ConsoleCmd_difficulty: functional, DIFF (76 words); retail uses 3 distinct 0x20-byte wstring temps (frame 0xE0) + out-of-line 821E2AE8 compare, ours frame 0x110
- 8232EAB8 (XUIFE singleton, inline ctor): same ptr-store-before-ctor ordering as 82405DA8; static-local idiom cannot express it
- 82133048 cAgencyGaragePlatform_GetList: 3 words differ, retail stores static ptr after +4/+8/+C stores, ours earlier
82138728 (nonphystarget console cmd): needs unmodeled player->controller->target chain (+0x418/+0x1dc/+0x124/+0x1420), vslots 0x68/0x7c/0x20.
825113B8 (cPopulationManager pChar lookup): needs unmodeled 82516790/825168A0 pool-bucket helpers and g_pPopulationManager+0x104 table.
82510EE8 (population activity-radius blend): VMX vmsum3 + unmodeled 82510D80 out-params; DAT_830a5bc4/8 globals unnamed.
82510D80 (per-player terrain/tint sample): unmodeled player chain +0x418/+0x41c/+0x1dc/+0x150c and terrain lookup 826A4E70.
8250B2D8 ConsoleCmd_targing: DIFF 42 words; retail scan local at sp+0x80 in 0x90 frame (ours 0x70) and one extra insn; padded-array trick used by 8250ABB0 does not fit.
8250A870/8250A998 (tyre blown/inflated cmds): unmodeled vehicle class (+0x15cc, vslot 0x498, +0x491 array, sub_82382308 string temp).
8250F798 (population boss alive multiplier cmd): global 82DE27F4 +0x90 object unmodeled (vslot 0x10 returns gang name), DAT_830a5b98 float table.
8250F8B0 (population console command registration): needs 11 static cConsoleCommand objects at 830A59EC.. and handlers 8250F370/F3A8/F3D8/F3C0/F4D0/F578/F620/F6C8/F798 still todo; no registration-function precedent yet.
8218E518 (FleeingCharacter interesting-object update): owner class unmodeled (this+0x130/+0x1A4/+0x160 chain, base 82195C28).
8218FAF8 (cIdleAgent start-idle-anim): writes unmodeled character-interface block at +0xA34..+0xA7E via agent+0x58+0xC0; floats in f1/f2 params.
HUD element ctor family (823E4C00, 823E86C0, 823EB078...): base ctor 823D5F98 and element vtables 820A7BC8/820A7FA0 unmodeled; model the HUD_cElement base first.
823E86C0 HUDElementInit_823E86C0: DIFF 67 words (schedule/size 280 vs 268); retail unrolls the three 0x14 sub-slot inits interleaved with scalar stores; needs per-store ordering search.
823E9A70 (HUD timer init + 82403FF8 tween call with 8 args and two callbacks 823E9B58/9B60): 82403FF8 unmodeled.
- 823D6668: HUD looping tween Update needs unnamed CRT math helpers 82AB8200 (fmod?) / 82AB5EC8 (floor?); not modeled.
- 823D6668 sHUDLoopTween::Update: near-miss (4 words, load/store scheduling of floor result; floor helper 82AB5EC8 call unverified). 823D6480 (triangle-wave variant) same helpers.
- 823D6AB8: HUD move-toward-target element Update (340 bytes, QPC + u64tod + 3 callbacks); deferred, intricate float scheduling.
- 823D7870 (HUD .hcf config parser char reader, family 823D76F8-823D7EC8): parser class unmodeled (cFile at +0x18, mem buffer +0x38/+0x3c/+0x40, unget flag +0x24, cur char +0x26).
- 823D8240 Dtor_823D8240: near-miss (31 words; this/it register swap r30/r31, 4 bytes short).
- 823DA070: timer-init caller needs float constants at 820722DC/82072F40 (no data reader tool known) and the 823DA0E8/823DA298 callbacks (todo).
- 823D9FA8: skill-strip timer start (MakeTimerCallback is file-static in HUD_cTimer.cpp; owner class unmodeled; calls todo 823DA298).
- 82400958 sHUDNamedEntry ctor: near-miss (size equal 104, 15 words: callee-saved register order only).
- 82400C88: std::deque<wstring,cAllocator>::pop_back template instance; needs exact allocator/instantiation naming, not a member function.
- Dtor_82630B00: near-miss (6 words, vtable/global register allocation).
- Dtor_82609E50: 2-word near-miss (cmplwi/addi order).
- Dtor_821CA788/821CD0D8/821BF3C0/82439D68/8245E770/82137888: list-clear+cMemoryBlock free bodies DIFF (frame 0x10 smaller than retail, different free sequence).
- Dtor_824ED550: 5-word near-miss (lis scheduling).
- 82741950 Dtor_82741950 (XACT-like refcount dtor): 8-word scheduling diff (retail keeps this in r31 before global load); needs real class
- 82621080 Dtor_82621080: r30/r31 swap (this vs XUIFE singleton) near-miss
- 8231F460/82190328/825AFE48/824450F0/82561A68 (Dtor_, cMemoryBlock type 0 free): retail frame is 0x50 bytes larger than ours (embedded vector clear inlined, this+N cached in r30); type-1 frees match fine
- 824592B0 Dtor_824592B0: refcounted ptr release, retail keeps constant 0 in r30 (ours rematerialises) 33 words
- 82463018 Dtor_82463018: embedded vector clear at +0x300 (same r30-cached frame-0xb0 family as 8231F460); near-miss
- Dtor_8251E270 (cProp-derived, global dec between vtable stores): 232/236, retail schedules lis/stores differently and saves r28-r31; not matched.
- Dtor_8253DAC8 (owner vector erase + 82712280): iterator idiom applied (208/240), register allocation of owner/iterator differs (r31 vs r11); not matched.
- Dtor_8242B120 (cUpdate-derived, two-level memblock): 228/240, retail has 3 extra words and r29/r30 swapped (this+4 local vs zero const); registered as functional, not matched.
- Dtor_82607990 (manager pointer-array erase, +0x900/+0x8F0): 228/244, frame 0x70 vs retail 0x80 (retail uses r29-r31); registered functional, not matched.
- Dtor_821B9EE8 (child delete + 6 intrusive-list nodes loop): 236/244, node pointer hoisting differs (retail uses this+0xCC as base reg); registered functional, not matched.
- 8215CFC0/8215D008 cCharacterAction: done (raw layout, src/shared/ai/action/cCharacterAction.cpp). 821642A8/82164768/82164840 (cCharacterControlsAttribute, cHeadDirection, cUpperBodyDirection factories) already functional as CreateAiNode_*, but their owner classes/files are not written (base 82A12168 unmodeled)
- Enum Expose functions (work/enums.txt, work/genenum.py): adding them costs 7 matched Lua functions (float-constant layout) and they differ too.
- 8238E390: "CSystemCommands" reader shared by cJammerZone/cRollItGoalZone; owning base class unknown.
- 82613CC8, 8227A810: large handlers over unmodelled types (XUIFE_cGameDynamicEntity, cAudioVocalManager).
- 8269FC40 / 826A1880 (trigger-zone CSystemCommands matrix command): VMX matrix orthonormalise inlined (~500 insns); needs Fun_Runtime::Mtx orthonormalise modelled first.
- 8221EAC8 / 82220578 (cCharacterAnimSetManager ctor + reader): class layout (0xFE0, cNonGameBase base) not modelled.
- 82605F08 cWorldManager::IsCollisionLoadedAt(Vec3): visitor query on the unmodeled tree at this+0xA00 (82136C90, callbacks 82605EE0/82603518).
- 82298CF0 IsEquipmentTypeInInventory: unnamed cCharacterInventory lookup 82357DD0 on the unmodeled character (+0x15F0).
- 823A0DC0 cNodeInfo::SetAnimTime: unmodeled animation player at cClump+0x308 and unnamed 82A02150/823A0E60.
- 825D5528 cAmbientVFX::SpawnEffect: unnamed audio call 82257AD0 and unmodeled cAmbientVFX base chain (vslot 0x150).
- 8246B5C0/8246B738/8246B890/8246BB50 cSyncManager::ReceiveType25-28: unnamed queue helpers (8246E648, 8246B318, 82469D18, 82469BF8, 8246E6D0).
- 823893E8 cGameManager Virtual_110: hidden return type and unmodelled virtual signatures.
- 821EE4A8 cAiTargetInfo::UpdateTargetVisibilityInfo: unmodelled cAIEvent subclasses (types 0x32/0x33) and unnamed helpers.
- 821485F8 SummonAIVehicleAtPos: unmodelled spawn script tables.
- 825B15A8 cSkidMarks::InitShaders: cSkidMarksShader and the cShader setup (825AFEE8) are unmodelled.
- 8292F420/8292F228 CoreClose/CoreOpen: needs the core registry hash-map container (8292DA60, 8292E0C0, 8292E1A0) modeled.
- 8238B028 cGameManager::Virtual_118: trigger-zone manager at 82DE44F4 and its lookup (826A3D80) unmodeled.
- 82394088 NotifyResourceUnload: object registry lookup (8213BD68) and activity-manager notify (82131A88) unmodeled.
- 82208A50 TermRace: race manager (82DE23CC), list/particle teardown helpers unmodeled.
- 821EFED8/821F01E0/821F0480 CalcTarget*FireInfo: weapon virtuals +0x3AC..0x3BC and 821F22C0 unmodeled.
- 8238AE28 cGameManager::Virtual_114: character virtual +0x4C4 and 82543DB0 unmodeled.
- 823969E8 cGameBase::Virtual_110: builds an unmodelled 0xB0-byte record via 82317E18 (mixed float/vector/stack args), passes it to slot 0x114; needs that record type first.
- 8238AC10 cGameManager::Virtual_164: player removal; needs ~10 unmodelled types/globals (RWS message records, 82510C60, 82629C48).
- 8233FBE8 HierarchyFixupPSKL: needs the cMemoryBlock descriptor allocation and matrix helper 82347178's signature (48 bytes by value).
- 8241B608 cPreferenceManager::Update: needs the unmodelled cPreference request layouts and helpers 8241B828/8241BA68/8241BBB8.
821F6838 SetLastKnownPosition / 821324A8 cActivityManager create: owner class (vtable 82082358; activity manager vtable +0x40, ctor 821309C0) not modelled.
82396910 cGameBase::Virtual_10C: builds a struct via 82317E18 (10+ args), not modelled.
824394B0 Live::cStorage ctor: list element types and second base unmodelled.
821C4058 SetStreetEnabled / 821821 script statics: graph object at cAiManager+0x158 unmodelled.
825B8AD8 cGlobalLight constructor: second base (vtable 820D8410 at +0x14) unmodelled.
- 821AA328/821ABF30/821A1B30 agent ctors (cGenericVehicleAgent et al.): base ctor 8215FF50 is only a LinearFuncs stub (cNetRoleObject-derived agent base unmodeled); need base class + vtable 8207EBA0 model first.
- 821C0778/821C07E0/821CA498/821CA0F0 (traffic graph XML attribute readers): Linear_821C0448 (string-returning attribute reader) and its parser object are unmodelled stubs.
- 8234AD68 DMG_BODY* name-hash statics (calls 8292D500 string hash, guard-bit function statics at 835AA694): owner class unknown.
- 82493FF8 TtcRayCast::CastThatRay: profiler scope (mftb ring buffer at r13+8, no model) + globals 82DE3EE8/82DE3EEC and callees 8248C0B0/82980D40/8248B660 unmodelled; 82494178/82494348 same family.
- 8225B4F0 (.xwb path builder, D:\Audio\): audio module 8225xxxx unmodelled (callees 8225F308/8225DFF8 have no source); owner unknown.
- cOctree.cpp (activitymanager/WorldMap) 82136608/82136A48/82136348: class unmodelled, only callee names are unnamed (821366D0 -> 821367E0); no method names evidenced; needs whole-class pass.
- 821324A8 (cActivityManager factory: new 0x2cc0, ctor 821309C0, init 82138FC8 on +0x2914, vslot 0x40 call): ctor 821309C0 and 82138FC8 are todo and unmodelled; do ctor (752 B) first.
- 823C8C78 cGangInfo::cGangInfo(int) (1016 B, 255 insns): initialises ~8 unmodelled sub-objects (embedded list +4, 2 vtable'd members +0x14/+0x1c, 3 cStrings, 7-entry and 24-entry struct arrays, civilian/enforcer tables to 0x2FB0); needs the cGangInfo.h member structs modelled first, then a dedicated session.
- 823CD098 cGangManager ctor (356 B): bases cScriptHost+cNetRoleObject(+0x20) plus a debug-page-handler-like base at +0x78 (vtables 82083EB0/820A519C) registered via 821399A0 (std::map<int,..>::insert on global 82DE3FB4, key 5); that map type and base are unmodelled (same gap as cAiTimerManager). Rest is CreateGangs + 21 cBossInfo (0xB0, cGangManager.cpp:254) + g_82DE27F4=this.
- 82397C80 (cGameBase.cpp, 540 B): RWS attribute-cursor + .anm/_lod/shad name building; needs cGameBase model-load structs and sub-calls 821EBAB8/823A3FF8 modelled first.
- 823EDD10 (HUD_cMap.cpp, 140 B): needs 823EE0B8 (boss lookup) plus the virtual at +0x44 modelled; HUD map class layout (0x4F8) unmodelled.
- 82476490 (cNetPlayer.cpp, 132 B) and 8243F5C0 (cAchievementSetCache.cpp, 128 B): operate on unmodelled net-message/achievement structs; need those types before writing.
- networkgamemechanics module (cNetGrenade 82475E40, cNetEquipment, cNetExplosion, cNetProp, ...): no source/types modelled; needs net message structs first.
- 8247C270 (cScalerManager.cpp, 180 B): scaler-entry ctor Linear_8247BE18 and manager class (performancescaler) unmodelled; name unevidenced.
- 823C3858/823C3A38 (cGameSessionManager.cpp): full class layout (0x520, subobject +0x10C, 3x cRandManager at +0x4F8/504/510, 5 vtables) unmodelled; needs a combined modelling pass.
- 821C2C00 (cNavigationManager.cpp, 236 B): cNavigationManager has no members modelled (+0x20 list end, +0x50); graph class 0x118 (ctor 821C0060, load 821C0A40) unmodelled.
- 823C4BD0/823C5068 (cGameSessionManager.cpp): 823C4BD0 iterates the +0x508 std::list with an indirect call whose this is a stale r3; list node type and 82470950 caller context unmodelled. 823C5068 not examined (696 B).
- 823C3620 cCWSystemLink / 823C36E0 cCWLive singleton creators: NetworkCarWars library unmodeled (globals 82DE3E94, 82D94DDC, 82DA8EF8 buffer, tail 8245E648 unknown).
- 82300AD8 cBaseActionIF check + 822D67C0 cActionManager request dispatch: cActionManager / action request struct (vtbl 82089DA8, 8208B0FC) unmodeled.
- 823C45D8 (336 B): Live::cSingleton/cLocalPlayer::Name, MapErrorCode, string temps, 82744510/82186658 callers unmodelled; needs Live local-player API first.
- 823C4018 (1084 B state machine) and 823C3C68 (720 B, 'Sockets'): many unmodelled callees (82257E20, 8248EF70, 8231B9D8, 8231B190, 8245FB70, 826A5BE8); needs net-state and cNetCommManager modelled.
- 823C6758: console cmd (cParser, table 82DE27F4 +0x24 entries, calls unmodelled 823CA378 + vslot 0x10, ConsoleOutput fmt 820A47D0); no console-cmd precedent in src
- 823C69E8: switch fn on 82DE27F4 table entries (+0x58 flags, floats +0x50.., calls unmodelled 823CA378/824F2E38); type of 82DE27F4 object unmodelled
- 823C6C88/823C6EC0/823C70B8: unnamed tree/list container (vtbl 820A1900, node erase 823C7310 unmodelled); owner class unknown
- 823C8C78: cGangInfo ctor-like (1016B, 3x new in cGangInfo.cpp, 823C91E0/823EA270 unmodelled, many float consts, map.png/map_icons.png); layout of cGangInfo members beyond m_nRelationship unmodelled
- 823C7408: cQPool-like 10-bucket flush (pool at +0x18, 12B elems, buckets +0x50 stride 0x18, erase 823C7310); template instantiation not modelled; callers 82356258/8236B148
- 823CD098: cGangManager ctor; blocked on 821399A0 (std::_Tree insert into map at 82DE3FB4, unmodelled) and Network::cNetRoleObject ctor. NOTE 82DE27F4 = cGangManager singleton (so 823C69E8/823C6758 operate on gang entries +0x58 etc.)
- 823CF528: HUD_cConfig.h:0x9f function-static std::map/set empty-head builder (835AA7B8 guard, 835AA7BC ptr); skipped, tree-head idiom
- 823D0228: HUD_cImage singleton getter (835AA7C8 guard/835AA7CC ptr); unnamed call at 823D0300 (time source) unresolved
- 823CFA68/823CFCC0: HUD config XML attr readers (opacity/position/size/pivot) use unmodelled Linear_823D79F8/823CF038/823CF108 helpers
- 823D0478: HUD scanstrip.png texture-path setter (+0x100 wstring copy, flag +0xFC); owner class unknown, needs 823D1E00 (path builder, itself todo)
- 82405268 (HUD_cConfig.cpp config-map lookup, 528B): calls 82186880/82296D88/823FFFC0/823D7BE0/82406B30 + map iterator 82402C88, all unmodelled; blocks the whole HUD config reader family (823CF038 etc.)
- 823DD778: HUD message element, unnamed call at 823DD7A4 (blank) + 82400B78 on a deque/vector at +0x30; unmodelled
- 823DBB28: HUD skill element ctor (HUDElementBase_Init + unmodelled 823DBC80/BF08/BFB8)
- 823DB908/823DB9B0/823DB218/823DB2C0/823DB150: skills opacity/cycle config readers, all via 823CF528+823D8168+82405268 (config map, unmodelled)
- 823E04A0: NetConnection.png HUD element ctor (628B): image objects +0x48/+0x1AC via 823D03C0/823D0550/82400520, ~8 float consts from 82070C0C pool, fcfid ratio math; deferred (large, not blocked)
- 823E1600: PercentageBox.png element ctor; passes packed 12-byte float vec by value in r6/r7 to 823E0890 (signature unresolved); deferred
- 823E7590 (vehicle revs dial ctor, 984B: localised string 0xAA + two fonts, deferred); 823E5C90 (HUD_cVehicle 2300B ctor, deferred)
- 823F0738 (HUD dossier ctor, 712B: 823DF300/823DF078/823DF3E8 sprite ctors + 823D5990 out-struct + float math, deferred)
- 823F19B0 (percent HUD refresh, unmodelled 82DE40A8 struct + 823F17C0/824065A8, deferred)
- 823FB248 (gamer tile async read, Live singleton + MapErrorCode + 82439F90 op, deferred)
- 823FC580: HUD achievement-style manager ctor (0x70850 bytes, 400 x 0x480 elements); needs todo element ctor 823FB7E0 and 823FD138 first.
- 823FDC48: writes through global DAT_82DE28F4 (HUD element block, layout unmodeled); needs the owning class first.
- 823F73D8: writes through global DAT_82DE28A4 (HUD element block, layout unmodeled); 823FA660: needs element ctors 823F7D00/823FA478/82400520.
- 823F7948: font element ctor; needs 823D5848/823F7C08/8240A788 and the unmodeled element base layout.
- 823EF680/823EEE40: enforcer-rating observer ctors; need 823EF0C8, 82400520, 82404190 (callback/observer registration) modeled first.
- 823F0118, 823F0218: use HUD config reader 82405268 (blocked).
- 823EFB38: 1504-byte colour-flash updater using HUD config readers 82405690/82405268 (blocked with them).
- 823EE0B8: VMX128 nearest-boss search over globals 82DE2678/82DE3F3C; deferred.
823EB078: map icon ctor ends with sub_82381650 alloc + ReplaceBuffer_82407DD0 smart-ptr members and gap_827438A0 (unmodeled)
823EB6A8: map icon ctor tail uses sub_82381650 alloc + ReplaceBuffer_82407DD0 smart-ptr members (unmodeled), same as 823EB078
823F0A00: deleting dtor of large unmodeled HUD element (vtbl 820A7B4C/7BEC members)
823F0AF0: timer setup via sub_82403E60 with 3 member-fn callbacks (823F0CA8/0CB0/0CB8) + DAT_82DE40A8 unmodeled
823F2160: deleting dtor of unmodeled class (5x sub_82403E00 members, vtbl 820A7B4C)
823F2900: dtor body of unmodeled HUD element (mixed sub-elements, vtbls 820A7BEC/7BFC/7BC8)
823F29F8: VMX (vmulfp128) + DAT_82DE3F3C chain, unmodeled
823FFCB0: dtor body of unmodeled class (multi-vtbl 820A7A94/7AD0, clears DAT_82DE290C)
823FFEA0: std::map<wstring,T>::operator[] instantiation (HUD config map), needs map type
823FFFC0: std::map<wstring,T>::find (HUD config map) shared with 823FFEA0
823F5438: dtor body of unmodeled HUD class (vtbl 820A76E8)
823FA9E0: sorts index list at +0x6490 and writes pairs from +0x6460; owner class unknown (callers 823FAAE0/823FAC28 also todo)
823F7B70: deleting dtor of singleton HUD element (vtbl 820A79BC, clears DAT_82D85298)
823FAC28: pooled item allocator/sorter (+0x6480 active list, +0x64A0 free list) owner class unmodeled; needs 823F9590/823FAA68
823FB248: Live gamer-tile async request with callback 823FB320, unmodeled
8220C470: calls achievement-HUD 823FAAE0/823FAC28 with ms doubles; arg layout unclear (blocked on 823FAC28)
8220CC48: particle-effect fade (VFX instance at +0x10, DAT_82D9D8F0, float consts), needs VFX model
8220E4E8: cCheckPointMission checkpoint-reached handler; needs 8220EA20/E8C0/E788/DF60, DAT_82DE40A8, cCheckPointInfo model
8220F050/82210770: string-node pool (vtbl 820A1900, ring free list at +0x14/+0x10) used by 8220D8F8/8220FB08; class name unevidenced
8220FFA8: vector<{int,std::string}>::_Destroy range template (stride 0x1C), no owner file (7 callers)
824783D8 (836 B net prop receive/validate): needs DAT_82de3ea0 session layout, sub_82396CF0, gap_8247B3A0 float tail; blocked.
8247A0D0 (1560 B cNetVehicle receive/interp): VMX + XMQuaternionSlerp + 824671A0 time delta; blocked.
82478C48 (1072 B, cNetProp record apply w/ vmsum3fp128 distance/velocity thresholds 35.0/20.0, 4 vslot vector reads): skipped, needs vec3 intrinsic modeling
824769E8 (484 B, cNetPlayer record apply: 3 list walks, vslot 0x104 etc.): skipped for size/unmodeled player vslots
82473410: 848-byte VMX quaternion-slerp interpolation (XMQuaternionSlerpV), deferred - needs owner object layout
- 82470180/82470370/824706E8: STL introsort/heap on int array (std::_Sort/_Make_heap, template instantiation); needs templated model, deferred.
- 82470950/82470E50: tiny ctor-like (stores DAT_8308F9F8 default at *p, optional log via 823C4BD0/82466640); owner class unknown.
- 82470C20 (364B): peer/player readiness check with several vcalls; Ghidra output muddled, deferred to large pass.
- 82475A28 (208B): switch 0xAA-0xAD -> vtable +0x6C/+0x68/+0x70/+0x74 with 3 args; cNetPlayerSession's own slots take 4 args, so owner is another class; owner unknown.
- cScalerManager.cpp family 8247B000..8247C6A0 (16 todo; no Burn data): STL wstring/vector/event-id heavy (8247B738 dtor body, 8247C158 clear, 8247C270, 8247C3A8, 8247C4C8, 8247C6A0); needs std::wstring + cMemoryBlock models first. Small ones 8247B1C8/8247B858 have no proven owner yet.
- 822253A8 (268B) / 82245DA8 (124B): animation request handlers 0x1A/0x1B; `this`=handler, r4=cCharacterAnimation (+0x3C/+0x29/+0x960 match header) but the signature has extra args (not HandleRequest(pAnim,args)); owner class unknown without vtable evidence.
- 82470A70 (312B): creates peer player (game settings vtable +0x154); `this` is a peer object (+0x50 idx, +0x94, +0x98), not proven cNetPlayerSession; owner unknown. Reverted to todo.
- 8246B890 cSyncManager::ReceiveType27 (700 B): sequence-delta ring buffer + two records; deferred, needs 82DE25C0 type and 8246C3C0.
- 8246A5C0 cSyncManager per-frame update (616 B): many unmodeled globals (82DE27E4, 82DE2674 vtable+0x10C, 82DE4498, 82DE450A) and callees; deferred.
- 8246BDC8/8246BFA0 cSyncManager senders: 0xA0xx-byte stack buffers, SendMsgTo-style args garbled; deferred.
- 8246A828 cSyncManager list-verify (844 B): unmodeled vector 82BAEB88 of players, 82BAEBB0 double, 8231B8E8, pool alloc 8246DEF8/82549F80; deferred.
- cCrowdPhysicsManager 82344E50 (sync work thread proc): globals 82BAEFB0/82BAEFA8/82DE2624 and 82335928/82343B50 unmodeled; family deferred.
- 823434E8 crowd physics (VMX cross-product test, 280 B): VMX intrinsics; deferred.
- 82335D98 constructor with vtables (owner is a crowdThreat class, caller 82335F28); deferred until class known.
- 82332D78 crowd physics: copies ~25 anonymous globals (83054xxx/83057xxx/83058xxx); needs globals modeled; deferred.
- 82336020 crowd physics: vector/float register args (in_vs33), deferred.
- 82324330 render-frame callback (1540 B): spans leaderboards/XInput/D3D/particles/crowd; many unmodeled globals; deferred.
- 821C2608 cNavigationManager ctor (352 B): inlined std::list/vtable stores (PTR_ tables), deferred.
- 821C4908 cNavigationManager lookup-or-create (372 B): inlined std::wstring compare + inline vtable ctor; deferred.
- XL_cStorage 824397C8/82439670 and XL_cPreference 82418F80: async-op objects (owner class unmodeled, XL_cStorage.h only has size), inline std::wstring; deferred.
- 82342DB0 (164 B) crowd manager dtor: vtable stores + inline std::wstring/sub_823795B8 unmodeled; deferred.
- 82345688 (356 B) crowd init: 0x420 stack buffer, 8 sub-inits and two cConsoleCommand registrations with unmodeled args; deferred.
- 82342E58 (264 B) crowd manager init: allocs use two different __FILE__ strings (steering/transition) from inlined singletons; needs those owner files modeled; deferred.
- 82335750 (196 B) crowd cache creator: builds a 28-byte config struct on stack from five rodata floats (82070E6C-0x9C0/+0x1970/+0xA14/+0, 82BAA140) whose values are unread; deferred.
- 8233A3C0 (168 B) pooled 24-byte entry alloc (array 83056E80+, count 830579D8, mixed float/int args) and 823401D0 (148 B, VMX zero-init of 0x37-byte struct): owner file unknown / VMX; deferred.
- 82348xxx-8234Dxxx vehicle damage family (823485C0, 8234B300, 8234D2B0, 8234A188 -> cVehicleDamageManager/cHingedComponent, 82347F38): classes unmodeled; needs a modeling session first.
- 823DB150/823DB218/823DB908 HUD skills-bar config readers: inline std::wstring + HUD_cConfig lookup chain (823CF528/823D8168/82405268) with no modeled skills HUD class; deferred.
- 8234C5A0/8234C630/8234B298/8234B300/8234D2B0/8234BB48 vehicle damage component-base handlers (flag +0x12, target +0x44, owner vehicle +0x18): base class unnamed (legacy IsActiveAndHasTarget in HandSmall12.cpp); deferred until the component class is identified.
- 82356FC8 (552 B) cEquipmentInventory item-detach: inline intrusive list unlink with stack iterator nodes + SetOwner; deferred to end of family.
- 823578E8 (548 B) cEquipmentInventory next-item search: same inline stack-iterator list walk as 82356FC8; deferred until the iterator type (vtable 820E5958, sub_82459DA8) is modeled.
- 82356E18 (288 B) cEquipmentInventory sorted insert: same inline stack-iterator list walk; deferred with 82356FC8/823578E8.
- 82355DC0 (dtor) and 82356080 (364 B ctor, many embedded vtables) cEquipmentInventory owner: vtable-storing, deferred.
- NOTE: 82356E18/823578E8 were written without the inline safe-iterator (register/unregister has no net effect); 82356FC8 still deferred (pool node return + virtual 0x21C).
- 82358560/8235D480/82360148: stat-accumulator helpers on a secondary base (this-0x40 virtuals 0x420/0x4D0); owner class unproven, deferred
- 8235D4D0 (inline std::string + 8213B9D8 call), 8235DD30 (owner via this+0x98 unproven): deferred
- 8235DDD0: sibling of 8235DD30 (DAT_82de2644 slot dispatch via this+0x98), owner unproven: deferred
- 8235E880/8235EC50: same +0x38/+0x4A accumulator family, owner unproven: deferred
- 82362FA8 (cGrenade?, AI event alloc + ctor 823581C8 + inline arena), 82362F20 (script-call helper), 823630E8: deferred
- 823637A8: sibling of legacy UpdateSel550 (82363730); owner is the unmodeled grenade-subclass base holding the +0x550 item: deferred
- 82363BF0/82363C90/82363D10: same DAT_82de2644 slot-dispatch family as 8235DD30 (weapon-subclass fire handlers, per-class proto offset 0x2bf), owner unproven: deferred
- 82362010: vtable-storing ctor of the cGrenade-subclass base (8 vtable stores, called by 82363460 and cSmokeGrenade spawn): deferred
- 82362178: cGrenade-family Term (inline particle-instance refcount release, intrusive list relink), deferred
- 82362278: cGrenade-family dtor (vtable stores), deferred
- 82364FC0: VMX matrix scale + particle spawn (cSmokeGrenade), deferred
- 82364DF0: cSmokeGrenade dtor (vtable stores + inline effect release), deferred
- 82369930/823699A8: cWeapon range-check with VMX vsub/vmsum3 on two vector args, deferred
- 82369578/823691A0: cWeapon, return the (unknown-typed) result of 8237DAB8; its return type is unproven and MSVC mangles return types for free functions, deferred
- 823684E8/82368468: cWeapon slot-dispatch via DAT_82de2644, tail-call 823737E8/823739B0 with passthrough args of unknown types: deferred (same family as 8235DD30)
- 823667C8: builds a __vector4 on stack (lvx128/stvx) and calls 82317748 via this+0x1C object, deferred
- 82366BB8: sync-hash accumulator (+0x38/+0x4A) for an unproven cWeapon subclass, deferred
- 823678A0 (cHWProjectile particle spawn, local Mtx built via lvx128/stvx + fneg): deferred VMX
- 823674F8: VMX normalize/rsqrt, deferred
- 82368218: water-level check (globals DAT_82de3f00/4338 + cWater call, owner unproven), deferred
- 82365D60: copies two vec3 from r5 and calls vslot 0x488 (no callers listed, owner unproven), deferred
- 82366880: mid-chain ctor called by cHWGrenadeProjectile spawn (vtable stores incl. +0x4E0 sub-vtable, which the spawn then overwrites); owner level (cHWProjectile vs grenade) unproven, deferred
- 823662C0: VMX vector math (cHWProjectile range), deferred
- 8236AB40/8236ABF8/8236AEF8: intrusive-list pool manager (nodes +0x604/+0x608 on satchel objects, release via vslot 8) with unmodeled owner class, deferred
- 8236BAD0: VMX matrix transpose/copy (lvx128/stvx); deferred.
- 8236F420/8236F4B8/8236F698: global-state init/teardown on unmodeled singletons (8307100C, 831A4688, 8306D7C8); deferred.
- 8236BF88: dtor of unmodeled class (vtbl 8209DD00, intrusive list at 82DE4448); deferred.
- 82374EE8 (secondary-base thunk this-0x18, unknown class), 823739B0 (VMX distance test): deferred.
- 8237DAB8: observer-slot setter (vtbl +0/+4 attach/detach), owner unknown, already extern'd as sub_8237DAB8 in cWeapon.cpp; deferred.
- 82383AF0: uninitialized_fill_n<wstring> (inline STL, size 0x1c); deferred.
- 8238F510 (cGameTimer-family serializer subclass, unproven owner), 8238D1C8 (unknown owner, calls 82388D90): deferred.
- 82385168: std::allocator<T>::allocate(n) inline STL; deferred.
- 82373DD8: cExplosionManager ctor, 0x91980-byte class with inlined pool/free-list inits (many unmodeled members); deferred.
- 82373758: sum of radii via vtbl+0x19c on two optional objects + this+0x34, scaled by 8207169C; owner unproven; deferred.
- 82375070: ring-buffer pool alloc at cExplosionManager+0x83AB0 (pool struct unmodeled); deferred.
- 8238DE98/8238DF88/8238BF88: game-timer subclass Virtual_08/Virtual_04 overrides (extra bytes +0xb4/+0xa0 of 82DE2674 +0x2c0/+0x2c4 objects); owning timer vtable unproven. 8238D338/8238CB78: unmodeled list 82E523F0 / vtable ctor.
- 8238EB08: cRollIt slammer-registration handler (inline strcmp on object name vs PROP_RedSlammer/PROP_BlueSlammer, sets +0x2C4/+0x2C8); needs cProp name accessor (+0x98 proto ->+0x34, vslot 0x2C) unmodeled.
- 82383AF0, 82385168: inline STL (wstring fill, allocator<T*>::allocate) - deferred.
- 823A0338..823A0890 (823A0430 DMG_BODY* hash->part lookup, 823A0580 morph set value setter): called only from cDamageMorphManager 82348138; owner class (morph target list at +0xC0) unmodeled.
- 823C68B8: cGangEnforcerManager init (3 console cmds via 82321728 + 0x38 manager with two cQList members 823C6FD0/823C7158) - GangManager module unmodeled.
- HUD skills family (823DB150, DB218, DB2C0, DB908, DB9B0, 823D8168 HUD_cConfig map find-or-insert): needs HUD_cConfig map API (823CF528/823CF038/823D8168, inline std::map) - unmodeled.
- HUD image-load helpers (823D0478 scanstrip, 823DF300 box, 823DF3E8 boxglows, 823E1600 PercentageBox): methods of unmodeled HUD classes sharing a +0x100 32-byte image struct/+0xFC flag; needs 823D1E00 (HUD image lookup) + class models.
- 82412520, 824125B8: cGameControlManager slot objects (0x18 stride, vtable +0x14/+0x1C calls) unmodeled; slot class needed first.
- 82412AC0 and the rest of 82410B70-82414400: cGameControlManager virtual calls on unmodeled device/slot objects.
- 82451BC8 (and XL list-node/wstring helpers 8245xxxx, 8246D828 cQList): inline STL string/list; needs wstring+list node model.
- 82507368-8250A998 (skill/pos/tyre debug console commands, 8250xxxx): need cPlayer secondary-base (this-0xAB8, +0x994 link) and its virtuals (+0xC4,+0xE4,+0x4C4) modeled; 82480128-82480208: unnamed 8248xxxx container/vtable dtors with no owner evidence.
- 8250A870/8250A998 (tyre blow/inflate): inline wstring (cString::Format temp) + vehicle part virtuals.
- 8250F798 (gang boss alive multiplier cmd): clamp constants 820ED4C0/820ED510/820722CC table and gang array 830A5B98 not modeled.
- 8251A0D0 (prop light attach, inline per-frame slot array 0x340 stride + 82396F38 out-struct): cProp light layout unmodeled.
- 82536EF0 (replay per-client read wrapper over cReplayBinIn at +4, inline assert 'Client %d attempted to read data intended for client %d'): wrapper class unmodeled; needs 82536DE8 first.
8253A808: cResourceCache slot-array alloc; sub_82381650/82380E50 arities conflict with existing externs (cNetProp/cPlayerSession), 8253A0D8 unmodeled
82547768: ~cSkillPickupManager (particle-effect refcount/list DAT_82DE4448, cMemoryBlock dealloc) not modeled
825479A8: VMX vector distance + particle effect scale; unmodeled attach/skill-pickup entry
82548C28: deleting dtor of unmodeled class (vtbl 82075144, sets g_RPG 82DE3FA0=0, member dtor 8270E458 at +8)
8254A800: bastream file-open + zlib init (inflateInit, globals 82D990B0/82DE3FA4) not modeled
8254B038/8254AC48: cMemoryBlock inline alloc + RwStream open; unmodeled
8254C3F8: angle-difference (fmod 360 wrap) free fn used by PlayerCam; owner file unknown
82551BD8: std::map/set head-node ctor (inline STL, container type unknown)
8254F348: SaveGame op-queue pump with inline list + unmodeled SaveGame helpers (8254F088/8254EFC8)
82506860: sends CMsg(event CEventId@830A3470 unnamed, size 0x1c); event name not found
82506700/82506610: .hrep log open with inline std::wstring + cString::Printf (unmodeled globals 8306F3E4/82C62B20)
8250A570: rain-effect console cmd; float constant pool 82071F00 + 9-arg 822A4ED0 (spawn effect) unmodeled
8250E520: std::sort introsort on 8-byte elements (8250E7B0/ED00/EF00 helpers); STL template, element type unknown
8250C908: cSummoner ctor (class unmodeled, 8250B518 4KB registrar)
8250CFB8/8250D1C8: cSummoner member (cClass bitmask checks, game-object iterator, std::sort); class unmodeled
- 82300AD8: cBaseActionIF query helper; stack action-request struct (vtbl 8208B0FC, 0x5C bytes) and sub_822D67C0 owner (cActionManager) unmodeled.
- 823030D8: no owner-class evidence (hints empty; callee 82303D28 todo, 444 B).
- 8250EE50: std::sort median-of-3 swap helper (STL inline, compare 82506AD0); with 8250E520.
- 8250D9A0: std::vector<8B>::push_back instantiation (callees 8250DAF0/8250DCB0 todo); owner cSummoner file unmodeled.
- 8256B540/8256B420: no owner class evidence (831A4680 global; dtor of unmodeled 0x820CA428 class).
- 825F8DB0: deleting dtor w/ inline cMemoryBlock dealloc (unmodeled class vtbl 820DA414).
- 825F99A8: std::map<string,..>::lower_bound instantiation (STL inline).
- 825FD510: inline cMemoryBlock allocation.
- 8241C1F8/8241C2A8: XL session begin/end update; owner class + XL_U_cSingleton accessors (82459BD8/82459848) unmodeled.
- 8243F5C0: std::map node insert w/ refcounted value (STL inline).
- 82295598: animcam object lookup (class with std::map at +0x191c unmodeled).
- 822DEF40: cStateMachine2 state reset (template unmodeled).
- 821C07E0..821CA648 family: AI event-data (de)serializers (ScriptName/ChildID/Noise fields) via unmodeled 821C0850/821C08D8; owner class unknown.
- 826A2DB0: Expose slot of DAYTIME/NIGHTTIME enum (0/1) - owner class/file unknown (826A range, XUI?).
- 826A4488: Expose slot of nIsEntering/nIsExiting/nIsEnteringOrExiting enum (0/1/2) - owner unknown (same as 826A2DB0).
- 8265BD40: XUI menu focus helper (owner class unmodeled; 826E04C8/8265B240/826DF800 todo).
- 82660130/826626B8: XUI screen helpers, owner class unmodeled.
- 82488BF8: cTrajectory component scan, owner class (vtable slot 0x260 on this) unmodeled
- 823DE598: HUD timer init wrapper, owner of param_1 (+0x68 vtable obj, +0x30 timer) unmodeled
- 82624198: cRadioGroup item scan, args/loop semantics unclear (needs asm study)
- 821FE830: owner of this (+0xa00/0xa10 fields, wsprintfW "..." buffer) unmodeled
- 82196F40/82197000: cPedestrianWanderAgent unmodeled (fields 0x68..0x164, DAT_82de2368 AI mgr)
- 8225B4F0: xwb wave bank loader, stack buffer/args (local_c0) unclear, owner unmodeled
- 821E5840: inline std::wstring append debug string, cString unmodeled
- 8231D9D8/8231BC58/8231CDB8: Memory.cpp STL allocate wrappers (_Raise/overflow check), need std::exception modeling
- 8244D9E0/8243B6D0/8243B900: XL_cStatistics list free loops / XL_U_cStream append (inline cMemoryBlock) owners unmodeled
- 8245FB70: cNetCommManager init touching unmodeled globals 82DE3EA0/3EA8/3F3C, 82D98EE4
- 825BF1E0/825BF518: ctors of unmodeled TSM shader-set class (vtable 820D9648/820D9678, global 82DE42EC, calls sub_825AFEE8 per-bone); needs class model
- 8241C1F8/8241C2A8/82423EE8/82423F78: XL session update begin/end (owner XL_cSession-like class unmodeled; 8241DC90, 82299000 log fn)
- 821C07E0..821CA648 (InterestingObject type XML property readers, helpers 821C0778/821C07E0): owner type classes unnamed/unmodeled
- 82690470/82690AF0/82697018: XUIFE_U_cObserverSet.h iterator/refcounted observer notify (virtual-base thunk, STL); needs cObserverSet model
- 82584148: VoA playback in unmodeled big class (+0x54d0 state); owner unknown
- 8253EE50 FileListThread starter: owner file unknown; thread proc 8253E918 and globals 82C63190/82C6321C/82C63334/82DE3F9A unmodeled (called by 82324A40 frontend).
- 8253C640 ResCache log opener: inline std::wstring concat + 8253B268 unmodeled owner.
- 82549EB0 cQList<12-byte T,61,0> ctor: element type unknown; owner is 825458E0 (Player-related, 1272 B, unmodeled).
- 82375070 ring-buffer alloc on object with +0x83AB4..0x83AC4 (owner unmodeled, shared by Satchel/HWProjectile Init); 82374EE8 adjustor thunk this-0x18 vcall 0x58 (owner unknown).
- 82337388 (crowd transition queue push, 64-byte VMX-aligned record copies) and 823434E8 (VMX plane test), 82335D98 (CrowdThreatManager ctor, 3 vtables) deferred.
- 82335750 (crowdCache init): needs stack config struct {2,1000,5 floats at 8206F4AC/82BAA140/820727DC/82071880/82070E6C}; no tool to read .rdata floats.
- 823355F8 (crowdCache init): same unreadable stack config + VMX fill loop as 82335750.
- 82332488 (crowd concat file reader: stream-chunk read via cMemoryBlock + file handle table 82D805F0) deferred.
- 8241C718 (XL_cSession, virtual-base thunk + refcounted ptr 8241DF40/8245B9B8) deferred; Live (XL_*) smalls probably same.
- 82428EC0 (XL_cStatistics async-op MakeNew: virtual-base ctor inline, refcount) deferred; XL_* Live smalls share this pattern (model the async-op base first).
- RESOLVED: 82332488/823458B8/82335750/823355F8 done (crowdConcatRead.h, crowdCacheRTW.cpp).
- HUD_cTimer.h family (823DBB28 ctor w/ 5 vtables, 824078E8 inline wstring + 0xC callback holder via 82407DD0): unmodeled HUD timer base; 82300AD8 cBaseActionIF (class unmodeled in src/shared/character).
- 82333538 (220 B): VMX (lvlx/vrlimi128) crowd step; skipped.
- 82362010 (208 B): multi-vtable ctor of a cWeapon-derived class (grenade); vtables unmodeled; skipped.
- 82366880 (224 B): vtable-heavy grenade ctor; skipped.
- 8234C5A0 (144 B): unknown owner (IsActiveAndHasTarget class), writable float globals, float arg in f1; skipped.
- 823007B8 (132 B): state-machine step storing unnamed gap_ function pointers (82302808, 82299000); skipped.
- 82304E30 (172 B): action-state class (same family as 823007B8, cBaseActionIF unmodeled); skipped.
- 8231D9D8 (116 B): std::allocator<wchar_t>::allocate with _Raise length error; STL template, skipped.
- 8231BC58/8231CDB8/8231F308 (Memory.cpp hint): STL locale/facet internals; skipped.
- 8243B900 (136 B): XL_U_cStream factory; callees 829296E0/8243B988 unnamed/todo; skipped.
- 8247C270 (180 B): inline std::string temp + vector push_back (cScalerManager); skipped.
- 82445360 (224 B): cAchievement copy-assign; class unmodeled, three inline std::string assigns; skipped.
- 8243F5C0 (128 B): cAchievementSetCache map insert; callees 82457FA0/8244A368/8245B9B8 unnamed; skipped.
- Family: action-state enter handlers (set char+0x49E state byte, +0x114 = this+0x18): 823007B8, 82304E30, 82314BA8 (+HandSmall13/6 precedents). Needs the cStateMachine2/cBaseActionIF state base modeled before writing.
- 8233F0B0 (220 B): VMX vupkd3d; skipped.
- 82624C10 (192 B): XUIFE_XUI_cVideo singleton with vtable 8209EE30 + unnamed ctor 82B672E4 (sibling of done 82624CD0); skipped.
- 82690F68 (136 B): XUIFE element child-by-name lookup via std::map find (82692260/823839D0); skipped.
- 82690470 (196 B): cObserverSet list insert; callees 82695470/82694E80/82682EF0/82699C70 unnamed; skipped.
- 826542E8 (180 B): splash screen-order lookup; calls unnamed Xam import thunk 82B67024; skipped.
- XUIFE_G_cServer.cpp 826163E8..82619488 (12 fns): class cServer unmodeled; methods are secondary-base thunk-adjusted (this-0x124) with unknown 826151F8/82693878/8241C078 signatures; model cServer (file Game/XUIFE_G_cServer.cpp) first.
- 82192520 cMoveToObjectAgent random-target pick: globals DAT_8306BC3C/BC44/BC48 (rand state object) unmodeled; revisit when RNG object is typed.
- 8219DA48 cIntelliFleeAgent event poster: cAIEvent ctor sub_8213FE38, allocator 82140960, Post 82140A40, vtables 8207E620/44/68 unmodeled (cAIEvent family).
- 82190E88 cMoveAgent ReachedDestination event post: needs cAIEvent/cAIEventManager (8214 0960/0A40, cReachedDestinationEvent ctor 82189AD8) modeling; same blocker as 8219DA48.
- 8219BB50/8219C758 path-filter delegates (slot 0x10 class == 82DECB5C, then 82192FF8 on agent+0x138/0x13C, else 821904D8): owner class not evidenced.
- 821B0E90, 821A9F40, 821A9DE0, 821A99A0 (agent event posters: alloc 82140960(pool 82BACF90,0x48) -> ctor -> Post 82140A40 on g_i_82DE23A4 mgr; owner agent class unevidenced); 821BF2C0, 821BFC00 (route classes, owner unevidenced); 821BA138 (cVehicleSensing, float args to virtual).
- (resolved) event posters 8219DA48, 82190E88, 821B0E90, 821A9F40/9DE0/99A0 done with the raw pool/post recipe (see HANDOFF).
- 8218C300 (+ family 8218B680/8218B8C8/8218BE38/8218C970, cMoveAgent-derived, event type 0x2B poster): owner class unevidenced; 82154B10/82154C00 (cInterestingObjectEvent posters), 8214C940, 82155528, 8218F970: owner unevidenced.
- 821C6180/821C6258/821C6330 (stream-serializer on-stack file stream 0xA0, owner unevidenced), 821C4E78/821C4A80 (float args / bad Ghidra tail), 82164E10/8216B518/82154D10 (large event posters) deferred.
- 82196188, 82196878 (agent member with fixed-size ring/array at +0x1A0, owner unevidenced), 82185C30 (ComputeWith, stack-arg), 82186D68 (heading atan2 helper, no owner), 8218A798 deferred.
82AA2248 (MAO media-downloaded state): large, this arg lost in Ghidra, many unmodeled callees
- 82AA76D0: md5-based id generator, locals/md5 context arg types unclear (calls 82AA7460/82AA7580); revisit with md5.cpp
- 82AA9918 and unnamed 82AA9A58..82AAAD08 block: owner unknown (no strings, callees outside Massive: 8292DE98, 82742560); needs owner id
- 82A9B938/82A9B9C0 (CRequest ReadU64/ReadFloat): tail call to 8294EF18 with value in r3/f1 (byteswap helper?); arity clashes with variadic log extern
82A9C3C0: AppendU64/Double; calls 8294EF18 with 1 arg (clashes with variadic log extern)
82A9C428: AppendFloat; calls 8294EF18 (float conv, clashes with variadic log extern)
82A9CEB0: client shutdown globals; 8294EF18 call has unknown args (log vs. other), table at 82BA371C
82A9CF50: CNetworkManager helper; unmodeled 82AA3920/82AA39B8 (callback-holder object) and 8207CAA8 string
82AA3B88: HTTP header wrap, needs asm-level args for 82A9D050/82ABD620 (snprintf fmt order)
82A9E740: CZone impression-update handler, needs CMassiveAsset ctor 82AA4F00 prototype (14 args incl. 2 floats + stack slots 0x56/0x5e/0x74/0x7c)
- 82AA0C78 CMassiveAsset base ctor (+ derived ctors 82AA5A18/5A80/5B48/5C58, 82AA4F00): needs CMassiveAsset class model (vtable 82061368, 82A9B0C0/B028/B068 bases).
- 82A99F10 (Shutdown AdClient Library) and 82A9A988 MassiveAdClientTick: call CRequestManager/CRequestProcessor/CNetworkManager statics, whose classes are defined only inside network/*.cpp; need a shared network header first.
- 82A99D58 CMassiveClientCore init (creates CRequestManager/CNetworkManager via 82A9C9A0/82A9D490; needs shared network header)
- 82AA0920 (856 B): LSP enumeration needs the Massive server-list class (82A9B290/B2C8/B2A0/B3B8/B400 list helpers) + XDK enumerator structs; frame 0x1120. Deferred.
- 82A18768/82A186B0..82A18C88 XML node helpers (children array +0x18, count +0x20, name +0x10; 82ABD120 = string compare): no XML node class modeled/named in retail strings; needs owner class evidence.
- 82A46640 (ComputeWith, 240 B): owner class unknown (this+4 -> list at +0x54/+0x5c; 82A1C9F0 predicate, 821796C8 helper).
- Havok shape funcs 82954860/82954BC8/829558F8... (BoxShape/TtrcBox/...): entries of a per-shape function table at 82047514 (82954860,829A4CD0,82954A38,82954F70,82954BC8,82954FE0,829548C0,82954B50) preceded by the 'BoxShape' name; also pointed from 821158D8 table. Table owner/slot meaning unknown, so no real names yet.
- 8294ECA8 (96 B, prints '(null)' when arg is 0, else vtable slot 3 of this with string+len from 8294DFF8): text-stream class unmodeled; callers 8294ED58/ED90/EDE0/EE30.
- 82954098 read / 82954158 skip / 829541D8 hasMore / 829542C0 forward / 82954390 ctor / 82954410 dtor (vtbl 82047108, base 820E5958): buffered stream reader family (buf +0xC, pos +0x10, end +0x14, inner +0x8, refill = vtbl slot 0x2C; allocator global 82D1AEE8). No class-name evidence; asm summary in work/sum_8295a.txt. Needs owner name before writing.
- Done: hkBoxShape slots 82954860/82954F70/82954FE0 (src/havok/shape/hkBoxShape.cpp), hkTriangleShape accept 829575F0. Still todo: 82954BC8 (TtrcBox, 932 B), 829558F8 (TtrcCylinder, 1428 B), 829577B8 (TtrcTriangle).
- 82956338/829561A0/829580A0/82957D68/82957DC8/82957F40/82958158/82958220: shape-table small functions with no identifiable owner class (thunks, 0x30-elem quicksort, dtor/ctor of unnamed class, 829792D0 unknown helper).
- 82957E48 (ctor, derived from 82957DC8 base, 32-entry -1 table at +0x1C): unnamed class.
- 82957F88 (276B, linked-list search w/ flag bits; unknown class).
- 82959450 (dtor, 2 refcounted members +0xC/+0x10, vtbl 820478D8), 82959758/829597F0 (reverse 'all children true' dispatch over ptr array at +0x10/+0x14 resp +0xC/+0x10): unnamed classes (collision-filter-list-like).
- 82959940, 829598A0 (reverse-iter bool dispatch, vtable slot0), 82959C28 (dtor vtbl 82047948, 2 refcounted at +0x10/+0x14), 8295A200 (fwd vtbl+0x1c, sets +4 flag), 8295B060 (SoA->AoS vec4 unpack, this+0x30), 8295BAC8 (profiler wrapper, 829AAED8), 82959A70 (multi-inh dtor, vtbl 82047924), 8295B768/B868 (dtors vtbl 82047B0C/B34), 82959320 (deleting dtor vtbl 8204788C): owner class unnamed.
- 8295A438 (profiler-wrapped fwd), 8295C1B8/C748 (Accept, tag 82047BE8/C70 unnamed), 8295DB90 (dtor vtbl 82047D34, array +0x40), 8295DF80 (buf dtor +0x60): owner unnamed.
- 8295E388 (xform fwd vtbl+0xC, uses 829A2710), 8295E8D8, 8295E958, 8295E9E0 (vtbl+0x24 overloads): owner unnamed (TransformShape-adjacent?).
- 8295EF60 (ctor vtbl 82047E94), 8295EFA0 (dtor, child +0x10), 8295F5B8/F630/F6A0 (composite fwd, children +0xC/+0x10, slots 0x18/0x20/0x24), 8295F8A0 (factory, ctor 8295F7A8): owner unnamed.
- 829607D8 (fwd vtbl+0x1C to +0xC/+0x10), 82960B70 (deleting dtor vtbl 82075178), 82960CC8/82962120/82962270 (alloc+ctor factories 0x14/0x38 bytes, vtbl 82048FF8/82049074), 82960EE0 (release loop, stride 8): owner unnamed.
- 821475C0 (debug HUD 'Critical Characters', globals 82DE2366/82E523F0, draw 82299000), 82138728 (console cmd non-physical target, *(82DE27E4)+0x418..): owner unnamed debug code.
- 8215B520/B568 (Vec3 by-value thunks to 8215AE70/AF78), 8215B638 (yaw atan2), 8215B6A8 (Vec3->Vec4, cActivityManager+0x120 elem0 IsPositionInside 82136200), 8215CFC0 (alloc 0x180 + ctor 8215D008), 8215F228 (reset, vcall +0x24 on this+0x90): owner unnamed.
- 82332930 (crowd Render/obj VB/IB header fixup, string 82096858), 82353BF8 (cDynamicBody::Init caller + PlayAmbientSound(4), r4 is object), 823B8810 (parse 'level<N>' index via _strlwr/strstr/atoi): owner unnamed.
- 8245FB70 (cNetCommManager lazy-create 0x338 obj via sub_82469818/824699A0, then g_pNetState+0x118=8, vcall on 82DE3F3C+0xab8): method name unknown, not written.
- 8241C718 (XL_cSession, 'End creating session'): virtual-base this adjust (vbtable at this-0x20), XL_cSession.cpp not modelled; skipped.
- 82660470 (XUIFE_S_MM_cInvite): bl at 0x8266052C has no resolvable target in dis.py (64-bit time-like out-param at sp+0x50, stored to this+0x90); skipped.
- 82670330 (XUIFE_S_SI_cAbsorbtion): needs wide cString::Format (retail one differs from modelled cStringc::Format 82382388) + cString assign to std::string at this+0xB8; skipped.
- 827205E8/82720698 (SpeedTreeRT Set{Branch,Frond}WindMethod): dis.py shows unresolvable bl at +0x54 (blank target); needs target name.
- 82295598/82295710 (BoxSpin_anim.anm, animcam): owner class unknown, left todo.
- 822ECDE0: stack action-request struct with bitfields passed to todo 822D67C0 (cActionManager); skipped.
- 8242B600 (leaderboard writes queue cursor): owner container unknown, left todo.
- 82423EE8/82423F78 (XUserSetContextEx/property 'Begin updating ...'): owner class unknown (Live update-context); left todo.
- 82488BF8 (cTrajectory scan via vslot 0x260): owner class unknown, left todo.
- 8249BC28 ('Deactivate NOW' console cmd): command name unknown, left todo.
- 8251A0D0 (_PROPLIGHT_%d): owner class unknown; 82396F38 handle struct + 82DE2708 table unmodeled.
- 823D0478 (HUD icon/strip texture config reader, sub-object at element+0x2C, sibling of ctor 823D03C0): class name unknown, left todo.
- 821C07E0/821C9AA0/821C97E8 family (XML attribute getters ScriptName/ChildID/AgilityRequirement over Linear_821C0448): owner XML-node class unknown; left todo.
- 82612130: 'Idle %s' builder; virtual slot 2 on arg returns wstring, result built via todo 8267C5D0 into 0xC-byte struct; type unknown.
- 826EFEC0/826E6308: XUI SDK internals (XuiResourceComposeLocator/'://'), library code; skipped.
- 8263FE48: Button binder with VMX vector (lvx128/stvx) args; deferred.
- 8260BC58: 'frontend automation - ' log builder (Linear_82282B00 + wstring operator+, result discarded); owner unknown; deferred.
- 821E8058: cAIEvent-derived RetDebugString (' Toucher: ', obj ptr at +0x4C, name via cScriptHost slot +0x10); owner event class not identified.
- 821FE830: ctor of a 0xA18+ byte object (10 x 256B wsprintfW rows L"...", count at +0xA00), called only by 82205850 (cRaceMission ctor, todo); class name unknown.
- 821E7D50: cAIEvent-derived RetDebugString (' Amount: ', ' Type: ', cString::Printf); owner event class not found in src/.
- 822B6B30: vector (lvx128) position copy + float add; owner unknown; deferred.
- 823DB218/823DB908/823DB150: HUD skill-strip config readers (skills.* via 823CF528/823D8168/82405268, all todo); owner class unnamed (callers 823DADE0, 823DA298/823DA568 'skillstrip.png').
- 8241C380: XSessionCreate wrapper; needs the Live::cSingleton<>::Instance address at C3EC (target unresolved by dis.py) and todo 82425078.
- 82440518: achievement enumerator start (deque + unresolved cSingleton::Instance); deferred.
- 825877E0: console cmd 'Showing PoS for %s. %f' (cParser + 825871E8/82587148/825875C8 todo); owner unknown.
8249CE38 HK_MEMORY%03d dump command: owner unknown, uses CtorVT46820 (8294EF20) + vtable slot on 82D1AEE8; skipped
821C9B58 cStandInParentPoiNode::Load: custom vector (821D3138/821D2FB8/821D2E98) and stream type unmodeled
- 82534740 console "playback": 2280 B, wide-string path search loop with unmodelled helpers; 8256F640: registered without a command name.
- 8242A580 / 8242A2E8 (XL_cStatistics enumerators): inline aligned buffer allocation with an unmodelled functor.
- 8241C078, 8241D068, 8241DF40, 8241EFD8, 82424FF8 (XL_cSession area): unmodelled virtual-inheritance ctor/functor/stream/deque types.
- 8241F0F8, 8242B600, 82420528, 82426480 (XL containers): STL internals or unknown base ctor.
- 824412B8 (save-slot reset, caller 8266C7D8): unknown owner class and globals 82DE2E00/82DE3FB4; 8243BB88 (Live vbase dtor): unmodelled 8243B588 and cUpdateManager::Remove; 824583D8 / 82459C80 (XL iterator remove/find-if helpers): unmodelled iterator helpers 827407D0/82450D60.
- 82452FF8 (erase-range clone): iterator increment call target at 30AC is unresolved in dis.py; same shape as XL_cStatistics_MapEraseRange_82451E18.
- 82453688 (map<wstring,...>::insert): inline wstring compare via 82AB9D98 and XL_cWStringLess; deferred.
- 82453BF8 (erase-range clone, LiveTree_Erase_82457880): iterator increment call target at 3CAC unresolved in dis.py.
- 82454080 (vector<uint>::insert one, 716 B): deferred, large grow path with memmove_s.
- 82457EC0: local std::wstring temp (_Tidy via 8213BFF8) with unknown params.
- 824572D0 (vector<bool> grow/insert, called by 824564D0): bit-iterator temps and 82453F80/8245B398 unmodelled.
- 8245B0D0 (deque copy_backward with RefPtr elements): unmodelled deque iterator helpers 827407D0/82450D60, same as 824583D8.
- 8245B4A0: introsort over 20-byte elements (needs 8245BBB8 partition + insertion sort helpers); deferred.
- 8245B710/8245B4A0/8245BBB8: introsort family over RefPtr heaps; needs helpers 8245C178, 8245C880, 8245CEA0, 8245D348 first. 8245B630: basic_string assign (unmodeled std::string).
- 8245DD88: owner class unknown; globals 82BA6426, 82BA888C, 82DE3E88/8C, 82C438A0 unmodeled.
- 8245DE28: unknown owner (1280x720 display-mode setup), callee 8245D990 unmodeled.
- 8245E508: operates on global object 82C438A0 (subscriber array, count at +0x1EB10); global/class not modeled (same as 8245DD88).
- 8245C9F8: uninit-copy of 0xD4-byte class with virtual base (vtables 820ACA54/58, 820E5958); class unknown.
- 8245E1E8: loads d:\exporterout3b.bin (fopen/fread/fclose = 82AB6F80/82AB7B98/82AB7048); owner file and globals 82C623B0/B4/B5, 82C448B0 unknown.
- 82461608: needs global 82DE3E98 (net socket owner) not modeled; its callee CWNet_SocketShutdownClose_824615B0 is done.
- 8245F8E8: local event/packet structs (vtable 820E5958, 825379E0/82537280 callees, globals 82DE3F94/F90, 8308C334) unmodeled.
- 8245F520/8245F670?/8245F7C8/8245F998/8245FA70: packet reader/writer family (825379E0, 82537280, 82537E00, 82537F20, 82537FF8, 82536E78; globals 82DE3F94) unmodeled; do those helpers first.
82466AC0 (264 B): CWNet type-0x15 text message builder; 0x199-byte message with wcslen/memcpy and +0x10 timestamp, layout unclear
82466BC8 (232 B): sibling of 82466AC0, type-0x16 text message, same unclear layout
82466220 (308 B): packet/stream serializer with local writer object (vtable 820E5958) and 825379E0/82537280 write helpers; stack layout unclear
82466848 (372 B): CWNet type-0x23 0x55-byte message builder (object name 0x1f + transform via 8213C980/82462D98); stack layout unclear
824678D8 (452 B): packet-reader record parse using 825xxxxx reader helpers (locals overlap, layout unclear); sibling of 82466220
82469050 (456 B): sync entry per-frame update with several vtable calls whose args are lost in the decompile (needs asm pass)
82468310 (380 B): clock-offset sampler copying a ring buffer (+0x300 vector) into a stack array, sorting via 82470180; inlined modulo/trap logic
82469218 (572 B): per-slot sync send with tick-as-float timing and vtable slots 0x30/0x3C; deferred (>500 B, typing unclear)
824694D8 (456 B): sync entry list sweep with inlined intrusive-list unlink + pool return; msg buffer (5 B, type 0xD) layout unclear
82468010 (464 B): comm message dispatcher switch on type (9/10/0x18-0x1C), calls blocked 82468310 and 8246C5A8 with unclear args
8246BFA0 (300 B): builds a 0xA000-byte stack buffer message (type 0x1C) via cSyncManager::WriteRecord; large frame, deferred
8246BDC8 (472 B): type-0x1B delta-record sender with 0xA0A0 stack frame and byte-compare loop; deferred
8246C0D0 (252 B): sibling of 8246BFA0 (type-0x19 sender, 0xA080 stack buffer)
8246C1D0 (492 B): type-0x1A sender, 0xA090 stack buffer; same family as 8246BFA0
8246D530 (560 B): cSendMessageManager chunk packer (0x400 stack buffer, type 0x11 packets, retry via 825344D0); deferred
82470C20 (364 B): player-slot update, Ghidra arg mix-up (this vs param_2) and unclear vtable call args; deferred
82470180 (492 B), 82470370: int introsort/partition (std::sort of ints, calls 824706E8 heap); same family as 8245B4A0, deferred
824711C8 (300 B): cCWNetServerManager add-slot; needs unmodeled vtables 820AE210/820AE2D8 and sub_82381650 pool alloc; deferred
8247B5A0..8247C6A0 PerformanceScaler/cScalerManager family (+8247B858): needs cParser/vector/cMemoryBlock modelling and new file src/shared/performancescaler/cScalerManager.cpp; deferred
8247D8E0 (492 B): cPhantomBody pose update with VMX vector math (vectorAddFloatingPoint); deferred
8247D000-82482000 small functions (82480128, 8247DD38, 8247E350 ...): owner classes unmodeled (vehicle/phantom body profiles), left todo
TtcRayCast::* (82493FF8, 82494178, ...) and other profiler-scoped functions: need a modeled profiler scope (TLS r13 buffer at +0xC/+0x10, TB timestamp, DAT_82BA1BE8); no pattern in repo yet
HUD_cTimer.h family (82403E60, 82403FF8, 82404668, 82405F18): delegate objects need unmodeled vtables 820A7AE8/7AF0/7AFC and sub_82381650 pool alloc; deferred
82400AB0, 82400C88: ring-buffer queue of wstring ptrs (clear/pop_back); caller 823DD5E0 unmodeled, owner file unknown; deferred
82418F80 (280 B): XL_cPreference init; list-insert via sub_8244C120 with stack node + string helpers, arg conventions unclear; deferred
8241B608 (540 B): XL_cPreference per-frame update; Ghidra negative offsets from this+0x28 sub-object, many unmodeled helpers; deferred
82419108 (328 B), 82418F80: XL_cPreference queue-entry + string copies with virtual-base adjust; family deferred
8241CDF8, 8241C8F0, 8241CB10 (XL_cSession): inline virtual-base object construction with vtable data (820ACFD0/820ACF80); deferred
82428EC0 (340 B) and similar XL_c* async-op constructors: virtual-base RefPtr objects with inline vtable stores; need a modeled base-object layout first
std::map/set/list/deque template instances (0x82445000-0x8244F800, e.g. 82448200 head-node init): no template-owner file in repo; need one shared instantiation file modeled first
- 82498170/82498328 cTrajectory ctor/dtor: vtable-literal stores (820b804c/820b8068) + 8298Cxxx base unmodeled; 82496830/82496AA8 cShapeCast (628/704 B) deferred.
- 824B7898/824BE478 and 0x824A0000-0x824C0000 smalls: owner class (big vehicle/char class, offsets 0x3630+) unmodeled; 826D5358 Xui::CXuiSimpleArray<CXuiString>::RemoveAll: no Xui array model; 82492A58/82492B18/824942D8: vector-struct by-value forwarders.
- Memory.h std::map/set node instances (8271A400 head node, 8271AE68 erase w/ std::string) at 0x8271xxxx-0x8273xxxx, 0x82570090-0x825F5508: need rb-tree node + std::string model; 82741CB8 Newran throw: needs std::string/_CxxThrowException model.
- 82295598/82295710 (BoxSpin animcam object, g_pAnimcamObject, class at 0x82284xxx-0x82296xxx) and 826A6570 (path StaticVector 831A4650 'D:\\' init): owner class unmodeled.
- 82572670/82572D30 (map node buy/copy, 0x61-byte nodes, map/set<T> too long at 82571348), 82682408, 8269DF78, 8273D9E8, 82736E00: std map/vector instances with no owner file; template from IdvSpline.cpp helpers once owner known.
- 0x82284000-0x82297000 camera manager (Ret1stPlayerCamera 82284BE0, exposes at 822843E0): class name unevidenced; 82284170 VMX, 82284890 event handler (list at +0xEC, 82284FA0 at +0xF8/+0x1C8) need the class modeled.
- 829DD3B0 (Constraints, secondary-base thunk calling 829F2538), 8294ECA8 (log-style forwarder, Linear_* family) , 82A24608/82A2EC00/82A30DC8 (RawData), 82A38FE0: no modeled owner; skipped.
- 82B652C0 (Xui g_classMap atexit dtor, buckets 831A4798..831A4804): no Xui class-map owner file modeled; skipped.
- 82164A50 (UsePOI attr reader; unnamed import thunks 82690BC0/82ABD120/82AB5EA8, owner unknown), 821E8058 (cAIEvent subclass RetDebugString w/ ' Toucher: ', class name unevidenced): skipped.
- 821FE830 (10x0x100 wsprintfW buffer init, member of cRaceMission at +0xA00, base chain unmodeled): skipped.
- 821E7D50 (Amount/Type RetDebugString, likely cDamageEvent, vtable 820E8058 slot unverified; xref.py found no vtable ref): skipped with 821E8058.
- ScriptGlue.cpp (src/shared/script) is an invented grab-bag name. Retail glue thunks (8217B2xx-8217FCxx) are instantiations of the cMethodFunctor_{0..7}Arg / cConstMethodFunctor templates (source_paths.txt: shared\script\exposure\*.h) registered via cMethodInstanceRegistrar/cGlobalRegistrar/cRegistrar. Migrate by modeling those functor templates; append nothing more to ScriptGlue.cpp until then.
- cMissionManager ctor 822024E8: class (base 821FF868, vtables 82084150/820840FC, global 82DE23C8) not modeled in src.
- 82448F48 (deque<8-byte virtual elem> pop_front, caller 82434090 unowned): owner file unknown.
- 82449BF0 (vector<0xB0 elem>::clear/erase tail, caller Live::cMonitorPlayer::Update 82437518 + 82449948): template instantiation, element type unmodeled.
- 82449DC8 (deque push_back 16-byte elem via cMemoryBlock inline alloc, caller XL_cSession_IsReady): allocator inline not modeled.
- 82438410 (leaderboard-ish weight accumulator, caller 824389E0 unowned): no owner evidence.
- 8244A4F0 (vector<bool>::push_back, caller 8243F640): needs iterator temporaries from 82453F80/824564D0.
- 8244B4D8 (priority_queue pop with iterator temps, caller XL_cBillboard): temporaries unmodeled.
- 82612130 (builds L"Idle %s" label string, string class _Tidy): no caller/owner evidence.
- XUIFE_S_M_cIslandController (82639970 area; 8263AF70 boss-name button lookup, 8263B148): class not modeled.
- 82618230 XUIFE_G_cServer ctor: two stack temps copied via sub_8260F658 (type/size unknown, param_2+8), virtual-base vtables 820E73E8/820E7380; needs the request type modeled.
- 82641DB8 XUIFE_S_G_cGarage ctor: cMemoryBlock temps, wstring assign, 3-element observer array loop, cHud::PostMessage; too entangled.
- 82646C60 cLeaderboardList: stack temp for 8267FBE0/82697740 unknown type; skipped.
- 82670330 cAbsorbtion: inlined wstring temps (sub_82435A58/82382308/8213C1C0) + cLocalisedString; skipped.
- 82166368 cTraversalCallback: inlined cMemoryBlock allocator + vmsum3 float; skipped.
- 821C2608 cNavigationManager ctor: std::list inserts via 827133F8/82552BC0 with temps; 82214BA0 cAnimEventSequence: Ghidra garbage, needs asm.
- 82209180 cRooftopRaceMission: vector push_back with stack temp (821EB298) + vec4 copy; skipped.
- 82192520 cMoveAgent/cBrainState: inlined cRandGen LCG + trapWord modulo; skipped.
- 823FC580 HUD ctor (400x 0x480-byte sub-objects, timer 820A7AF0): owner unknown (HUD_cTimer.h is only the inlined timer); no owner file evidenced.
- 82418F80 cPreference: wstring temps + list insert (8244C120) + Name(); skipped.
- 823434E8 cCrowdPhysicsManager: VMX cross-product/compare intrinsics; skipped.
- 82348138: vehicle damage-morph entry (callers 82347xxx, cVehicle_ReleaseEntries 823485C0); cDamageMorphManager hint is a string only, owner class not evidenced.
- 82437940 cMonitorPlayer enumerate: inline cMemoryBlock dealloc + XPresenceCreateEnumerator; skipped.
- 8243AFE8 cAddress: list iterator advance via 8244BFE8 with temp; not modeled.
- 82312548 cStateMachine2 state exit: stack arg for 822D68A8 + DAT_82E52AA9 state ptr unknown.
- 827120B8/827123F0 cResourceManager: unclear arg list (6 args + stack out), vtbl+0xC load; needs asm.
82714EB0 attributehandlerstrfuncs: stack-built alloc-descriptor objects (vtbls 8209EE94/54/74) + inlined wstring 8213BC38; unmodeled
8273A798 FrondEngine ctor: inlined std::string temp (8213B778) + dtor check; unmodeled
82741B88/82741CB8/82741D40/82741E68 Newran: throw std::logic_error via _CxxThrowException, no EH precedent; unmodeled
821BA138 cVehicleSensing: unmodeled base ctor 824E8FF8 + virtual w/ stack out-params; 82188E40 std::ios_base init (stdlib, unmodeled)
822ECED0 cBaseActionIF: VMX vmulfp128/lvlx vector math + many untyped virtual slots; blocked
823FB248 XL_cGamerTile.h inline: this is a 0x2678+ object (unmodeled owner), callback 823FB320; blocked
82572670 map node builder (owner of the map at 82571348/82570280 unknown; no evidenced file)
82616728 XUIFE_G_cServer: shared-tail fragment using caller's frame (param_1-0x164 locals); not a standalone function
Memory.h-hinted 8271xxxx-8273xxxx (e.g. 827373A8): std::vector<0x30-byte elem> template helpers with no evidenced owner file
82AAB018 hkBsdSocket::connect: sockaddr build (829297A0 inet_addr-style) + unmodeled socket class; 829F2C58 hkVisualDebugger: mixed 64-bit fields + 829F2B10 args unknown
82B65880/82B65990/82B659F0/82B65AB0: atexit dtors for global vectors (FunFree of 82D02030 etc.); owning translation unit unevidenced
82446780, 82446D70: std::vector erase/clear template instances (cFriendList callers); no owner file, need vector member typedef
82448F48: std::deque pop_front instance (caller 82434090); no owner file
8244B4D8: priority_queue RefPtr pop_heap instance (XL_cBillboard caller); template, no owner
8244EBE0: std::deque dtor/clear instance (cStatistics callers); no owner
82539268: RX2 asset-pack lookup (list 82DE4FA0, name +0x10); owner file unknown
825604B0: LuaCallStack.txt dump (wstring global 8306F3E4, logger 82DE403C); owner file unknown
8256EC88, 8256ED58: subtitle parser number conversion with wstring temps; blocked on wstring inlines
82584148: VoA subtitle start (cString temp + ST_cInterface); blocked on string temp
826A6570: startup string -> static vector assign (831A4650); string temp
826DA268 and other 826Dxxxx-826Fxxxx Xui:: runtime (XuiElement register etc.): XDK xuirun library code, writing it gives LNK1169 (see learning 2026-12-14)
82A24608, 82A0E8E8, 82A106F0, 82A2EC00, 82A30DC8, 82A6F050: Kynapse RawData property loaders; depend on unmodeled 82A231B0 (1064B)/82A18768 and no owner files
82164A50: UsePOI attribute parse (Kynapse/Game XML), no owner
82312548: character state exit (callers 82311EF0/823124D0); state class owner unknown
823434E8: VMX plane test (cCrowdPhysicsManager)
- 8254A800 (bastream, 292 B): inlined cFile::Open/ReadFile/GetFileSizeEx file-load with cFile temp + stack locals; Ghidra output garbled (params misdetected); needs asm pass.
- 8254A028 (240 B): std::vector<unsigned>::resize template instance (calls 825FB928 insert-n); no owner file.
- 8254C3F8 (128 B): fmod-based degree delta normalize (-180..180), 6 callers in 8228xxxx; no owner file evidenced.
- 82418F80/82419108 (XL_cPreference): inlined std::wstring temps + std::list insert (8244C120) + subscriber alloc; no owner for string/list instances.
- 82166368 (cTraversalCallback): vmsum3fp128 + vector subtract VMX intrinsics.
- 8238DD00 (cCharacterInterface): iterates GameManager (DAT_82de27e4) 16-entry slot arrays with frame-linked loop; GameManager layout unmodeled.
- 823FB248 (XL_cGamerTile.h): member of an unmodeled screen class (+0x2D8 flag, +0x2678 handle), not cGamerTile itself.
- 82714EB0 (attributehandlerstrfuncs): needs AllocateNormalForced with size from a field + inlined std::string temp (8213BC38) + factory 8270E560.
- 8273A798 (FrondEngine): inlined std::string temp (8213B778/82381778) around CIdvBezierSpline ctor.
- 82670408 (XUIFE_S_SI_cAbsorbtion): vector<entry>::erase/push_back instances (82452E40/8267FBE0) + observer-set Add with member-function pointer.
82676160 XUIFE_S_M_cMusic ctor: virtual-base class (vbase offset via vtbl+4, 82627528 base ctor) unmodeled
82691400 SG_X_cSelectDevice.h inline (SetListener-style; 12-byte struct args x2, 0x24 listener vtbl 820E69B4): header-only inline emitted in caller 82674040's module; no owner cpp until that screen is identified
823434E8 cCrowdPhysicsManager: VMX (vmsum3fp/vperm) plane test
82334C98 crowdCacheRTW: VMX + global scratch table
8229EC68 cCharacter (Init-phase): hidden-return struct, offsets 0x1354/0x1070/0x1430 unmodeled in cCharacter.h
823DBB28 HUD element ctor w/ embedded timer (callback 823DC188, HUD_cTimer.h line 0x1E7): owner class file unidentified
823E8280 HUD_cObserver.h ctor (string temps, font): header-inline ownerless
824F0610 cPathPhantomManager: inlined intrusive-list unlink/relink via stack temp w/ vtbl 8207B734/820E5958; needs list node template
- 8247D8E0 cPhantomBody: VMX vector add in the no-body branch (vectorAddFloatingPoint), not expressible.
- 824CCA98 cLandVehicle: VMX (vsub/vmsum3fp128) distance test, not expressible.
- 824E91E8 cObjectPathPhantom: inlined intrusive list splice + vector-register args, not modeled.
- 82506610 / 82506700 helicam .hrep record open: no owner file evidenced (only called by ConsoleCmd_recordhelicam); logic is OutputDir+LogFiles\+name_RunNum+.hrep -> cFile::OpenForWrite(82C62B20).
- 825431D8: XL_cGamerTile.h inline (AgentSkills.sav), no owner file.
- 82599120 cRouteData: VMX normalize (vmsum3/vmul), not expressible.
- 825B8F30 cGlobalLightManager: vector-register args with uninitialised stack lanes, not modeled.
82428EC0: inlined virtual-base ctor (0x28 obj, vbase offsets), classes unmodeled
8241CDF8: inlined virtual-base ctors (cSession player state objects)
8241E8A0: map find-or-insert with inlined session-info object ctor
826A8940: stack-built cFile/allocator objects (vtables 8209EE54/94/74) unmodeled
82722088: SpeedTree camera-change check with packed 64-bit vec3 stores and uninitialised lanes
82618FC0: XUIFE_G_cServer entry ctor with virtual base (vtable 820E7070), class unmodeled
82599A58: route loader, parse loop with wcscmp tokens and float lanes, 648 B; research cap
821BA138: virtual call with out-ptr + 4 floats + int arg (ABI slot mapping unclear)
821C2608: cNavigationManager ctor with inlined bases/lists, class barely modeled
82439DD8: XL_cStorage save node insert with inlined list<T> too-long throw
824C3828: cRigidBodyProfile event send with inlined RWS message scope
824B2C60: cRigidBodyProfile loop with inlined wstring temporaries and RWS event
825F4410: shader define-list string builder (inlined strcat), no owner file evidenced
821E8058: cAIEvent subclass RetDebugString (' Toucher: '), owning event class not evidenced
ScriptMethod_821809B0 family (821809B0..824F1A98): functor template Call instantiations (member-pointer thunks); no owner source file, ABI of float args unclear
82348138: vehicle damage slot update with 3 unmodeled callees (823A3620/823A0580/823A0430) and double args; owner class unclear
823CFA68/823CFCC0/823D1D30/823D5D38: HUD component config parse (opacity/position/size/colour) vtable-only, owning HUD class not evidenced
8263FE48: map icon ctor with VMX 16-byte vector copy
- 82664068: screen ctor (hostButton/joinButton), screen class/owner file not evidenced (only caller MakeScreenObject_8268F498)
- 82641DB8, 82641C80, 826547B0, 826A8940, 8267AA68: inlined list/ref-count/cFile/hash helpers with unmodeled types; skipped
- 82713D08, 8273A798 done; 82418F80, 82428EC0, 823434E8: inlined list/virtual-base ctor/VMX; skipped
- 826115B8, 82611690: unknown vector helper args / ambiguous this; 82611B40 deleting dtor (DeletingDestructors.cpp grab-bag); skipped
- 824E91E8, 824E9068, 824E9750: path phantom class unmodeled / float arg mapping; skipped
- 8241E8A0, 82396F38, 82334C98: inlined map insert/long loops/VMX; skipped
- 8225B4F0, 8271DDA0, 82726178, 821BA138, 82679D28, 82618FC0, 82618230: owner not evidenced / ABI-exception-virtual-base blockers (xwb bank loader, SpeedTree +0x3160 setter, branch-data parser, vehicle sensing alloc, observer loop, cServer ctors)
- 823DB150 (HUD skills level-up timer init), 82283208/822833E0/82280630 (wstring/music-parse templates), 82282D48 (lua thunk): owner not evidenced
- 8247B738, 8247BE80, 8247C158 (PerformanceScaler ini save/load/console), 8245F520, 8242B600, 82312548: owner file not evidenced
- 826DC4A8 (XuiNavButtonElement ObjectProc get/set 0x803/0x804): defining XuiNavButtonElement::ObjectProc in src/xui/XuiClassRegister.cpp compiles but the link fails with LNK1169 multiply defined symbols; reverted. Body: 0x803 copies m_p04/m_08&1/m_0C/m_10 to msg data, 0x804 XuiCopyString(&m_p04,data[1]) then stores flags.
- 82A24608, 82A2EC00, 82A0E8E8, 82A106F0 and other Kynapse RawData readers (82A..): owning Kynapse class not evidenced per function (generic slot-0x14 / 82A18768 pattern)
- 82959520, 82959600, 82960588, 82960680, 8296BBB8-8296BE30, 829785E0, 82978748 etc (Havok collision agent timer-scope methods, Tt* names): owner Havok class per function not evidenced; mftb timer pattern unmodeled
- 82164A50 (UsePOI property parser), 82188E40, 821E8058, 821FE830, 82A46640: owner class not evidenced (no source siblings).
- 823DB218, 823DB2C0, 823DB908, 823DF300, 823DF3E8, 823E1600 (HUD skills/box config readers): owner class not evidenced (no src siblings), string-template inlines.
- 82539268, 824C47A8: owner not evidenced (asset-type registry list walk with inlined strcmp).
- 826547B0, 82667238, 82612130, 82662C80: XUIFE ctors with inlined list/string/stack-object locals and virtual-base init; deferred.
- Havok 82952838, 8295CF88, 82963C70..829FA8B8 (hkArray name-record ctors / stat walkers): owner not evidenced.
- 82166368, 823434E8, 82599120 (VMX); 82418F80, 82419108 (inlined list/string).
- 824EA158, 824EA320 (cVehicleTrainer member set-transform: aligned 16-byte VMX matrix copies + 82987F90 physics calls), 82484658/824E... shared cAIEvent deleting dtor 82484658 (cSafeDeletablePointer at +0x40, unnamed event family).
- 8217A108, 8217A260, 8217A328, 8217A480, 8217A548 (name-lookup over a Kynapse registry via 8217AEA0 with inlined strcmp, called from cCharacterBrain.cpp): registry owner class not evidenced. work/callerscan.py (threaded; args: max size, workers) lists todo functions whose callers carry .cpp hints into work/callerscan.txt; caller file is a consumer, not proof of ownership.
- 82342C80 (cCrowdPhysicsManager ctor, 304 B): VMX lvlx/vrlimi128 vector init + inlined cNetRoleObject base; blocked.
- 82335928 (crowd cache rebuild, 364 B): vector arg (lvx128) to 82340268 plus inlined cMemoryBlock alloc via pool vtable; blocked.
- 8236F120 (364 B): VMX vsubfp/vmsum3fp128 ray-vs-sphere math; blocked.
- 8218DC38 (agent ctor: Linear_8215FF50 + vtable 8207D820, floats +0x68/+0x6C, byte +0x70): no class-name evidence for vtable 8207D820.
- 8218A070/8218B170/82196A90/8219ED28 (agent ctors created inside cCharacterBrain ctor 8215E278): agent class names unevidenced; brain-member to string mapping speculative.
- 8242FA40 (XL stats request ctor, vtable 820ACB88, weak ref at +0xC): class name unevidenced.
- 8242FCE8/8244D8E0/82428450 (XL stats op ctors with vtable 820ACB90 etc.): class names unevidenced.
- 825371F8 (replay stream Close: CloseHandle +0x14, free buffer +4; called by Bin In/Out dtors): shared helper, owner class unevidenced.
- 825CDC28 (cWater AABB corners): VMX; blocked.
- 8253E2D8/8253E350 (loading-video global 82C6324C: lock slot, counter +0x60, event +0x68): owner file unevidenced (callers span cXUIFrontEnd, cVideo, cScreenManager).
- 8260F9D8 (virtual-base ctor/dtor with vbtable stores via [this+4]/[this+8]): blocked (virtual base).
- 8247EE90 (hkMeshShape-derived ctor, vtable 820B4A1C, used by cEnvColLoader/cStrEnvColHandler): class name unevidenced.
- 8248C308 (cPhysicsUniverse init, VMX matrix copies): blocked.
- 827271F0 (SpeedTree string reader into inlined std::string reserve/+=): blocked, std::string modeling
- 8272EBB8 (IndexedGeometry strip add; std::vector<...>::resize callee address unresolved by tools): blocked
- 8273F498 (IdvSpline string compare/assign inlined std::basic_string): blocked
- 8272DE90/8272F058/82730450/827305C8 (IndexedGeometry std::vector _Buy/resize inlines): blocked
- 826819B8 (pending-block queue drain: wait 8267C538, free each cMemoryBlock; owner class unevidenced, not cGameManager itself): blocked
- 82694B20 (vector _Buy copy): blocked
- 8294EF80 (Havok object ctor, vtbl 82046820, hkMemory alloc 0x1c; class name unevidenced): blocked
- 82954650 (hkClassMember::getSizeInBytes-like; no hkClass.cpp owner file/type table 82047288 modeled): blocked
- 8292F608 (lock/iterate helper over 8292F118/8292DEC0/8292E5F0/8292D870; middleware lib unevidenced, only callers are cArenaResourceHandler): blocked
- 82930210/829432C8 (0x829x graphics/middleware singleton init+refcount; owner unevidenced): blocked
- 82604320 (cWorldManager list gather; lvx128/stvx128 16-byte copy): blocked VMX
- 826034A0 (cVector dtor w/ cMemoryBlock), 82603708 (inlined intrusive msg-list temp + send via 82608480; owner unevidenced): blocked
- 82603820 (bounds test; VMX lvx128/vmulfp128): blocked
- 82611B40 (deleting dtor vtbl 820E6CD8, class unevidenced), 82612130 (cString::Format + inlined std::string _Tidy): blocked
- 823D0350 (HUD deleting dtor vtbl 820A7B4C w/ cVector member, class unevidenced), 823D1A70 (704B, deferred), 823CE0D0 (ExposePushObject glue thunk): blocked/deferred
- 8240B128: ctor of unnamed cNetRoleObject subclass (vtable 820AACF8); class name unevidenced.
- 8240C240: array dtor (80 x 0x18 elems, vtable 820AACD4) for unnamed class; unevidenced.
- 8240CED0: debug dump of unnamed object (vtable-only calls, format strs unresolved); unevidenced types.
- 82481028: this-adjusted (this-0x3abc) vcall wrapper around 824CCA98; owner class unevidenced.
- 82509380 (Stun claims %d victims console cmd): inlined list iteration + stack action message + cMemoryBlock dtor; deferred.
- 82506610/82506700: .hrep log-file open (cString::Printf on unmodelled 8306F348 object + global cFile 82C62B20); deferred.
- 82518B18, 8251C4A0, 82517CF8: small vtable-only methods; owner class unevidenced.
- 8256EE28: subtitle parse-error reporter uses unmodelled stream helpers 8261F090/826211C0/8261F1F0; deferred.
- 82599120: cRouteData normalise (VMX lvx128/vmsum3fp128/vmulfp128).
- 822057E8/822056B8: effect-instance release/spawn on unidentified race checkpoint object (+0x1624); owner unevidenced.
- 823DB3C0: localised-string assign + unmodelled HUD_cMessage singleton call 823DD778; no owner evidence.
- 823DD510: lazy HUD element table factory; header string at 820A6070 not resolvable via tools.
- 823DDB70: HUD message pump (circular buffer + inlined wstring + global history array 82de2834); 823DDAE0 vtable-only dtor, no owner.
- 825092B0 (list sweep, no string/name evidence), 8250A570 (rain effect, unmodelled 822A4ED0 spawn-effect signature + matrix layout): no command name evidenced.
- 8250A678: console cmd (swscanf float -> 824EDF38 on player+0x2d0), command name not evidenced.
- 82203A20 (cDistributionEntry ctor, 488 B): inlined cSafeDeletablePointer link/unlink + SpawnNPC with vector args; 82204338: unmodelled mission subclass (+0xD4/+0xD8/+0x90), no owner.
- 8220B260/8220B2B0/8220B3C0, 82207398, 822073F8: race-mission HUD countdown/state methods (globals 82DE28F4/82DE28F0/82DE44F4), owner class unevidenced.
- 82209F20/8220B018/8220AEC8: rooftop-race methods with 64-bit pair args and many unmodelled callees (8220C470, 82209350, 8220A098).
- 82408198/82408E48/82408218: HUD element copy ctors, bases (82403B58, 82408218) unmodelled.
- 82500BA8/82500C10: player-object (+0x13xx/+0x14xx) init helpers; owner class (cPlayer-like) unmodelled.
- 82510988 (cNonGameBase-derived dtor, 0x40-array delete loop), 8250FB00 (VMX lerp), 8250D1C8 (loop over sub_8250CFB8, no owner evidenced), 8250E720 (script glue thunk, ownerless): skipped.
- 823DF290 (callee 823DEFC0 has no function row/tool output unreliable), 823DE3C8 (dtor w/ vtable chains), 823DE598 (HUDTimerInit_82405C10 args unresolved), 823DBAB8 (gap_823D2538 sig unknown), 823DC188 (700 B, deferred): skipped.
- 8240C240/8240B128 (font/input area, no owner), 8220D8F8/8220F050 (pool dtor chain), 82213AC8 (vtable-assign ctor helper, class unknown), 82211C78 (inlined std::string copy): skipped.
- 82503AC8, 82504098, 82504A18, 825031E8 (unnamed console/player helpers in 8250xxxx, no strings/callers evidencing a command name): skipped.
- 82248EC0/82249090/82249100/82248F30/82249728 (std::vector<bool> reference/iterator proxies, STL template instances; _Xlen at 8224A340): skipped, would need template-instance modelling.
- Anim-profile family (82213AC8, 8223B5D0, 82224708, 82227868 ...): all depend on 82248B30 = std::map<int,V>::operator[] instance (insert helper 822491E8); blocked until a map<int,V> instance is modelled.
- 82500CB0, 82503218 (player-object method / yaw helper; owner class of +0x14EC/+0x163C unmodelled, 82503218 uses unmodelled gap_821858C0): skipped.
- XUIFE frontend (82612130, 82616728, 82618FC0 ...): virtual-base stream/string-heavy members with this adjusted by negative offsets; owner classes unmodelled. Skipped.
- 82205850 (cRaceMission ctor, 328 B): multiple vtable stores/secondary bases and in_r8 extra arg, needs cRaceMission layout; skipped.
- 82400B78 (deque<cString>::push_front, allocator gap_823802D0/82380A78/823808C8 sigs unknown), 823FB248 (Live gamer-tile callback registration, 82418938/82744B50 unmodelled): skipped.
- 8231D9D8/8231CDB8 (std::string _Copy alloc / std::locale facet init, MSVC lib internals): skipped.
- 82506610/82506700 (helicam record/playback file open): needs global cString 8306F3E4 (path prefix) type, cString::Printf 821E8A98 sig and cFile 82C62B20 Open/OpenForWrite sigs; skipped.
- 82503340 (player-owner per-frame update incl. AgentSkills.sav save; owner class with +0x1670/+0xB28 fields unmodelled): skipped.
8250CC40/8250CDA8: console history navigation with inlined vector/min-max logic (HUD console UI); skipped
82509380/82509508: Stun/Apocalypse console cmds need 8213BD68 (global registry lookup, DAT_82DE267C/82E523F0) + inlined cString; unmodelled
8250A270 (combust): calls sub_824EDF38 whose arity/6th-arg type conflicts with cAmbientVFX.cpp:104 float decl (retail passes int bool); fix signature first
8250A060 (possess): inlined cString temp (8213E4F8/8213EC88) + player vtable 0x104 chains; unmodelled
823DDAE0 (vector dtor chain), 823DE4B8 (needs blocked 823DE598/823DE630): skipped
823DFFB0: HUD scalar-deleting dtor chain (82403E00/82404800/823D6A58 ...)
823D76F8: config token reader, wstring::insert(end iterator) inline 8213C750 with control-flow gotos; deferred
823DB628/823DFFB0/823DDAE0: HUD scalar-deleting dtors (vector/base term chains); 823D6480 needs 82AB8200/82AB5EC8 (fmod/float->int libm) callee typing
- 823E5018 (HUD_cEquipment): loops on unmodelled 823E5410 (todo) with local struct; skipped
- 823E4700 (HUD_cEquipment dtor): vtable/scalar-deleting dtor chain; skipped
- 823E6AB8 (HUD_cVehicle): VMX matrix multiply; blocks callers 823E6CD0/823E6D38
- 823E73D8 (HUD_cVehicle dtor chain): skipped
- 823E7968 (HUD_cVehicle dtor chain): skipped
- 823E7D98 (HUD_cVehicle dtor chain): skipped
- 823E7A18 (HUD_cVehicle): stack const tables + inlined std::string; skipped
- 823E8148 (HUD_cVehicle): needs 823D3868 vec math + 823D2538 gap call w/ stack struct; skipped
- 823E9850/823E91B8 (HUD sret 8-byte struct via vtable, struct unmodelled); 823E8C08/823EA538/823E8470 dtor chains: skipped
- 82407458/82408198 (HUD containers): STL uninitialized copy / element copy ctor; skipped
- 82517CF8/8251C4A0/8251CFA0: ownerless (props base class near cTransVehicleDamageProp not modelled); skipped
- 825171E0 (cProp dtor body): vtable-chain dtor; skipped
- 823434E8 (cCrowdPhysicsManager): VMX; 82164A50: unknown libc callees 82ABD120/82AB5EA8 + todo 82185C30; skipped
- 82295598 (needs todo map-find 82296D88); 8238CB78 (cGameManager-derived ctor w/ vtable setup): skipped
- 823EB3D8/823EF050 (HUD dtor chains): skipped
- 8247B738 (cScalerManager dtor body w/ inlined string ops): skipped
- 8247B5A0 (cScalerManager ctor: stack cParser/cLexer + inlined std::string + message registration): skipped
- 8247C158 (scaler list clear + setscaler console cmd): inlined vector element delete via cMemoryBlock dealloc + std::string _Tidy; blocked
- 8247C3A8 (scaler ini save helper): Printf format strings at 820AF4D0/E4/F8/510 and bool globals 82BAA3B5/A7/A8/AA unnamed/unevidenced; blocked until strings dumped
- 82418F80 (XL_cPreference): inlined std::list::_Insert + std::string; blocked
- 82419FF8 (left/right string select): inlined std::string assign/_Tidy; blocked
- 8242B600 (leaderboard thunk to 824487A8): no owner class evidenced; blocked
- 82445440 (date formatter): inlined std::string ctor/_Tidy; blocked
- 8245F520 (replay HOSTING reader, sret-style return of global): sub-reader locals 82537E00/82537FF8/82537F20/82536E78/82536EF0 untyped; blocked
- 8245F998 (replay CONNECTING reader): same as 8245F520; blocked
- 82461260 (NetworkLog setup): inlined std::string; blocked
- 8247E9A8 (log Report/Warning/Assert/Error dispatch): varargs forwarding on unmodeled logger class (vtable+0x10 enable check); blocked
- 8248D2D8 (Havok hkError message dispatch HK_REPORT/WARNING/ASSERT/ERROR): hkError class not modeled; blocked
- 8224EF40 (audio curve 'x,y' string parser, 7 points, count at +0x38): shared by 9 audio profiles, no owner file evidenced; blocked
- 8225B4F0 (.xwb wave bank open): XACT wavebank class not modeled, helpers 8225DFF8/8225F308 unnamed; blocked
- 8231BC58/8231CDB8/8231D9D8/8231F308 (hint 'Memory.cpp' bogus): CRT std::locale facet code (numpunct/_Locinfo); blocked as STL
- 82341620 (AmbientPedSpawnScript runner): inlined intrusive-list unlink on iterator param, vtable reset; owner unclear; blocked
- 8238EB08 (PROP_RedSlammer/BlueSlammer registration, stores at +0x2C4/+0x2C8): owner class not evidenced, no callers; blocked
- 8239EE98 (occlusion.txt loader): global occlusion array 82C40F30/40 unmodeled (sizeof 0x24 elems); blocked
- 823B8638/823B8718/823B8810/823BADA8/823BBA10 (DDST/RX2/PSKN resource-name parsing, 'level' suffix): no owner file evidenced; blocked
- 82599120 (cRouteData direction between route points): VMX; blocked
- 826A5BE8 (%S%S.dff search over path list): globals 831A4654/58, 82DE4518 unmodeled, no owner; blocked
- 826A6570 (resets path-list 831A4654/58, memset + 826A8FA0): same unmodeled globals as 826A5BE8; blocked
- 82312548 (character action-state exit, cStateMachine2 node at +4/+8/+0xC): state-machine node class unmodeled; blocked
- 82506610/82506700 (.hrep log file open): inlined std::wstring/_Tidy; blocked
- 82400D10 (std::list<node with string>::erase): STL instance; blocked
- 82401280 (std::map<string,..>::lower_bound): STL instance; blocked
- 8240B128 (ctor, vtable 820AACF8, calls cNetRoleObject ctor): class name for vtable 820AACF8 not evidenced; blocked
- 821475C0 (debug overlay 'Critical Characters: %i', caller 821471C0): ownerless debug-overlay file, globals 82DE2366/82D07F8C/82930B48 unnamed; blocked
- 821E8058 (cAIEvent subclass RetDebugString ' Toucher: ', object at +0x4C): subclass/vtable not modeled (not cDamageEvent/cInterestingObjectEvent); blocked
- 821BF8E0/821BFAF0/821C5A58 (route Size= dump): std::basic_ios/ostream inlined; blocked
- 82185C30 (POI ComputeWith attribute handler): unresolved callees 82A1C9F0/8290FF18/821796C8 and unmodeled POI types; blocked
- 821448E8 (debug Spawn menu 'luafile' runner): unmodeled debug menu struct and globals 82DE25A4/82BAAB1C table; blocked
- 829EF498 (Havok stats, 'Points' array of 32-byte elems in children at +0x10/+0x14): owner class not evidenced; blocked. 829AE2F0/829AE538 (sector-stream stats walkers): loop-heavy, deferred
- 82959520/82959600/82960588 (Havok HK_TIMER_BEGIN/END 'TtrcBvShape'/'TthkBvAgent', TLS timer buffer via r13 + TBLr): timer macro inlined, unmodeled; blocked
- 826A9668/826A96E0 (RWS::_SendMsg guard helpers around 831A46B8): ownerless; blocked
- 826AED90: D3D texture header alloc w/ cMemoryBlock fallback + XMemAlloc path; sub_826AE6D0 unmodeled
- 826ACB80: D3D resource release (lwarx/stwcx refcount + cache flush gap_826C4C70); atomics unmodeled
- 826AF1B0: D3D::CDevice command-buffer writer (pushbuf regs); D3D internals unmodeled
- 826A9330: inlined std::vector<1KB elem>::insert (global vector DAT_831A4650); STL instance
- 826ADD50: D3D texture surface-level layout (AlignTextureDimensions/mip tail); D3D internals unmodeled
- 82A000E0/82A001A8: array resize/init helper (vec at +0x28, elems refcounted via 82987B18); no owner evidenced (caller 822CB370)
- 82A054A8..82A38FE0 Kynapse AI property parsers (Speed/Graph/Class params): no owner class/file evidenced; skipped (2026-12-22).
- 82209618 RooftopRace distance sum: VMX (vmsum3fp) vector math; skipped.
- 82209B78 RooftopRace remove racer (inlined list erase + allocator, 404B), 8220BF08 (356B), 8220D8F8 (hash table dtor, owner unknown): skipped
- 822BE400 (0x1E0 stack object 82297E40 helper), 822C8F20 (82DE2590 refcount release), 822B7070 (cCharacterInterface unmodeled): owner not evidenced; skipped
- 82207768 (RooftopRace/RaceMission per-frame marker pulse, unmodeled 822079A0), 82205850 (cRaceMission ctor, many inlined list/allocator inits): skipped
822B6850 cCharacterInterface ctor: needs multi-base vtable modeling (8208A398/534/54C/564/56C) - blocked.
822B7DE0: returns sret RetVal via sub_82484D88, globals 82E508B8/82DE3EE8 unmodeled - blocked.
822B8628: std::string temp via sub_8213BF98/sub_82282AB0 compare, unmodeled string wrapper - blocked.
822B9190: VMX vmulfp128/vaddfp128 physics impulse - blocked.
822024E8 cMissionManager ctor: multi-base vtables + unmodeled globals (82D33600 block) - blocked.
822BAC90/822BAD10/822BAF90: cCharacter base math (VMX / sub_82186A18 unmodeled), no evidenced owner file - blocked.
82258800: voice-bank loader, many unmodeled globals (82BAE458..82BAE47C) - blocked.
82258948: calls AI_AudioPlatform_SetSoundInfo_82259378 with 4 args (this,&holder,2,src) but its existing definition takes 3 - signature needs review first - blocked.
821475C0: Critical Characters debug HUD, caller 821471C0 has no owner file, unmodeled globals - blocked.
821309C0 cActivityManager ctor: multi-base vtables + embedded arrays, unmodeled - blocked.
82160348: cMoveAgent follow update, VMX aligned vector stores + unmodeled floats - blocked.
82146428: AiTargetingScalars OnBeginPlay, lua/string heavy - blocked.
82160028: two-base ctor (cNetRoleObject at +0x70) with FP init and 82D1D5D8 table refs - blocked.
82162200/82162270: pool object create/release pair (cAiObjectPool type 4), owner class unevidenced - blocked.
82166AD0: decision-tree walk, param layout unclear (ctx+0x48 state, tree nodes 0x10 stride) - deferred.
8216A460: stack vtable-object path-callback setup - deferred.
82168B30: dtor with unlink lists + cScriptHost base - deferred.
- 82173EF8, 82176020, 82178CA8, 82179B20: no evidenced owner file (82A1xxxx runtime/base ctor glue; vtables 8207caec/8207cbc0 unnamed); left todo.
- 8217A078: named-object ctor (vtable 8207caec, name copy +4, id +0x104) used by Reachable/SimpleStopCondition static inits; class not modeled/no owner file; left todo.
- 8217A1D0/8217A3F0/8217A610: same named-descriptor ctor family as 8217A078 (Pathfinding query/vertex-type statics); no owner file; left todo.
- 8217D868: Lua ExposeHelper member-call glue; skipped.
- 8217EDE8, 82180170 (and likely 8217F338/821801D8): Lua expose-glue thunks; skipped.
- 82182118, 82184928: Lua glue / reflection-name helper, no owner; skipped.
- 82185790, 82185860, 82179B20 (+82185BA0/82185A80 family, vtables 8207cbc0/8207caf0): unnamed class, no owner file evidenced; left todo.
- 8219E230, 8219E7E8, 8219FEA0 (and small fns 8219BB50-821AC130): no owner file (neighbors live in HandSmall27.cpp, migrate-only); left todo.
- 821BF2C0, 821C9290: multi-base nav node ctors with std::list/_Tree members; skipped.
- 821C6330 (ostream glue), 821CB420 (list/tree dtor), 821C9A18 (child POI binary load; needs 821CA1E0 unmodeled): skipped.
- 0x821D0000-0x821F0000 small fns (821D14A0, 821D6FF0, 821DE5F0, 821D7xxx, 821DExxx): std::vector/list template instantiations over unmodeled nav types; no owner file; skipped.
- 8224F738/8224F7B8 (dB->linear gain helpers using curve 8224F110) and 82248EC0 (vector<bool> test): callers unmodeled, no owner file; skipped.
- 82261E68 (factory via vtable alloc), 82282F48 (Lua glue): no owner; skipped.
- 822A3640: two stack-object temporaries of unknown struct (8213E760/8213EC88); skipped.
- 822A7810: cCharacter dtor body with embedded list-node vtables 8207b734/820e5958 unmodeled; skipped.
- 822A6050, 822BE400 (stack structs unmodeled), 822C5FD0 (singleton attribute-handler deleting dtor, vtable 82075144 class unnamed, clears g 82DE258C): skipped.
- 822C8F20 (refcounted global release), 822D11C0 (loop over unmodeled container), 822D34B8 (skin matrix palette loop): skipped.
- 8231D9D8, 8231BC58 (std::string/locale internals), 823030D8, 82317868: no owner; skipped.
- 822A1C38: loop over 10 effect slots calling unmodeled 825E3F38 and refcount release 822052C8; skipped.
- 822A4868: function-local static cRandGen (atexit guard) float rand; skipped.
- 822A8ED8 (alloc via 82d1aee8 vtable + unmodeled stack structs), 822B08C0 (needs class-descriptor global 83098230 + owner class): skipped.
- 822BB838, 822BE060, 822BE368, 822C34C0: stack structs / multi-base dtors unmodeled; skipped.
- 823909B0: std::uninitialized_copy instantiation for 0x40-byte element; skipped.
- 823FD980: HUD timer callback (virtual slot 8 of +0x28, clear byte +0xC); owner class of 823FD6A8..823FDC48 file not evidenced; extern in HUD_cTimer.cpp is declared void() (mismatched arity)
- 82350A10 (atan2 of virtual-returned vec, unknown consts/owner), 82351AF8 (stack out-param, ownerless 823525D0): unmodeled owner; 82347A80/8234D518: deleting dtors with stack cMemoryBlock temp
- 82352B60 (stack struct), 82353028 (unknown owner, global 8306BC80+vslot 0x500 float compare)
- 82354010 (vslot 0x208/0x204 pair), 82354768 (cGameBase-derived this, RetGameBaseOwner virtual 0x148): owner class not evidenced
- 8235D480 (likely cCWHeavyWeapon range; callee 82360148 undeclared, +0x38 double accumulation): layout unmodeled
- 8238CD30 (cGameManager.cpp assert string; callees 82388D90/82391680 and globals 830710C4/CC, 82E523F0 undeclared)
- 8238D1C8: same as 8238CD30
- 823C1468: D3D-style 829399B0 wrapper (0x3C/0x48/0x4C), owner unevidenced
- 823CE0D0: Lua getter functor (fnptr at +0xC then ExposePushObject), owner class unevidenced
- 823D6920: VMX/float helper 82AB8200 + two virtual slot-1 calls, owner unevidenced
- 824061B0 (660 B, HUD_cTimer.h lines 0x2CE.., 5+ callbacks): deferred, larger variant
- 82404190: wstring temporaries + HUD_cConfig lookups (stack structs)
- 8240B128 (cNetRoleObject-derived ctor, vtbl 820AACF8), 82408198 (copy-ctor tail of 82408218), 82407458/82407E38 (STL/stack cMemoryBlock): ownerless
- 821BA138: cVehicleSensing sensor ctor (824E8FF8 base, vslot 0x64 with stack args), unmodeled
- 821C2608: cNavigationManager multi-base ctor
- 823434E8: VMX plane test (cCrowdPhysicsManager)
- 82348138: damage-morph apply on char (+0x170 of this+4; callees 823A3620/823A0580/823A0430 undeclared, owner class not cDamageMorphManager)
- 824CCA98: cLandVehicle VMX wheel-distance test
- 82599120: cRouteData VMX normalize
- 0x8270-0x8273 small fns: D3D/XDK lib glue and STL fill/copy templates, ownerless
- 82408438: std::vector<int*> operator= (memmove_s, stack cMemoryBlock), STL template
- 82400DF8: fixed-capacity container shrink (0x164-byte HUD elements, 82401FD8 resize) STL-like
- 82539618, 82539730: ownerless r12-relative setters (lib thunk style); 82500BA8, 82503AC8: debug/char-owner class (offset 0x124 base, 0x9d4 member) unmodeled; 825031E8: stack-arg thunk to 82680648 (lib).
- 82516250 (Spawn wrapper, stack struct), 82517CF8 (vslot 0x174 wrapper w/ stack vec), 82518A70 (vslot 0x16c, owner unknown): ownerless, unmodeled class.
- 82518B18: cDynamicBody-derived class (0x2a4 world, 0x638 member) owner not evidenced.
- 82519FB0: this-adjusted (-0x480) vslot 0x45c call, owner unmodeled.
- 8251A430: this-adjusted (-0x484) obstacle-holder thunk, owner unmodeled.
- 8251C4A0: setter + vslot+4 call on unmodeled class.
- 8251CFA0: counter/accumulator update on unmodeled class (0x4a,0x38,0x890).
- 825231B0: shutdown on unmodeled class (0x840 member, vslot 0x474).
- 82525678: secondary-base thunk (-0x840) of same unmodeled 0x890+ class as 825231B0.
- 82529320: same -0x840 secondary-base class thunk.
- 8252A0F8: same -0x840 class thunk.
- 82530198: same counter/accumulator family as 8251CFA0 (unmodeled).
- 821CAB40: std::list push_back wrapper (STL); 8219E230: bool wrapper of 82A271F0, ownerless.
- 8219FEA0: stack-struct copy wrapper (821EB298); 8215CFC0/8215D008: 0x180-byte cNetRoleObject-derived factory+ctor, class name not evidenced.
- 821E7218: vslot+0xc forwarder via +0x38 member, owner unknown.
- 821FA948: Lua glue (lua_tostring callback).
- 82404E18 (HUD_cConfig map<string,T*> find-or-insert): needs std::map/string template instantiations; deferred.
- 824058A8 (wstring range ctor), 82407458 (wstring uninitialized copy): STL string templates.
- 82400AB0: hash-table clear with stack cMemoryBlock temporaries (known blocker).
- 8240D1B8: serializer (vslots 0x24/0x28, writer 82537280) for a cGameControlManager sub-object class (0x3C28/0x43B4 members); class name unevidenced.
- 8240D0B8, 8240D128: written (ControlDeviceState[B]_Init) but functions.csv has no row (gap after 8240D058); cannot register.
- 8240D270: text serializer (825379E0 printf-style) twin of 8240D1B8; same unevidenced class.
- 8240CB30: input-entry value accessor using CRT 82AB5FD0 (no row, name unknown; likely floor/ceil/round).
- 8240B688/8240B720: input device-state update (flags 0x58/0x59, vslots 0x18/0x1c on device), class unevidenced.
- 8240C808: action registration with wstring temporaries/std::map insert (82415D68); STL string blocker.
- 8240CA58: clamped analog accessor, depends on unnamed CRT 82AB5FD0 like 8240CB30.
- 8240C948: same clamp+CRT 82AB5FD0 blocker.
- 8240D7A0: text-reader twin of 8240D6E0 via 82537F20 (scanf-style, stack temps with partial-register stores); deferred.
- 824127E8: deleting dtor w/ stack cMemoryBlock (known blocker).
- 82412AC0 (needs 82412880/8240E880 unmodeled), 82414848 (map<wstring,int> find; STL string), 82415ED8: STL.
- 82416878 (map lower_bound), 82417FE8 (deleting dtor w/ stack cMemoryBlock): STL/known blocker.
- 8242B600, 82424FF8: stack-struct/STL string wrappers.
- 82614ED0 (SaveGame load of 5 bytes at +0xd; class unnamed), 82618070 (string ctor thunk).
- 8231D9D8 (wstring allocate w/ length_error), 82295598 (map<string,..> find): STL.
- 82A271F0: XML node attribute-class check (callee 82A18900 unnamed, 82ABD120 strcmp).
- 82A24608, 82A30DC8, 82A2EC00, 82A29728, 82A31710, 82A106F0 (RawData XML loaders): owner classes unnamed; callee loaders (82A231B0 1064B, 82A303E8) large.
- 82570090/825703D8/82572670/82572D30/825F5508: std::map/set sentinel-node ctors (STL template).
- 8240C368 (1180B binding factory: 12-case switch of ctors incl. 8231BB08/8240B128 base ctors w/ float args); deferred until base ctors modeled.
- 8240DE70 (1040B pad net-sync serialize w/ stack stream temporaries 82537280/825379E0); deferred.
- 82164A50/82185C30 (AI XML attr parsers UsePOI/ComputeWith; unnamed CRT 82AB5EA8/82ABD120 helpers), 821E8058 (cAIEvent debug string w/ std::wstring append): blocked.
- 82188E40: std::ios_base::_Init body (STL).
- 8227FC60: music-track XML <info_*> dispatcher w/ std::wstring temporaries (STL string), parser class (82280940/822812C0/82281320) unmodeled.
- 8247B738, 82419FF8: std::wstring stack temporaries (8213BFF8/8213BF98) - blocked on STL string.
- 8245F998: stack stream temporaries (82537FF8/82537F20/82536E78) - blocked.
- 825171E0: cProp dtor body with unmodeled multi-base vtables (0x48c secondary) - blocked.
- 82418F80: XL_cPreference ctor body, std::list insert + std::wstring - blocked on STL.
- 82461260: std::wstring temporaries (BuildLogfileName) - blocked on STL.
- 82599120: VMX normalize (vmsum3fp/vmulfp) - blocked.
- 82604438: inlined vector erase (memmove_s 82AB62C8) + unmodeled 82136C90/82605AD8 - deferred.
- 82605D90: inlined find+erase on vector at +0xA30 with unmodeled 82608270/82608368 - deferred.
- 82618FC0: std::wstring members (XUIFE ctor) - blocked on STL.
- XUI frontend 8262xxxx-826Axxxx: all use stack cString/cMemoryBlock temporaries + XUI observer thunks (e.g. 82679D28) - blocked as a family.
- 825758F8: TargetMarker-related ctor, unmodeled class (8257B2C0 base) - deferred.
- 82564E10: Lua binding helper with inlined stack ops/settable and unnamed vcalls (slots 4/8 on unmodeled class) - deferred.
- 8256BE60: std::map head alloc + wstring paths (subtitle load) - blocked on STL.
- 82554D48 (ReflectionBHF.dds loader): no evidenced owner file (shared globals 82DE4018/401C, D3D glue) - left todo.
- 825B8F30: float-param extraout (light vcall with 4 vec args) - deferred.
- 826156C0: cSaveGame glue with std::string + singleton chain (>490 B) - deferred.
- 82420528: STL vector erase + COM-like vcalls (XL_cSession) - blocked on STL.
- 82414E50: VMX distance (vmsum3fp) rumble falloff - blocked. 824127E8: deleting dtor with stack cMemoryBlock - blocked.
- 824123E0: stream reads via unnamed 82537F20 with stack temporaries (note: iVar1 += reads reuse locals; loop logic unclear) - deferred.
- 82410978: std::wstring + std::map key lookup (bind key name) - blocked on STL. 82413A90 (1980 B XInputGetKeystroke poll) deferred.
- 82414948: rumble state machine (>600 B, globals 82C436D4/DC, vector at PTR_DAT_82C434C0) - deferred.
- 82415C30: std::map<string> lookup (VK name table) - blocked on STL.
- 82409348, 8240ACD0: font D3D glue (vertex decl locals) / font object method with no evidenced owner - left todo.
- 825F4410: shader define-list string builder (owner of vfx_shaders.spk loader unknown) - left todo.
- 82467AA0, 8245F520: replay/net stream reader temporaries (82537E00/82537FF8/82537F20/82536E78) - blocked.
- 82445440: FILETIME->wstring date format (std::wstring) - blocked.
- 82539268/82539308: asset-handler list lookup ("RX2", head 82DE4FA0) - no evidenced owner file.
- 8250A570: SFXWA007_Rain rain-effect spawn; vslot 0x154 into stack vec, unknown owner/prototype.
- 824C3828: cRigidBodyProfile* event-id scoped helper; owner (caller 824C2978) not evidenced.
- 82506610/82506700 (.hrep helicam record): wstring temporaries (8213BFF8) + cFile::OpenForWrite; blocked on STL.
- 824F7530: AgencyCharacter message handler; stack cMemoryBlock + unmodeled class (this-0x18).
- 82493FF8: TtcRayCast::CastThatRay profiler-scope wrapper; no owner file evidenced (TtcRayCast unmodeled).
- 8248D2D8: HK_REPORT/WARNING/ASSERT/ERROR message handler (game-side hkError subclass); owner file not evidenced.
- 822024E8: cMissionManager ctor (cMissionManager.cpp owner evidenced but class unmodeled: 3 vtables, 0x4C10 pool); needs class header first.
- 82419108: XL_cPreference wstring assign + list insert; STL blocked.
- 8231BC58/8231CDB8/8231D9D8/8231F308 (Memory.cpp): STL allocator/string templates (std::exception::_Raise); no template file modeled.
- 82312548/82312640/82313608: cBaseActionIF state-machine state fns; derived action class not evidenced.
- 82164A50/82185C30: UsePOI/ComputeWith script-param parsing; owner class unevidenced.
- 82188E40: std::ios_base init (locale/new); STL blocked.
- 82612130: 'Idle %s' wstring/cString::Format temporaries; STL blocked.
- 82700000-82900000 small unnamed fns (8270D0B8, 82700630...): COM/D3D/XDK glue, no owner or strings; leave todo.
- 825367C0: cReplay stream functions (82537FF8/82537F20 stack stream temporaries); blocked.
- 821309C0: cActivityManager ctor (752 B, 5 vtables, embedded arrays); needs class header first.
- 82166368: cTraversalCallback VMX vmsum3fp + stack cMemoryBlock; blocked.
- 82146428: AI OnBeginPlay (wstring temporaries + Lua call); STL blocked.
- 82185C30: ComputeWith param parser (UsePOI sibling); unevidenced class. 82146A98: 884 B profiler-id registration in cAiManager (deferred: large, needs string table).
- 82952838: 'Simulate' triple-hkArray ctor (called by cPhysicsUniverse); Havok owner class unevidenced.
- 82295598/82295710: BoxSpin_anim.anm loader; cString temporaries blocked.
- 82294148: flycam toggle (Fly camera activated/deactivated); only a PROVISIONAL console grab-bag file exists, no real owner.
- 8227ECC8/8227F118/8227F318/8227FC60/8227FEF8/82281320: audio music track-list XML parser class (wstring + cMemoryBlock temporaries); needs parser class header.
- 822BAF90: cCharacterMotion heading from vector, VMX normalize (vmsum3fp/rsqrt); blocked on VMX.
- 822995B8: Civilian1 spawn loop (stack arrays, unknown class).
- 823DE1C0/823D9B98: HUD observer ctors with many unmodeled sub-ctors (823D6978/823D6208/823D03C0) and cString temporaries.
- 823EEE40 HUD_cEnforcerRating ctor: needs unmodeled 823EF680/823EF0C8 subobjects + string table 820A65E0..6684; deferred
- 823ECEA0 HUD_cMap ctor: many unmodeled vtables + stack cMemoryBlock; deferred
- 82407458/824058A8 wstring STL internals (uninit-construct/assign range): no owner file
- 823163D0: dtor of vtbl 820A1900 intrusive-list owner (callee 82316B58 todo); owner class not evidenced
- 82316450/82316548/82316628: intrusive-list/pool template internals (vtbl 820A1900/8207B734), no owner file evidenced
- 82148D58 (cDamageEvent ctor): member link at +0x40 (vtbl 8207B734 into source+0x20 list) and 3 vec/stack params need modeling; deferred
- 821448E8: 'Debug Spawn' console-style status message; no owner class evidenced
822D34B8 (stride-0x30 loop calling 829A35D0, unknown callee/owner), 822D9980 (unmodeled)
822D0C18 (5x6 grid teardown with inlined cMemoryBlock free + 8294E7F0, deferred)
822D33E8 (scalar-deleting dtor of unmodeled multi-base cNonGameBase subclass w/ CEventId at +0x41C/+0x424)
822DE870 (VMX vmsum3fp128 length check + 8221A918 call, deferred)
822DDD68 (ctor, vtable 8208AA8C, two identity matrices at +0x20/+0x60; owner class unknown)
822E0758 (float math + 82492B18 vec-arg call, unclear arg types)
822DE918 (matrix copy from vslot 0x150 result, 82217518 call, unknown owner)
822E7AE8 (82298430/822BB838 unnamed callees with unclear float/reg args)
822EA478 (copies 16B vector from vslot 0x150 result +0x30; 822D9F68 args unclear)
822F18A0: owner class unknown (this+0x1120/0x1450/0x145C, owner+0x108 sub-object, vslot 0x50) - not cStateMachine2; no evidenced owner file.
822F99B8: scalar-deleting dtor of a cStateMachine2 subclass (vtbl 8208D488); subclass unmodeled.
822F8750: VMX vsubfp/vmulfp128 vector math with 8213C980 stack matrix temp (0x60..); needs vec types.
- 82314500: scalar-deleting dtor (vtbl 820E5958, cMemoryBlock dealloc); owner class unmodeled
- 82314DF0: scalar-deleting dtor (vtbl 8208D508, base dtor 822ECA20); owner class unmodeled
- 82316B58: ring-buffer return-to-pool (Dtor_8229D9D8(obj+8), array +0x14, idx +0x10, cap +4, free +8); owner class unknown
- 82317448: virtual 0x8()/0x4(obj) on unknown owner class (field +8 check)
- 82317748: calls base 8298B220(this,f1,?) then virtual 0x6C on member +0x50; owner class unknown
- 823177A8: float clamp (+/-Glob_820722DC-0x10/+0 vs 82BA9090) then unresolved bl (libm), arg/return float
- 82317868: 4-float init (g_f820ED650) + base call 829A2868(this); owner class unknown
- 823178D0: same unknown class as 82317748 (base 8298B220 + virtual 0x58 on member +0x50)
- 8231BBD8: reset of stat-block-like object (+0x38 double=820ED4C0, shorts +0x48/+0x4A, bytes +0x50..53, global 82DE25A0 cleared, virtual 0xC); owner class unknown
- 8231CE88: scalar-deleting dtor (vtbls 8208E094/820E5958, free(+0x10)); owner class unknown
- 8231EC20: sprintf_s name formatter w/ 64-bit arg, unresolved callee, calls 8231DBB8; owner unknown
- 8215CFC0: factory new(0x180)+ctor 8215D008 (unnamed); class unknown
- 8219E230: bool wrapper over 82A271F0; owner file unknown
- 82164A50: UsePOI XML attr parser (unresolved string-compare/lookup callees, 8290FF18, 82185C30); owner unknown
- 82180010: std::list<T> node insert (alloc + copy-construct 821804A8, vtbl 8207C0D4); element type unknown
- 8242B600: vector/deque iterator-pair erase wrapper over 824487A8; container type unknown
- 82295598: animcam-object anim lookup by name (map +0x191C, 82296D88); animcam class unnamed
- 822E2F88: VMX scaled-basis matrix + SpawnParticleEffect (vmulfp128/vspltw); 822E3090 likely same
- 822E8D28: VMX distance (vsubfp/vmsum3fp128 + fsqrts) after EnterState8B; not attempted
- 822F2488: EnterState38 of the large cStateMachine2 subclass (+0x146C/+0x116D/+0x410, globals 82DE3F3C/82DE40A8, cHud::PostMessage); subclass unmodeled
- 822F8A40/822F4CD8: large cStateMachine2 subclass Update (+0x12F2, +0x1090, +0x1210 matrix copy via VMX)
822FAE50: allocs via global 82D1AEE8 vtbl 0x10, calls unnamed 82955168/82955EA8; arg types unknown
82306D58: builds 0x130-byte stack struct via 82317E18 (unmodeled ctor, 9 args), then body virtual call; type unknown
822FA4A0: lvx128/stvx VMX vector copy plus raycast setup (unmodeled args)
823074A8: callees 822BB838 (7+ args, float pair, r5/r6 untouched) and 82298430 (float fn of float) have unknown signatures
- 822E2F88: VMX vector math (vmulfp128/vspltw), skipped
- 822E3090: VMX sibling of 822E2F88, skipped
- 822E8D28: VMX (vsubfp/vmsum3fp128), skipped
- 822F4CD8: VMX vector math, skipped
- 822F8750: VMX, skipped
- 822F8A40: VMX, skipped
- 822DE870: VMX, skipped
- 822E5D70: VMX (v127 save), 822E7B48: >500 B w/ VMX callees, deferred
- 822E7138: VMX (vsubfp/vmsum3fp128) nearest-link search, skipped
- 822EA020, 822EA180: VMX dot (vmsum3fp128), skipped
- 822F1080, 822F2BB0: VMX math (lvx/vmsum), skipped.
- 822F9848: Bezier evaluation free function (pow/Bernstein loop), no owner file evidenced.
- 82302F30: bitfield-heavy input-state builder on unmodeled struct (r4), skipped.
- 82303438, 82303798, 82303D28: VMX math, skipped.
- 82304780, 82304950: VMX math, skipped.
- 82305920: VMX math, skipped.
- 823075C8 (VMX), 82306D58 (stack struct built by sub_82317E18, unclear args): left todo
- 82316628: std::vector insert internals (intrusive node copy), no owner: left todo
- 82316FE8: Lua binding member-pointer thunk (lua_touserdata + member ptr in stack), owner unmodeled: left todo
- 822E2F88, 822E8D28, 822E9EC8, 822E7138: VMX math (lvx/vmsum), skipped
- 8225F368: VMX math, skipped
- 8225F598: VMX math, skipped
- 82262D68, 82262E30, 82262F18-ish XAudio lib internals (no owner file evidenced): skipped
- 8225A828: VMX math, skipped
- 82252068: VMX math, skipped
- 822580A0: VMX math, skipped
- 8225F650: VMX math, skipped
- 822621F8, 82262328, 82262E30, 82263028, 82264340: XAudio lib internals (no owner), skipped
- 82249090, 82249100, 82248EC0, 82248F30: std::vector<bool>/vector internals, no owner
- 8217A078/8217AEA0 (+B068 family): StopCondition registrations, no owner file evidenced
- 822D34B8/822CECB8: skeleton/anim remap (no owner file evidenced)
- 82295598 (BoxSpin_anim.anm lookup via 82296D88, owner unknown)
- 822BAC90: VMX
- 822BAEC0: VMX
- 822BB838: VMX
- 822C8F20: release global singleton (Glob_82DE2590), sole caller 8248EF70; no owner class evidenced
- 822C34C0: dtor body (CEventId + cNonGameBase), owner class of DeletingDtor_822C3458 unmodeled
- 822C5FD0: scalar-deleting dtor (vtable 82075144, clears Glob_82DE258C), owner unmodeled
- 822A1C38: cleanup of particle effect at +0x1240 and 10 entries at +0x1110 (stride 0x20); owner class of caller Linear_8229B3E8 unmodeled
- 822A06B0: caller chain 8229A738/82299CE0 owner-less (822A range)
- 8233AD70/8233A3C0/823401D0/82340338/82342DB0: renderer-area (D3D SetStreamSource etc.), no owner file modeled
- 82180010: std::list<AIMemory> node insert template instance; template internals not modeled
- 82188E40: std::basic_ios/ios_base init (libcpMT), needs header-template instance, not a plain function
- 821D7230/821D7438/821D7540/821D76E0: std::uninitialized_fill_n template instances (Memory.h), no owner file for instances
- 821396C0, 8213AD40: vtable-only leaf functions in 8213xxxx, owner class unmodeled (8213AD40 VMX)
- 82144810: scalar-deleting dtor of shared base vtable 820A1B44 (owner unknown)
- 82374EE8 (this-adjust thunk, slot 0x58), 82351AF8/823525D0 (global 82DE2638 manager call): owner unknown
- 821BA138: cVehicleSensing trainer object create (0x2e0, vtable 820B81E0) with float pool 820704AC offsets; class unmodeled. 82166368 VMX. 82418F80/82419108 XL_cPreference: std::list/string template internals
- 823DB4B0: HUD skill-bar image ctor (std::wstring temps, HUD_cObserver.h template); heavy, deferred
- 823B8810: parses 'level<N>' name suffix; sole caller 823BB630 (CSystemCommands resource loader, 992B) unmodeled
- 82297210/8213E0A0/821FDAF0/8244D1B0/8244D8E0: std::list<T>::_Insert/_Buynode template instances ('list<T> too long')
- 8242B600: leaderboard container iterator helper (template), owner unmodeled
- 82417FE8: scalar-deleting dtor (vtable 820E5958), owner unmodeled; 82416878 owner unknown
- 8247B858: message handler (type global 8307100C) looping 22 entries at +0xC array; owner class unmodeled
- 8247DD38/8247EAA8: message handlers in 8247xxxx (entity lookup via 8213BD00, virtual 0x1D4 on +0x10 secondary base); owner unmodeled
- 821BA280/821BA3D0: cVehicleSensing weak-handle (intrusive list at +0xCC, vtable 8207B734) assign then CreateTrainer_821BA138; inlined handle template not modeled
- 8219E230 (bool wrapper of 82A271F0), 8219FEA0 (map insert wrapper): ownerless stubs
- 8219E7E8/821AAAD0: callers live in HandSmall27/unknown; no owner
- 826A8940: startup.cpp file preload (cFile::Open+GetFileSizeEx+AllocatePhysical+ReadFile, stack alloc-descriptor struct unmodeled); no startup.cpp owner file
- 826212C0: XUIFE object ctor (vtable 820E6DB8, inline std::map head node, wstring arg 'game:/'); class unidentified
- 82621560: sibling of 826212C0 (path-prefix 'game:/' compare/assign); class between cIO (8261F4F8) and cMemoryIO (82621860), no file evidenced
- 82506610/82506700: helicam record/playback file open (.hrep, LogFiles\, globals 82DE3F49/82C62B20); owner heli-cam recorder module not evidenced
- 82567210/82567280/8256A590: save-stream Serialize slot bodies (cSaveStream::Write_Direct), vtable owner not determined
- 8256B420/8256B540: dtor body / this-adjust thunk of class owning DeletingDtor_8256B3B8; owner unmodeled
- 82519078: cProp impulse application (VMX vmulfp128 scale)
- 82519140: cProp impulse variant (VMX vmulfp128)
- 82519FB0: cProp secondary-base (this=+0x480) method, needs unmodeled sub-object class + globals 82C3E430/83198300
- 8251A330: cProp secondary-base (this=+0x484) AABB size check, unmodeled sub-object
- 8251A430: cProp obstacle-holder secondary-base (this=+0x484) Activate wrapper; needs cAiObstacleHolder model in cProp
- 8251A930: cProp stop-effect slot; needs VFX::cParticleEffectInstance scalar deleting dtor + 82205280
- 8251A9D0: cProp matrix transform w/ physics virtual 0xC branch; long, unmodeled matrix helper
- 8251ADE8: cProp VMX
- 8251B0F8: cProp VMX
- 8251C4A0/8251C4E8: owner unknown (this+0x19C target, this+4 subobject); not cProp
- 82510988 (+8251xxxx 82510000-82516000): cPopulationManager multi-vtable class unmodeled (dtor/ctor family)
- 82523AA8: constraint ctor VMX copy
- 82523CF8: constraint-data clone via Havok allocator 82D1AEE8, owner unknown (calls VMX ctor 82523AA8)
- 82525090/82525130: cPrismaticProp VMX
- 82525420: handler on cPrismaticProp +0x840 subobject, owner unknown
- 82527720: cSpinningProp +0x840 subobject handler (owner class unmodeled, same family as 82525420)
- 825277B0: same +0x840 handler family as 82527720
- 82529320: +0x840 handler family
- 82529B98: cAiObstacleHolder secondary-base Register wrapper (this=+0x8D0)
- 824015A0: std::vector<0x1C-byte>::_Buy template instance
- 824058A8: std::wstring range ctor template
- 82446780: std::vector<RangeRecord> erase-tail template (used by Live::cFriendList)
- 82446D70: std::vector<8B>::erase tail template
- 82457EC0: wstring format helper template
- 82295598: owner of map member +0x191C unknown; std::map find via 82296D88
- 82164A50: UsePOI xml attribute handler; unresolved callee names (bl blank), owner unknown
- 821E8058: cAIEvent subclass RetDebugString (' Toucher: '), event class unidentified (likely cProximityEvent/touch event; no vtable evidence)
- 823434E8: cCrowdPhysicsManager VMX
- 82341620: weak-handle intrusive list template (event handler running AmbientPedSpawnScript)
- 8231D9D8 (+8231BC58/8231CDB8/8231F308 Memory.cpp): std::allocator<T>::allocate template instances (_Raise on overflow)
- 8252A070: +0x840 listener family (r4-0x840 = owning prop; listener class unmodeled)
- 82581CA8: array-of-6 (12B) element dtor helper for Dtor_82581BF0; owner unknown
- 82582B58: std::list<T>[6] member init (cTriggerManager), list template
- 82581530/825815B0: weak-handle container swap templates
- 825102B8: VMX
- 82510EE8: VMX
- 82510D80: cPopulationManager player-relative density query; many unmodeled globals (82DE27E4/27F4/44F8, 826A4E70)
- 825116A8: dtor (vtbl 820BCF48) with 64 weak-handle unlink array; slot manager owner unmodeled
- 82511B50: slot position test; needs 82510030 and unmodeled slot structs
- 82513230: density calc w/ 82AB5EC8 float helper (CRT), param types ambiguous
- 82513CA8: fsel bounding-box on 820EDD48..68 doubles + global 830A5B68 (+4 vector at +0x1C) of unmodeled type; 8250FCE0 box test
- 82512930/82512710: spawn-group pick (rand%10, min/max byte clamp, 82516390 takes unmodeled stack arg struct at 0x50..0x64); needs sub-struct layout of 82516390 args
- 82511E98: 1252 B zone/spawn-count scoring with std::vector iteration (8213BD68 returns vector holder), float tables in 830A5B68; deferred
- 822D34B8: skeleton matrix remap (0x30 matrices indexed by short, 829A35D0 compose); owner class (animation) unmodeled
- 822DDD68: ctor (vtable 8208AA8C, two identity 4x4 at +0x20/+0x60) owner class unnamed
- 822DE778: VMX vec3*matrix transform (cBaseActionIF region)
- 822DE870: VMX vmsum3fp128 length check
- 822D33E8: dtor with std::string::_Tidy / CEventId (std::string blocker)
- 82298218/822982C8/82298380/82298430/822986A0: body-object (+0x929/+0x934) methods, owner class unidentified; 82297778/822969E8/82297B80 VMX
- 82314500: scalar-deleting dtor (vtbl 820E5958), unknown class
- 82314DF0: scalar-deleting dtor (vtbl 8208D508), unknown class
- 823163D0/82316548/82316B58: container (vtbl 820A1900) list-clear helpers, no owner evidenced (caller 822994E0 todo)
- 8231BBD8/8231CE88/8231D500: no owner class evidenced (823xxxxx unmodeled sub-module)
- 82248EC0/82248F30/82249090/82249100/82249728: std::vector instances (caller 82222F90)
- 82245DA8: anim-state method (pAnim+0x3C/0x29, Play82219C80); owner class unevidenced
- 82201698: this-adjust (-0x1c) thunk to vslot 0x40 + 82200680; owner unknown
- 82204338: Update-like method (calls 82201B20, +0xD4/D8/90/94), unmodeled owner
- 822057E8: releases refcounted VFX instance at this+0x1624 (road checkpoint SFX owner unmodeled); 8220D8F8: cPoolBase dtor
- 82282F48 (+82282D48/82282DD0/82283208 likely): lua functor thunks; only home is grab-bag ScriptGlue.cpp
- 82264340: vocal-manager wrapper (vec3 by value) -> 8227C3F0 (todo, unmodeled); 82261E68/822725A8 no owner
- 82295598: std::string temp + 82296D88 (BoxSpin anim), string template blocker
- 82516250: builds 0x1C-byte cSpawner on stack + GOM Spawn (cSpawner unmodeled)
- 8251E370: LOD clump select helper (caller owner unknown)
- 8242B600: container iterator helper (leaderboard write queue), std template instance
- 824A3940 (Havok vehicle), 824B97F8 (scalar dtor), 824B7898/824BB088 (no owner): 824Axxxx-824Bxxxx range unmodeled Havok
- 824BE130/824BE478/824B7898: Havok world/island internals, no owner
- 82612130/8260BC58: std::basic_string temporaries (frontend automation log), string-template blocker
- 82741B88: Newran RNG, throws std::logic_error w/ std::string (EH + string blocker)
- 82137A40: list/set find-and-erase by pointer (+0x20 base adj), std template instance
- 821AC008: cGenericVehicleAgent scalar-deleting dtor (member at +0x108 vtbl 8207B734)
- 821AC188: cGenericVehicleAgent reset w/ inlined weak-handle (cLinkedListItem temp) re-link; defer
- 821B25B0/821B2698: vehicle-agent substate helper (+0xF0 member, 821BC1E0), owner ambiguous (cDriveToAgent vs cTrafficDrivingAgent)
- 821AA620: inlined weak-handle relink (stack handle 8207B734 + list at +0x74) and operator_new; not modelled
- 821AC558: VMX math
- 821AE410: 5924 B, VMX; 821AB040/821AAD20: VMX
- 821AFB38: 21-case jump table + inlined weak-handle relink
- 821B3CD0: string temporary + unmodeled simulation-state iterator
- 822D34B8: pose/bone-remap helper, owner unevidenced
- 822D36F0: character data release helper, owner class unevidenced
- 825134A0: 780 B, GOM iterator + fsel/clamp math over many unmodeled globals
- 82511E98: 1252 B GOM iterator family (see 825134A0)
- 82141F48: Lua functor thunk; 82140D80/8213F1A8/82141268 VMX
- 821C2608: std::list::_Insert
- 821C3668: std::string temporaries with inlined _Tidy (cNavigationManager name lookup)
- 821B6970: ctor of unnamed class with two std::list sentinels (owner unevidenced)
- 821B7FE8: VMX + std::list::_Insert
- 82191750: 8215C6F8 called with 6-arg shape (conflicts with the 5-arg decl in AIUtil); arity unclear
- 821962E0: brain-state transition chain walk, owner unevidenced
- 821970B0: agent Reset override (caller 8219F2F0 thunk), concrete class unevidenced
- 82195E28: FixedVector inline layouts (+0xF0/+0x110 lists) plus path-object stack copy
- 82196A90: agent ctor vtable 8207DED8, class name unevidenced
- 82180170/821801D8 and the 8218xxxx run: Lua stack-push functor thunks (ScriptGlue only)
- 821309C0: cActivityManager ctor; cNonGameBase ctor/operator_new arities and inline list/array inits not evidenced
- 8213EEA8/82165C98: tiny vtable-only wrappers, no owner evidence
- 823909B0/821DE5F0: std::vector / container internals
- 8219EB90: agent factory (vtable 8207E5A4, 0x14 B), class unevidenced
- 822F99B8, 82347A80: scalar-deleting dtors (vtable 8208D488 etc.), owner unevidenced
- 82350A10 (heading via vslot 0x2c4+atan2), 82354768 (notify GameBaseOwner vslot 0x148): owner unevidenced
- 8235D480, 8238F510, 824810A0, 82486800, 824C0358: small unnamed wrappers, owner unevidenced
- 826034A0: scalar-deleting dtor (cVector member), owner unevidenced
- 82605F08: cWorldManager+0xA00 container visitor with stack functor (82605EE0/82603518), unmodeled
- 82603708, 82603820: weak-handle relink inlines (known blocker), owner unevidenced
- 82604438, 826059B8: cWorldManager vector erase/functor templates (memmove_s, 82136C90), unmodeled
- 82607D10: object+0x1B4 flag setter (830B6F58 mgr), owner unevidenced
- 82711220: RWS class-factory create (GetClassMap map find + strcmp cStaticEnvironment), std::map inline unmodeled; 0x8270-0x8280 range is mostly Memory.h/STL template instances
- 829AE2F0: Havok sector-walk statistics helper called by hkBvTreeAgent_CalcContentStatistics, owner type unmodeled
- 82A24608 / RawData family (82A0E8E8, 82A106F0, 82A2EC00, 82A30DC8, 82A6F050): XML-node child lookup 82A18768 + 82A231B0 loaders, owner lib unevidenced
- 8242B600 (deque iterator range ctor), 82295598 (std::string BoxSpin_anim temp): STL template, blocked
- 82164A50: XML attribute parse (UsePOI) with unresolved string stubs, owner unevidenced
- 823F0218: HUD_cEnforcerRating colour-flash lerp, VMX vector lerp (608 B)
- 823F0A00: HUD_cEnforcerRating scalar-deleting dtor
- 823EF050: HUD element scalar-deleting dtor
- 823D6920: HUD element update with unresolved (nameless) call at +0x18
- 823D7960: std::map find/contains template (82296D88/823FFFC0)
- 823D6480: HUD timer wrap/step with nameless math calls (fmod/floor) at 64A8/64F8
- 823D3038, 823D3460, 823D2B58: cImage-family ctors (vtbl 820A7DC4), exact owner (cImage/cMask) unevidenced
- 8247B738: cScalerManager dtor saving PerformanceScaler.ini (CEventId dtor, string concat, EH)
- 8247C158: cScalerManager reset + setscaler command registration (inline vector clear/memmove_s)
- 82418F80: XL_cPreference list insert + strings, template-heavy
- 82445440: FILETIME -> wcsftime date string (%d/%m/%y), only caller 82445188 (save/storage info), owner unevidenced
- 824CCA98: cLandVehicle wheel-position distance check, VMX (vmsum3fp128)
- 82419FF8: left/right UI choice (XL singleton 821FA3D8 +0x430), owner unevidenced (callers SL_8241A6C0, 82632770)
- 82464398: cNetBaseManager CreateNewProxy needs inlined HandlerMap::find (map type private to StaticHandlerRegistrations.cpp); not modeled
- 82506610/82506700: .hrep log open uses std::wstring temporaries + cString::Printf; owner class unevidenced
- 825171E0: cProp multi-base dtor body (vtable resets, 8 bases); cProp class layout unmodeled
- 825367C0: cReplayParser Release-token reader; replay stream class (82537FF8/82537F20) unmodeled
- 82539268/82539308: asset-type list walk for RX2 (list head 82DE4FA0); owner asset-loader class unevidenced
- 823DB4B0: HUD skill-bar observer ctor with wstring temporaries + operator_new (EH); observer class unmodeled
- 82404190: HUD timer-from-config (speed/deadline); needs 823CF038/823D79F8 externs + 3 wstring temporaries with EH, 8 args; not modeled in HUD_cTimer.cpp
- 82400050: std::vector<28-byte T>::push_back grow path (82401320/824014B0); element type unevidenced
- 82400858: std::map<wstring,...> lower_bound/find inlined (HUD file cache); map type unmodeled
- 824009C0: inline-buffer vector<24B> (cap 4) normalise/erase used by HUD_cDynamicImage; container type unmodeled
- 82400AB0: cMemoryBlock dealloc pattern; owner unevidenced
- 82400D10: wstring-element container dtor w/ cMemoryBlock dealloc; unmodeled
- 82401280: std::map<wstring> lower_bound inlined; unmodeled
- 82419108/82418F80: XL_cPreference list insert + wstring assign; XL_cPreference class unmodeled
- 82419098: iostream-derived virtual-base init (vbase ptr +0xC, vslot 0 then slot 1 + flag +0x70); stream class unmodeled
- 82418B00: XL_cPreference wstring/array element dtor-like (12 callers); unmodeled
- 82418C10: adjusted dtor of XL preference class (multi-base, vbase iostream, inlined list walk); unmodeled
- 82417FE8: cMemoryBlock dealloc pattern; owner unevidenced
- 82416878: std::map<wstring,..> lower_bound over global map 83083ADC (node key +0xC, isnil +0x2D); map unmodeled
- 82415ED8: std::map find inlined (input action map); unmodeled
- 82414E50: VMX (lvx128/vmsum3fp128) explosion distance-attenuation; blocked
- 82415C30: input-map wstring assign + map insert; unmodeled
- 8243A028: scope-guard dtor erasing node from Live singleton RefList (8 callers); guard class unevidenced
- 82439F90: same Live RefList guard family as 8243A028 (ctor side); unevidenced owner
- 82433A90: cScriptHost holder dtor w/ cMemoryBlock dealloc; unevidenced owner
- 82434358: Live singleton ctor (0x28 bytes, cUpdate base +4, map sentinel +8); class name unevidenced
- 82435620: XL_cUserData wstring-array helper; XL_cUserData.cpp owner not modeled (82434FB0 1648B)
- 82436C08: Live singleton + std::vector ops; owner unevidenced
- 8243A230: Live cUpdate-derived dtor (RefList_Destroy + cUpdateManager::Remove + cMemoryBlock); class name unevidenced
- 82457EC0: wstring substitution helper (82282FA8/8245BA38) used by XL string formatting; unmodeled
- 82458498: Live container helper called only by 82450568 (STL range 82450000+); unmodeled
- 82450000-8245A000 range: Live container template instances (map/set/deque/list over Memory.h allocators); blocked until STL templates modeled
- 82480128: vslot 0x51c gate + flag +0x7DE; class unevidenced (no named callers)
- 82480368/82480208/82480268/824803D0: pool-deleting dtor bodies (82480xxx); owner classes unevidenced
- 82481100: Havok timer-stream record (HK_TIMER log, 82492118); Havok internals unmodeled
- 824818D0: profiling-counter accumulate (+0x38 double, +0x4A count) after 82395940; owner (caller 82484E10) unevidenced
- 82481BB8/82481C60: 0xE4-byte struct copy-assign (lvx128 first 16B) used by 10 InitFromPrototype fns; struct type unevidenced
- 82481E28: cDynamicBody base-class method (flag +0xBB bit0, owner +0xA0); base of cDynamicBody unmodeled
- 82481EA0: cDynamicBody-base sibling of 82481E28; same blocker
- 82483838: cDynamicBody-base range (82480000-82490000) fn calling 8224AE08; base unmodeled
- 824A0000-824C0000: Havok hkVehicle/hkpVehicle internals; no Havok class model
- 824C47A8: vehicle method (vslot 0x1EC, 'BODY' lookup, +0x1970 member); class unevidenced, no named callers
- 824E1F08/824DD5E0: hkVehicle-side wrapper (+0x146C ptr); class unevidenced
- 824E43C8: Havok vehicle range helper; unmodeled
- 824E4670: cMemoryBlock dealloc pattern; unevidenced owner
- 824E4AD8: cMemoryBlock dealloc pattern
- 824E4B60: cMemoryBlock dealloc pattern
- 824E4D10 (848B), 824E5180: cEnvColLoader.cpp has no model (RW stream reads, 8254A6F8/8247EE90/824F0B18 unnamed); deferred
- 825031E8/82680648: wrapper over unnamed 82680648 (cStaticEnvironment attr helper); owner unevidenced
- 82504098: secondary-base thunk-style method (this-0x990 body vslots 0x4C4/0x4C0) calling 82543700; class unevidenced
- 82504C18: cNonGameBase-derived deleting dtor w/ cMemoryBlock; owner unevidenced
- 825053A8: cNonGameBase Init override with VMX lvx128/stvx matrix init; blocked
- 82500BA8/82500C10: debug position HUD helpers (82500E20 4488B); owner unevidenced
- 825204D8/825236B8: Lua functor registrations (RotToMax/SlideToMax...) with std::list::_Insert; blocked
- 82523AA8/82523CF8: Havok constraint-data ctor w/ VMX copy; blocked
- 82543700/825437E0: 5-entry save record load/save (+0x155 byte; per i: byte +0xC+i, +0x11+i in 1..5, dwords +0x1C+4i, +0x30+4i); owner class unevidenced (callers 82504098/82504128 vslots 0x4C4)
- 825439D8/82543BB0: same save-record family; unevidenced
- 82543460: saves 5 bytes at this+8 via cSaveStream::Write_Direct; owner unevidenced
- 82540DE8/82540990: wstring assign helper in Memory.h container; unevidenced
- 82540328, 82540270: wstring container helpers; unevidenced
- 82565B88 (844B): cTimeOfDay::Init/ctor-like (multi-base vtable stores, map sentinel at +0x80, 'Multiple cTimeOfDay objects' assert); deferred, needs cTimeOfDay layout model
- 82567210/82567280: save-stream writers (vtable-only, 82567xxx between cTimeOfDay and cScriptHost holders); class unevidenced
- 82581CA8: array dtor loop (6 x 0xC elems via 8267EB38) for owner of Dtor_82581BF0's neighbours; owner unevidenced (DtorBodies is grab-bag)
- 82582B58/825829D0: allocator-based container; unevidenced
- 82581530/825815B0: unevidenced helper pair (825744E0/82574550)
- 825A7638: lazy fullscreen-quad vertex declaration (cache 82DE416C; elems POSITION T=1A23A6 +0, TEXCOORD0 T=2C23A5 +0x10); owner cOutlines vs cBloom unevidenced (neighbour 825A76E0 cOutlines.cpp)
- 825CD888: cMemoryBlock dealloc pattern (cWater release); 825CD150/825CDC28/825CDAA8 cWater unmodeled fields, deferred
- 825CDC28: VMX box-corner min/max (lvx128/vminfp)
- 825C22C0,825C3828: VMX/cMemoryBlock (cShadows matrix build)
- 825F6358..825F7E70 small family (offset-align + sub-call layout helpers, e.g. 825F6E70): no owner module evidenced, callees 825F4E88/825F4E28 unnamed
- 825D81A8: frame-message handler on +0x18 sub-object (ring queue at +0x15C), owner class unevidenced
- 825FFDF8: Lua functor-call template (Lua functor registrations family)
- 82741B88/82741CB8 (Newran RNG, 8273xxxx-8274xxxx): library unmodeled, EH throw of std::logic_error
- 82952838: Havok ctor (3 hkArrays + name 'Simulate' at +0x24, called from cPhysicsUniverse 8248E8A8); class name unevidenced
- 82614ED0: save-record Read x5 bytes at +0xD, no caller/owner evidenced
- 826626B8,8261BAE8,82618070,82618510: small XUI handlers, owner unevidenced
- 8266C2B0: state==3 -> 8266BB40 (default.xex relaunch) returns bool, owner unevidenced
- 826A0000-82740000 D3D/XDK lib code (e.g. 826B9688 DrawVerticesUP): linked from d3d9.lib, not our source; leave todo
- 823CE0D0: Lua functor call + ExposePushObject (functor family)
- 82164A50 (UsePOI): calls with unresolved names (blank), skipped
- 8218A798: frame-counter accumulate on singleton Get_821903C0 (class unevidenced); 82162578 bool wrapper unowned
- 821E7218,821FA948,82201760,8219FEA0: thunks/Lua functor/list insert, owner unevidenced
- 821396C0: frame-msg handler -> 82139700, owner unevidenced
- 8213AD40/8213AD90: VMX vector length
- 82165458/82164A50: ComputeWith (82185C30) wrappers, class unmodeled
- 8215CFC0/8215D008: factory + ctor of an unnamed cNetRoleObject-derived class (size 0x180), name unevidenced
- 823434E8: VMX plane test (cCrowdPhysicsManager)
- 82348138: vehicle damage morph apply (callees 823A3620/823A0580/823A0430 unnamed, 3 float consts, owner class unevidenced); 82166368/821C2608 cMemoryBlock/list
- 82334C98: crowdCacheRTW init, 3 unnamed callees, class unmodeled
- 8229EC68: cCharacter init step (sret result, 5 unnamed callees, AddListener x3 pattern); deferred >3 unknown callees
- 823BD270: RWCommandBuffer load (uncompress + cMemoryBlock), 736 B
- 822B6E60: cCharacterInterface listener relink (2 intrusive-list temps, then Unknown822B6B30+SetTeamSide); takes (this, r4 pass-through) but 3 matched callers declare 1 arg, so wiring it would regress them; layout +0x118/+0x1410 listeners unmodeled
- 823B8638/823B8718/823B8810: resource-name parse helpers (level/dif/norm, .dds suffixes) for 823BB630 (CSystemCommands handler); owner file unevidenced
- 821E8058: cAIEvent debug string (wstring append + EH)
- 8238CB78: game-class ctor (vtbl 820A0600, registers 830710C4 + iMsgPlayerDied); class unevidenced (not cJammerGame/cRollIt, which inline it)
- 823FB248: XL_cGamerTile singleton create (Live singleton family)
- 823DE598: HUD timer-init wrapper; owner class (HUD_cPrompt-adjacent) unevidenced, signature mismatch with HUDTimerInit_82405C10
- 823DF300/823DF3E8/823E1600: HUD texture loaders (box/boxglows/PercentageBox.png) use std::wstring+EH temp, same as HUD_LoadScanStripTexture; blocked on wstring model
- 82294148: fly-camera toggle (console cmd helper, 6 unnamed callees 82284xxx/8228xxxx camera module); owner file unevidenced
- 823FC580: HUD_cEnforcerRating-area ctor (0x18F-element array ctor 823FB7E0, unresolved call at C684, inline-new functor); class layout unmodeled
- 82341620: AmbientPedSpawnScript message handler w/ inlined intrusive-list node unlink; owner (caller 82340C58 unmodeled) unevidenced
- 82166368: cTraversalCallback init; cMemoryBlock stack temp + VMX vmsum3fp128 distance
- 8238EB08: slammer-prop registration (this+0x2C4/0x2C8; stricmp-style inline compare against 830A771C); owner class unevidenced (no Slammer in src)
- 82345688: crowd system init (7 unnamed callees, 2 console cmd registrations, inline handle-struct reset); crowd module unmodeled
- 821546F8: cCharacter died handler (+0xA08 intrusive list splice with stack temp node, cDiedEvent post); inlined list splice unmodeled
- 8227CAF0: audio voice-slot per-frame update (82D75094 table, 0x70-stride slots); audio voice module unmodeled, owner unevidenced
- 8227FC60/82281320: audio music XML parser (wstring temps + EH, unnamed 82280940/822812C0); blocked
- 82258800: VoiceSounds.apk loader (cString temp + EH, unnamed callee); blocked
- 82395CD0: RWS attribute-cursor search for rwID_CLUMP in CSystemCommands (cursor/iterator temps, unnamed 821EBAB8/82712760); blocked
- 82295598: BoxSpin_anim.anm lookup (cString temp + map find 82296D88 at this+0x191c); owner anim-manager class unevidenced
- 82164A50: attribute parse handler (UsePOI) with 3 unresolved callees + 8290FF18 + 82185C30; owner unevidenced
- 825E5C40/825F6E70: scalar-deleting dtor w/ cMemoryBlock pattern; serialize helpers w/ unnamed callees
- 825FEEE0: SetStreamSource w/ vertex-buffer stride div/mod (g 82D9D8F0 struct); owner unevidenced (825F family)
- 825E4DE0: render-target resolve/restore (826BE578 = D3DDevice_Resolve-like, +0x308/+0x30C surfaces); owner (caller 825E12F8) unevidenced
- 825F5508: std::set/map<> ctor (_Buynode head node, allocator at this+1); instantiation unevidenced (static-init callers 82B3FF98/82B40E50/82B40F00)
- 825F99A8: std::map<wstring,V>::lower_bound (7 callers incl. 82415ED8, RetEffectId); needs a real _Tree<wstring> instantiation + owner
- 821CAB70: list loop posting AI event 0x77 (cAIEvent subclass w/ inlined cSmallBlockAllocator pool alloc); owner (caller 821CEC78) unevidenced
- 82144BA0: debug script lister (inlined vector<char[256]> clear/erase + push_back 82174970, FindFirstFile loop); vector instantiation unmodeled
- 82614ED0 (loads 5 bytes at this+0xD from cLoadStream), 8261BAE8/8261BB28 (adjustor thunks via vtable +0x40): vtable-only, owner unevidenced
- 829FDF94..829FF234 (40 B each) and 82745F68/827472DC: compiler EH unwind funclets / CRT stubs; not source-expressible
- 82A1D000/82A1D040/82A1EA10: tiny AI-node base-class virtuals (vslot6 bool wrappers); cAiNode base class unmodeled, owner file unevidenced
- 82A1EA10: 'if (a->b->+0x18 != a) sub_82A11980(a); return 1' on animation-state object (callers 82A05128.. 82A088F0 walk/run/crouch); class unmodeled
- 8295 range (829580A0..82958D68): Havok shape/cvx classes unmodeled; secondary-base adjustor thunks
- 823FD980: HUD timer callback (this+0x28 vslot2, clear +0xC); used by HUDTimerInit_824044F8 but owning HUD class (823FC580 family?) unevidenced
- 823E9850: HUD getter (outs x,z of vslot3 vec from obj+0x20 of arg->+8); no callers, owner unevidenced
- 823E6CD0: HUD class (>0x1014 B, timer at +0x1010, helper 823E6AB8) owner unevidenced; no HUD_c* file covers 823E6xxx
- 823EF050: HUD scalar deleting dtor (vtbl 820A7B4C, vector at +0x18, members +0x28 element-base/+0x40/+0x54); owner class unevidenced (DeletingDestructors.cpp is migrate-only)
- 823E4700: HUD scalar deleting dtor (Linear_823D57E0 + cVector dtor); owner unevidenced
- 823D3038: HUD element ctor (vtbl 820A7DC4, base 823D2B58, floats +0xEC..0x104; used by 823F30E0 HealthBar); owner class unevidenced
- 823E7D98: HUD element dtor w/ cVector dtor + DtorBodyVT7BD8 inline, owner class unevidenced
- 823E8470: HUD dtor w/ cVector dtor + cMemoryBlock, owner unevidenced
- 823FFCB0: singleton dtor body (clears 82DE290C), callees 827101E0/8270E458 unnamed, owner unevidenced
- 823DD5E0: dtor w/ cMemoryBlock + unnamed 82400AB0, owner unevidenced
- 823E3550: HUD component init (timer 824060A8, callbacks 823E3680/3688), no callers/owner evidenced; float consts from 82070DD0 unknown
- 823E1578: HUD dtor w/ cVector dtor + cMemoryBlock, owner unevidenced
- 823E8C08: HUD dtor w/ cVector dtor + cMemoryBlock, owner unevidenced
- 823FA9E0: sort(8213A900, cmp 827B76E8)+assign positions on 0x6490 array; owner unevidenced (callers 823FAAE0/823FAC28 todo)
- 822E-8231 action state-handler range (290 fns, were AI_cStateMachine2_* / sub_ in cBaseActionIF.cpp, list in work/cba_dropped.txt): owner cAction*IF classes (source_paths.txt lines 693-747) not evidenced per function (no class strings in retail; Burn method lists only); reverted to todo. Needs per-class vtable/ctor evidence before rewriting into cAction<Name>IF.cpp-style owner files.
- 823D18C8 (HUD shader constant upload, inlined D3DDevice_SetVertexShaderConstantF + unnamed callees 1974/1988): needs XDK D3D inline signatures; skipped.
- 823D7960 (HUD map contains(): std::_Tree find 82296D88 / 823FFFC0 iterator temporaries): STL-blocked.
- 82201698 (mission-area thunk, this-0x1c secondary base, vcall slot 0x10 then 82200680): owner class not evidenced.
- 82200198/82200458 (cBaseMission player-proximity compress check): depends on 82200370 (VMX lvx128, player list 82DE23C0); VMX-blocked.
- 823D2B58/823D3038 (HUD element base ctor vtbl 820A7D94 + derived ctor 820A7DC4, +0x64 = HUD_cDynamicImage instance): class name not evidenced.
- 82312548 (state-machine state, this+4 state ptr, +0x10 character): owner is a cStateMachine2 state class, not cBaseActionIF; not evidenced.
- 82419108 (cPreference write-queue: vbase vcall fills XUSER_PROFILE_SETTING at sp+0xA0, 0x50-byte copy, push_back): cPreference virtual-base layout not modeled.
- 82173EF8/82173CC8 (+821751B0): Fun_Runtime container dtor/clear; owner file not evidenced (caller 8214ACE8 also todo)
- 823DB4B0/823DB628/823DCFD8 (+823DC188/823DC678/823DC908): HUD skill/health strip observer ctor+dtors; many unmodeled helper bases (823D2488, 823D6C10/6398, 8213BF98, 823FBAB0), deferred
- 82417FE8 (+82418068), 82414BC8 (cTactileFeedBackManager.cpp loader; cParser/lexer unmodeled), 82414848: owner unevidenced or deps unmodeled
- 82252068 (VMX lvx128 listener update), 822580A0 (audio debug queue; globals 82DE2458/82E437F0 unmodeled, owner unevidenced)
- 82250DE0, 822574F0 (audio shutdown; 82256FE0/8225D650/82257D50/82A496B0 unmodeled): deferred
- 82326038 (state reset, vtable-only, class not evidenced), 8225A828/8225F368 (VMX), 82325EC8 (lwarx atomic inc), 823DDAE0/823DD5E0 (HUD base deleting dtors; owner unknown)
- 82260598/82261E68/82262328 (audio DSP effect ctor + class-factory CreateInstance; vtbls 82085720/82085740; class not evidenced)
82275828 (152B ambient-sound start helper, writes this+0x368): owner class not evidenced; 82273098 (272B name lookup over list DAT_82de4fa0): owner not evidenced
8227D8D0 (152B, same ambient-sound start pattern, this+0xD4): owner not evidenced
8227FC60/8227F118/8227F318/8227FEF8/8227ECC8 (audio music-track XML parser): parser class + wstring helpers unmodelled, owner file not evidenced
8229EC68 (412B cCharacter init tail): needs unmodelled cCharacter layout (+0x1070/+0x1430/+0x2000 fields), 822B7DE0/822D36F0 unmodelled
822BAF90 (328B cCharacterMotion heading set): VMX (vmsum3fp128/rsqrte) + unmodelled layout
822B6E60 (524B cCharacterInterface SetCharacter): inlined intrusive weak-ref list idiom (vtbl 820E5958) with unmodelled layout
823434E8 (280B cCrowdPhysicsManager): VMX plane test + singleton create; not representable
8231D9D8/8231BC58/8231CDB8/8231F308 (Memory.cpp hits): STL basic_string/vector allocate instantiations, no owner file
82419108 (328B XL_cPreference): std::list<> _Insert + inlined wstring/string temporaries, unmodelled
824CCA98 (272B cLandVehicle wheel-proximity test): VMX vmsum3fp128 + unmodelled layout
82428EC0 (340B XL_cStatistics): virtual-inheritance callback object ctor (vtbls 820ACAC8/820ACECC), class unmodelled
82599120 (248B cRouteData direction normalize): VMX vmsum3fp128
826A8940 (284B startup bik-file loader): cFile/XDK file helpers (8237A240/82743DF0/82742D18) unmodelled
825B8F30 (324B cGlobalLightManager SetIntensity): stack-passed floats garbled in decompile, light-type table layout unmodelled
82667238 (336B XUIFE_S_MM_cServerSelection ctor): virtual-inheritance screen ctor, many unmodelled XUIFE bases/helpers
82164A50/82185C30 (UsePOI/ComputeWith property parsers): owning AI class not evidenced, helpers 8290FF18/82AB5EA8 unmodelled
82166368 (332B cTraversalCallback init): VMX vmsum3fp128 + unmodelled layout
821309C0 (752B cActivityManager ctor): multi-base layout (0x500+ bytes of members, std::map sentinel) unmodelled
821448E8/821449F8/82144BA0/82144440 (debug script/spawn menu, 'luafile %s%S'): owning debug-menu class not evidenced
82146428 (768B AiTargetingScalars OnBeginPlay): lua call + wstring/inlined stack-frame pushes, unmodelled
82192520 (320B cMoveAgent-derived init tail, inlined LCG rand): owner agent class not evidenced (3 callers differ)
82258800 (328B AudioPlatform VoiceSounds.apk header load): cString + cFile/overlapped reads with stack-frame temporaries, unmodelled
8225B5A0 (604B AudioPlatform xwb bank open): cMemoryBlock Allocate/AllocatePhysical select idiom x3 + cString/cFile temporaries; deferred
82ABF000-82B90000 small todos (36-220B): CRT/SEH unwind funclets using in_r12 frame (e.g. 82AD0880 lowio unlock); not representable in C++
822725A8 (116B, profile +0xEC/+0xF8 loop): no callers or vtable refs found; owner not evidenced
822731D0 (276B text line reader on cursor +4, wstring insert): reader class unmodelled, owner not evidenced
82295598/82295710 (BoxSpin_anim.anm camera animation setup): owning camera class not evidenced (only ConsoleCmd_animcam caller), 82289xxx base unmodelled
822969E8 (164B, decompile garbled by pool-relative float loads): unevidenced owner
8227C3F0 (1792B cAudioVocalManager vocal start): VMX vmsum3fp128 distance + 8 args with float spills
82259590 (320B AudioPlatform listener cone matrices, Mtx::RotateSet with stack matrices): decompile lacks stack-matrix args
82257E20 (640B audio command priority insertion, unrolled min-scan over 20-entry table): deferred, needs careful unrolled-loop reconstruction
8225BF00 (AudioPlatform stream prefetch sizing): 64-bit mixed arithmetic with unmodelled file-table layout (+0x8/+0xC/+0x28 of stream file ctx) and sub_8253E170 args; decompile garbled, deferred
8225F368 (matrix build from 8225F428): VMX128 instructions, not expressible
8225F598/8225F650 (matrix from vec3 via 8225F650): VMX128 instructions
8225EFF0 (heap adjust over 0x68-byte entries keyed at +0x10, STL _Adjust_heap instantiation): no evidenced owner file; layout of element unmodelled
8225DD68 (listener matrix setter into 82BAE100/82D33F30): 16-byte aligned VMX matrix copies and unmodelled matrix type
8225E518/8225E688/8225EA40/8225E2E8 (std::sort introsort/insertion/heap family over 8- and 0x68-byte elements): STL instantiations, no evidenced owner source; element types unmodelled
82261E68 (factory: allocs 400 B, ctor 82260598, vcall +0x1c): owner class of 82260598 (400-byte object) not evidenced
82262328 (factory for 0x68-byte object, vtbl 82085740): class owning that vtable not evidenced; same family as 82261E68
82262D68 / 82264340 (audio object method; XMemSet128 over table 82D57964; calls blocked 8227C3F0): owner class not evidenced
82334C98 (crowdCacheRTW node insert): VMX128 vor/vaddfp and unmodelled cache layout
823442B0 (CrowdTransitionManager update): many unmodelled globals (82DE27E4 game state, 82DE261C manager) and std::vector erase tail
823C5068 (cGameSessionManager session start, 696 B): unmodelled cGameSessionManager layout (+0x418 player table, +0x508 callback list, many sub_ helpers)
82248EC0/8224A340 and neighbours (std::vector<bool> iterator/ref helpers): STL instantiations, no evidenced owner
8241CDF8 (XL_cSession session-object creation): virtual-base object construction (vbase offsets, 8243C318 members) with unmodelled classes
8241E8A0 (XL_cSessionInfo map find-or-insert, 0xA8 object): std::map node insertion and RefPtr machinery unmodelled
8247D8E0 (cPhantomBody update transform): VMX vectorAddFloatingPoint and unmodelled havok phantom/entity layouts
824E91E8 (cObjectPathPhantom attach/unlink with intrusive lists): unmodelled phantom/owner layouts, float-first args
826156C0 (cSaveGame start-save flow): needs cGameSessionManager/XUIFE singleton layouts, unmodelled
82670408 (XUIFE_S_SI_cAbsorbtion populate friend tiles): unmodelled XUI observer/cPtr/vector layouts and member-function-pointer args
8225C538 (AudioPlatform stream service thread, 716 B): depends on blocked 8225BF00, 9-entry pending ring at 82D33BC0..BE8 and 3 event APIs (82A4FA70 set/82A499C0 stop) unmodelled; deferred
82262E30 (factory, 0x30-byte object, vtbl 82085760; same family as 82262328/82261E68): class unnamed, vtable xref only from the factory
82130318 (teardown of global list 82DE5228 with callbacks): owner not evidenced
82131278 (insert node into std::list at this+0x104 with intrusive unlink guard): owner class unevidenced (callers all todo, 82130000 region mixes activity helpers)
821313B0 (search ActivityManager list at +0x108 for node whose typeid matches arg): this is unused (uses global manager), so owning class unevidenced; sibling 821319D0 also declared-only
82131698 (comparator of two list nodes via vtable +0xD4): owner/type of node unevidenced
82132D20 (queue activity object into global list 82DE6D20 once, flag +0x2C1): activity object class not evidenced
821326B0: cResourceHelper helper; sub_82605F08 double-arg signature + blocked 82132D20 unmodelled
82132DD0: cResourceHelper list pump; needs 821326B0 (blocked) and list erase 821CFDC0
821C6330/821C63A0: Save-to-file wrappers (vtbl +0x30/+0x2c) of unevidenced owner class near cNavigationManager; stream/cFile stack layouts unmodelled
821C7448: serializes two u16 + fixed-point u16 via cAIFileIO; struct owner unevidenced (no direct callers)
821C9A18: patrol-route POI LoadBinary wrapper; reads field at +0x50 beyond modelled cStandInPoiNode (0x40) - derived class unmodelled
821CA800: nav-graph edge cost select helper (called by 821CD498); raw graph structs unmodelled, no owner evidence
823F51C0: VMX lvlx/lvrx vec3 helper, no owner
82131318: activity-region list sweep calling GOM DeleteGameObject on list at +0x104/+0x108; owner class of +0x104 list unmodelled
82201698: secondary-base thunk (this-0x1C, vtbl+0x40 then 82200680); class unevidenced
82202A80: load 26 u32 at stride 8 via cLoadStream::Read; owner unevidenced
82202AC8: save 26 u32 via cSaveStream::Write_Direct (pair of 82202A80); owner unevidenced
82204338: timer/accumulator helper calling 82201B20; class unevidenced
822580A0: pushes aligned 4x4 matrix into 0x70-byte debug-entry array at 82E437F0 (max 0x32); entry struct/owner unevidenced
8225A828: VMX velocity-from-matrix update (called by 82252150), no owner
82414848: map<string,int> lookup (map at 83085658) for mapinput action names; map type/owner file unevidenced
82415C30/824160B0: map<string,...> operator[]/insert instantiations for input map at 83085658; STL, no owner file
824123E0: control-slot stream loader (82537F20 reads, decompiler stack slots garbled); needs asm-level layout
82414E50: VMX explosion-rumble intensity (tactile feedback), no model
82419108 (+ ~320 B family 82419250..82419EB0): XL_cPreference async request builders; 0x50 request-node copy, string assign, unmodelled sub_8241xxxx helpers
82419098: virtual-base (vbtable at +0xC) callback dispatch then vtbl+4; class unevidenced
8241BE48: adjusted deleting dtor (this-0x9C) embedding cUpdate; owner only address-adjacent to XL_cPreference, unevidenced
8241BF68/8241BFE8: cUpdate-embedding deleting dtors (same family as 8241BE48), owners unidentified
8241B0C8: virtual-base (iostream-style vbtable) constructor of Live request class; bases unmodelled
823DB628: HUD deleting dtor (member at +0x1E0 vtbl 820A7BEC, bases 820A7B4C); leaf class not tied to a file by vtable xref
823D6920: HUD element tick (float +0x2c, vcalls on +0x1C/+0x24 members); class unevidenced
823D3038: HUD element ctor (vtbl 820A7DC4, floats 1,1,1,.5,.5,1 at +0xEC..); base ctor 823D2B58 and class unmodelled
823739B0: VMX distance-vs-weapon-range test; 82374EE8: this-0x18 thunk; no owner
82370D08: ring-buffer free-slot return (called by 823702F0); pool class unevidenced
823702F0: caller of ring-pool 82370D08, owner unevidenced
823705F8: map clear instantiation for map at 8306BCD4, STL, no owner
82360C80: character-class virtual-slot (0x508/0x4a8) helper, class unevidenced
82313550: action-state enter (state machine member offsets +0x10/+0x20/+0x58); state class unmodelled, owner file not evidenced
82312548: action-state enter variant (family of 82313550); header-only template strings, no owner .cpp
8231D9D8 (+Memory.cpp 8231BC58/8231CDB8/8231F308): std allocator<wchar_t>::allocate/STL instantiations, no owner file
82130FD0: cActivityManager dtor body (called by DeletingDtor_82130CB0); needs array-member dtors 82130D18/82137EF8/82134D80 + list/container teardown unmodelled; do after those
821305A0: VMX matrix scale/copy (cSpawnPoint area), no model
82131FB8: activity manager queue push with intrusive weak-link nodes (+0x508 count, 0x10-byte entries at +0x308); inline link idiom unmodelled
82133448: Activity-region class dtor body (vtbl 82074D20) with std::map erase per player-mask bit; class unevidenced
8213AD40/8213AD90: VMX vector-length thunks via vtbl slot, no owner
8213A7D0: allocator wrapper (cMemoryBlock via 823802D0 pool test, +0x18 user ptr) called from CRT/lib code; owner file unevidenced
8213BB60: byte-swapped 4x4 matrix read for HandleAttributes (19 callers); owner (attribute/blob reader) unevidenced
82144BA0/821449F8/821448E8: AI debug 'Scripts' listing page (FindFirstFile *.lua into vector of 256-char names + sort); page class and vector layout unmodelled
82144810: deleting dtor of a cDebugPageHandler-derived page (vector at +0x10, base vtbl 820A1B44); leaf page class/file unevidenced
821427F8: deleting dtor vtbl 8207C7E4 freeing via allocator fn ptr at 82BA2BFC; class unevidenced
82140D80: deleting dtor vtbl 8207C68C (no src references), class unevidenced
82159FE0/82150F50: deleting dtors (4 cVector-like members at +0x10 stride 0x10; base vtbl 8208E040) owners unevidenced
82154350: dtor body of class with vtbl 8207B900 (cCharacterEntityIF/cScriptHost members); class unmodelled
8238DD00: GameManager (DAT_82de27e4) team-switch routine, GameManager layout (+0x2fe/0x410/0x498) unmodeled; 8213AD40 vtable-only thunk, owner unknown
8238CB78: derived-of-cGameManager ctor (vtbl 820A0600, 'iMsgPlayerDied'), class name unevidenced
8238CD30/8238CC68/8238CD98: message handlers of the unnamed cGameManager subclass (see 8238CB78)
8250A570: cSummoner.cpp console handler (rain effect), no cSummoner file/model yet
8250CAF8/8250CA90: dtor body, class unnamed (vtbl 820BC384), likely Summoner-side UI class, owner unevidenced
82249728: std::bitset<64>::set(pos,val) instantiation (audio range), caller 82222F90 itself todo/unowned
8213CCC8/8213E470: pooled-object base dtor bodies; only sibling is migrate-only PooledObjectDeletingDtors.cpp, owner class unevidenced
8213EEA8: object-ref accessor (+0x104 ref, vtbl 0xC), no callers/owner evidence
8213F1A8: raycast wrapper shared by AI::FindPositionOnGround and cVehicle::RetGetClearPosition (calls 8248C978), owner unevidenced
8213C470: std::wstring::_Copy template instance (emitted from cString.h usage, nothing to author)
8241CDF8: XL_cSession virtual-inheritance QoS/state object creation (8241F868/8241EF00 vbase ctors unmodeled)
8241C8F0/8241CB10: same virtual-base session-object creation as 8241CDF8 (vbase-adjusted this)
8241E8A0/8241D2D8/8241F0F8: XL_cSessionInfo find-or-create w/ inline ctor, session pump w/ ring buffer, list helper; >3 calls of research each
8241C150: XL_cSession vbase-adjusted deleting dtor (this-0xB4), class/vtbls unmodeled
82208E10: generic list-node/refcounted base deleting dtor (vtbl 82459DA8 family), not rooftop-specific; owner unevidenced
82208FD0: OnEvent-style override (+0xD8 vector, state +0xD0==5), no vtable evidence tying it to cRooftopRaceMission
82209508/82209618: race-progress ratio compare (likely rooftop race, caller 8220B430), helpers 82209D10 unmodeled, owner file bracketing weak
8227EC00-82282500: audio music-list XML parser family (track_list/entry/info_*), no source file or class name evidenced; error fmt 82281320
82130318: global callback-list teardown (DAT_82DE5228/522C), no global modeled, owner unevidenced
8215CFC0/8215D008: factory+ctor of unnamed 0x180-byte net-role object (vtbl 8207C6A0), class unevidenced
82154428: vehicle-like Init tail (+0xA89, +0x994 TargetMarker), cVehicle model not evidenced for this offset set
823740A0 (+DeletingDtor_82374038 in migrate-only DeletingDestructors.cpp): cExplosionManager dtor body, owner cExplosionManager.cpp OK but 827101E0 has 4 conflicting extern arities across files and 5 unmodeled member dtors; needs arity cleanup first
82371930: std::map<wstring,V>::_Erase instance (template, emitted by usage; 8 callers across modules)
82370E90/823705F8/82370D08: map erase/clear for global map 8306BCD4 (template instances + wrapper), owner unevidenced
82404190/824042E8: HUD timer config readers ('speed'/'deadline'), 10-arg HUDTimerInit call w/ stack args, owner (HUD_cTimer vs enforcer-rating component) unevidenced
8240CED0: input device-list debug dump ('%d '), 825379E0 printf-like, owner unevidenced
82264340: audio thunk (clears DAT_82D57966, calls cAudioVocalManager 8227C3F0 w/ stack args), owner unevidenced
82252068: AudioCore.cpp (no file yet) frame helper, 8213C980 stack object + 8225DD68 with unmodeled types, 9 externs
822574F0: audio shutdown (DAT_82DE239E guard, 800x8 buffer + 100 table frees); sits between AudioCore.cpp (82256578) and AudioPlatform.cpp (822579E0) hints, file ambiguous
823242A8: D3D frame-sync helper (DAT_82BA9C65 guard, 82743390/82745A68), no renderer owner file
823241A8: loading-frame/update-manager tick ('Loading resource' msg), Core.cpp (no file) neighbourhood, globals DAT_835AA670/82DE25DA unmodeled
8232F058: inlined D3D texture+sampler state apply (caller 8232FE68), render-state owner class unevidenced
8219xxxx AI agent virtual family (e.g. 8219E230 'Class' IsA thunk, vtable near 8207E5BC): no class names/sources for the neighbouring slots; needs vtable->class naming first (work/findptr.py ADDR finds data refs)
8241A488/82418B00: XL stream-read helper / 82419108-family ctor, owner unevidenced
82417FE8: deleting dtor of vbase-style list object calling 82418068, owner unevidenced
8238C2E0: counter-decrement handler (this+0x2C0, vtbl+0x124); owner class not evidenced (GameManager subclass?)
8238D1C8: event handler (param2 id==DAT_830710dc -> sub_82391680); owner is a GameManager subclass, not evidenced
823921D8: GOM::cGameObjectManager ctor (0x2C0xx-byte object, sub-objects 8239B550/8239B950, 3 console cmds); GOM class unmodeled
823909B0: std::_Uninit_copy-style template instance (elem 0x40, ctor 82390888); element type not evidenced
8236F4B8: global event handler (ids DAT_8307100c/DAT_831a4688, vector DAT_8306d7cc); owner not evidenced (near cCrowdPhysicsManager 8236E660 but no link)
8236F420: deleting dtor of listener class (vtbl 8209DCE8, handler 8236F4B8); class unnamed, 827101E0 arity conflict
82261E68/82262328/82262E30: audio object-factory table entries (table @82072768, 400-byte object, ctor 82260598); object classes unnamed
82134D80/82137FE0: activity-neighbourhood dtor body (vtbl 82074D34) and settings sum (return type unclear); owner classes unnamed
82140D80/82144810: deleting dtors (vtbl 8207C68C; base vtbl 820A1B44 vector owner); classes unnamed
82150F50: deleting dtor (vtbl 8207B3B4, body 82142728); class unnamed
82414848: input action-name map lookup (map @83085658, used by ConsoleCmd_minp); owner input class not evidenced. 82419098: virtual-base iostream-style helper, class unnamed
8241A338: dtor-body clearing wstring arrays (+0x9C x4, +0x1E4 x10); class unnamed
82419108: XL_cPreference helper (virtual-base this+0xC, list insert of 0x50 node, strings); too many unmodeled sub-modules
823434E8: cCrowdPhysicsManager VMX plane test + lazy singleton (82DE2624); class layout unmodeled
82428EC0: XL_cStatistics op-object ctor with virtual bases (vtbls 820ACAC8..); XL virtual-base objects unmodeled
826A8940: startup.cpp bik/media file loader (cFile::Open + physical alloc, globals 82DE4F20/28); cFile and 8274xxxx calls unmodeled
82348138: cDamageMorphManager entry update (this+4+0x170 vehicle damage block, 0x340-byte slots); vehicle damage layout unmodeled
82340338/823401D0: crowd helper structs (iterator over DAT_82D7B630 table / 0x37-byte zero-init); struct types unnamed
82340268: crowd cache query (buffer from 82A24880 with unclear out param, tables DAT_82D7B634/638); unclear signature
82347A80: deleting dtor (vtbl 82096EB4, body 82348540) in vehicle damage block region; class unnamed (not Damage::cDamageMorphManager, which is 8224xxxx)
- 823921D8 (516 B): cGameObjectManager ctor; members at +0x10 (8239B550), +0x20040 (8239B950), 830747A8 static, console cmds listpt/sizeof/classhierarchy; sub-member types unmodeled.
- 8239BF58 (std::ios deleting-dtor thunk), 8239D240/8239D358 (Lua glue, ExposeGetVector3; registered via table at file 0xfa9f0): owner class unnamed.
- 82397C80 (540 B, cGameBase.cpp hint; CAttributeCursor asset-list parse): uses unmodeled 821EBAB8/82712858/82AB6918/82AB93C0.
- 82348138 (408 B, vehicle damage-section update; cDamageMorphManager.cpp hint is only an assert path; class at 8224xxxx range): owner is a vehicle damage class (this+4 -> +0x170 array stride 0x340), unnamed.
- 82348790 (260 B, vehicle damage entry transform via VMX matrix mult; needs 8213C980/8224B030/82348680 + matrix types). 823482F0 (104 B) needs 82348540 returning data in r4 (custom LTCG convention).
- 8242B600 (104 B, XL_cStatistics.cpp neighbour; builds two deque iterators and calls 824487A8): std::deque iterator template unmodeled.
- 82415ED8/82415C30/82414848 (key-name std::map find/insert, cGameControlManager.cpp TU via 83083ADC): need address of std::less<>::operator() (unnamed in tools).
- 82599370 (360 B, cRouteData.cpp neighbour: curvature from 3 route points, long scalar FP chain; defer). 82598E80 (104 B): Vec3 accessor via vtable +0xBC of (*r4); owner unevidenced.
- 82481028 (120 B): this-0x3abc secondary-base thunk-like wrapper calling 824CCA98; owner (cLandVehicle subclass?) unevidenced.
- 8247EE90 (120 B): ctor of hkMeshShape subclass (vtable 820B4A1C, dtor 8247F0A8; used by cEnvColLoader/cStrEnvColHandler): class name unevidenced.
823030D8: msg handler (this+0x2c, calls 82303D28); owner class of 8230xxxx cluster not evidenced
82304A98: state-switch fn (this+4/8/0xC state slots, calls 82304B68, 823038D8); owner class of 82302CF0..82305FE0 cluster not evidenced, and callees todo
82305920: calls only 822BAF90, no cBaseActionIF member; owner not evidenced
822DE870: vector normalize + call 8221A918 on this+0xC0; tie to cBaseActionIF not evidenced
822DDD68: ctor (vtbl 8208AA8C, two identity matrices +0x20/+0x60, calls 822156C0/822DDE48); class not evidenced
822D92D0: builds two stack vec temps via 822D1378/822CB568, status-0xB msg, calls 822BAD88; helper signatures unmodeled
822DA100: builds 0xB0-byte request struct via 82317E18 and dispatches via vtbl+0x114; struct unmodeled
825AD578: box-overlap wrapper around 823A1AF8; owner (DebugClutterData?) not evidenced
823087C0/82309D30/82310B20: call 822DEFD0 (no csv row, ~160B stat-accumulate helper on owner+0x40: double +0x38, count +0x4A); extent of 822DEFD0 unknown
8230C890/8230CAC8/8230CFF0: vtbl+0x60 call + clears character+0x120 bits; no cBaseActionIF member evidenced
8234D440: allocs 0x50 event (vtbl 82096EF0, allocator 82D1AEE8) + 8234B350; class not evidenced
82396D50 (cString from wstring + inner helper 82396DE0), 82396910 (vtable 0xB8/0x114 call + 82317E18 big stack struct): owner class not evidenced, unmodeled stack structs
8239BF58 (stringstream-like dtor, vbase thunk), 8239D240 (Lua glue ExposeGetVector3 + member fn ptr call): owner not evidenced
8241B828 (XL_cPreference.cpp, 576B): needs cMemoryBlock stack allocator struct + XUserReadProfileSettings overlapped model; deferred
8241BE48 (deleting dtor thunk, this-0x9c, Live::cUpdateManager::Remove): owner class unnamed
8241BF68 (same unnamed Live update-manager-registered class as 8241BE48, secondary-base thunk)
8241C150 (same Live update-registered class, thunk this-0xb4); sibling file LiveUpdateDtors.cpp is migrate-only
82428EC0 (XL_cStatistics.cpp): inline virtual-base object construction (iostream-like, 0x28 bytes) + refptr; needs class model
82188E40 (hint Memory.cpp is unreliable): ios_base::_Init-style header-inline (fmtfl 0x201, prec 6, new locale); STL template family, no evidenced owner file
822BAF90 (hint cCharacterMotion.cpp but no assert use seen in body): this+0x1040/0x110 heading setter, vtable 0x448; this class unmodeled (cCharacterMotion.cpp has only StaticCreateClass)
822A60E8 (prototype base ctor of cCwTransCharacter chain: cGameBasePrototype-derived via 82484068, vtbl 8208B1D0, 'body'/'head' LODs at +0x70/+0x1F0): prototype class name not evidenced; cCwTransCharacter.cpp/ClassFactoryMakers.cpp reference it as sub_822A60E8
82348138: this+4->+0x170 slot-table (0x340 stride, same as 82396F38) damage-morph nibble setter; hint cDamageMorphManager.cpp is wrong (that class is clump-embedded at 8224Bxxx). Owner = vehicle damage/GOM slot class, unnamed
823BD900: far-headlight loader (d:\headlights.hdl, fscanf-style); owner class unnamed (only evidence is ConsoleCmd_reloadfarheadlights)
8231D9D8: std::allocator<wchar_t>::allocate (overflow check + _Raise + operator new(n*2)); STL template family, hint Memory.cpp unreliable; not a cAllocator instance
823A0890: serializer (82A01110/82A01210/82A00FB0/82A01228 stream writes, header bytes 1,3,0,0), owner class unnamed
823A1060: ctor of class made by MakeNew_823A0F60 (named CEntity.h in csv, no CEntity source/class modeled; vtbls 820A4158/820A4190, 3x4 float matrix at +0x40)
823A2D20: compiler-generated cNodeInfo::operator= (0x70-byte copy); implicit in cClump.h, no source to write
823A2410: prefetch+frame-update helper (statics 82BA8EC0/82D852B0, 823A2130/823A1DC8), owner unnamed
824CCA98: all-wheels-within-radius check (this+0xD54 wheel table, +0xFE0 transform array stride 0xC0); no string use in body, caller 82481028 is in 8248xxxx not cLandVehicle; owner unevidenced
8241A6E8: serializes this+8 object through a stack SaveGame::cSaveStream (chunk 0x15, 8254D558 = unmodeled EndChunk, no csv row) into this+0x200 (max 0x3E8 bytes); this-class has +0x200 buffer, overlaps XL_cPreference name list (+0x120..0x260) so a different class; owner unevidenced
8241A7B8: load counterpart of 8241A6E8 (cLoadStream chunk read), same unevidenced owner
82471518 (cNetCharacter.cpp hint, 624 B): builds net-sync struct (6+ operator_new blocks, line numbers 0xC1..); cNetCharacter class/file and sync-struct types not modeled.
82496830/82496AA8 (cShapeCast.cpp, ~630 B): shape-cast bodies use hkVector4 stack setup (vxor/lvx128), 0x130 alloc, a global query context at 82DE3EE8 (+0x9C/+0xA0/+0xA4/+0xB9) and Linear_829875A8/8248C0B0; context struct and shape types not modeled.
8247E198: deleting dtor of a cCharacterPickup subclass (vtbl 820AFCB0, base dtor Dtor_8247D5A8); subclass unnamed, DeletingDestructors.cpp is migrate-only.
8247B858, 8247DD38: no strings/hints; message handlers (event-id compare vs 8307100C looping 6 slots / vcall +0x1D4 on object at this+0x10-0x20); owner class unevidenced.
82440940 (cAchievementReadQueue.cpp, 860 B): deferred; many helper callees (82445188, Dtor_824450F0, LiveReadQueue_Clear_82440CA0) and +queue layout unmodeled.
82460F98 (CWNet, 708 B): FindFirstFile/DelTree LogFiles cleanup using basic_cStringStream1024 + std::wstring operators; stream/STL family not modeled.
82466AC0, 82466BC8 (264/232 B): pack a net text message (type 0x16/0x17?, two ints split into bytes + wstring <200 chars) and SendMsgTo; no strings, owner class unevidenced.
82435620 (208 B): basic_stringstream ctor (std::basic_string _Tidy + ios vtables), STL stream family; called from XL_cUserData 82434FB0 (1648 B, deferred).
82295598 (96 B): looks up animcam clip 'BoxSpin_anim.anm' in map at +0x191C (82296D88) and returns node+0x28; animcam owner class (g_pAnimcamObject, 82284A90) not named.
825171E0 (268 B): destructor body of an unnamed cProp subclass (object >=0x6D8, many vtable resets, base 82485308); csv cProp.cpp hint wrong.
82506610 (240 B): builds LogFiles\<name>_%04d.hrep path and opens it for write (helper of ConsoleCmd_recordhelicam); owner (helicam recorder) unnamed.
8234AC18/8234A9C8/8234B350: pool-node append helpers near cVehicleDamageManager; owner not evidenced (sole caller 824C2250)
8236F420/8236F4B8: dtor/event handler on unnamed class (event ids 8307100C/831A4688); owner not evidenced
8235EDE8: cCWSatchelCharge arm/light setup (owner cCWSatchelCharge.cpp) but needs unmodeled cGlobalLightManager light node + intrusive list; deferred
823909B0: vector<0x40-byte> uninitialized-copy template helper; no owner
8238D1C8: event handler (id 830710DC) calling 82388D90/82391680; cGameManager string only via callee, owner not evidenced
8238F4A8/8238F510: stream write/read of byte at cGameManager+0x2C0 obj +0xA4 (callees 8238B9F0/8238BAF8); serializer owner class not evidenced
8238ED78/8238FD70: cGameManager-derived handlers (this+0x2AC/0x2B0/0x2C0, calls Virtual_134) but not in cGameManager vtable; derived-class owner not evidenced
8241A338: clears 10x wstring@+0xA4(0x20) and 4x@+0x2C(0x1C); overlaps XL_cPreference recent-name array (+0x120), so different class; owner not evidenced (caller Linear_8241A400 migrate-only)
8241EFD8/8241F0F8: LiveUpdate stream/deque dtor + pair-iterator erase helpers; unmodeled STL family, no owner
82400AB0/82400D10: std::list/hash-table clear+erase template helpers (HUD message list); no owner
82480128/82480268: no strings/owner evidence (vslot 0x51C check; allocator-pool container dtor)
82484300: attribute parser (CSystemCommands/COL/strupr) on sub-object at +0x290 of cTransformingCar/Truck and +0xD0 elsewhere; sub-object class unnamed, 640B
824818D0/82481BB8: 82481BB8 is operator= of an unnamed 0xE4-byte params struct (used by InitFromPrototype of cAmmoBox/cCWWeapon/cGrenade...); 824818D0 is unnamed-class hash accumulator; no owner
82539268/8253E3D0: asset-registry RX2 lookup (list head 82DE4FA0, sibling 82539308 not written) and MediaAccessCtrl/thread-sync queue ctor; owner files not evidenced
8236C868: weapon hit effect (SFXWP047_Hit_UnderWater), sole caller 8236CD38 (5844B, unowned); 772B, deferred
8245F520/8245F998: replay-stream readers for HOSTING/CONNECTING session states (cReplayBinInReader); owning net-state class not evidenced (callers 8245F670/8245F7C8 unwritten)
82445440: generic FILETIME->wstring '%d/%m/%y' formatter; 82467AA0: replay reader for 'CNC' net state; no owner for either
8245E1E8: loads d:\exporterout3b.bin (magic 0C0DF00D, 0x130-byte records, globals 82C623B0..B5); standalone debug loader, owner file not evidenced
82504188: nearest local-player session to a position (GSM 82DE27E4 +0x418/+0x41C); free helper in the 8250xxxx region, owner file not evidenced, VMX dot
825068E8: sends one of two messages (830A3478/830A3480) by flag bits at +8; owner not evidenced (near .hrep replay-log functions)
- 8256EE28/8256BE60: owner ST_cFile.cpp (subtitle) but need unmodeled stream/std::wstring wrappers (sub_8261F090/826211C0/82382308; sub_8213C638 string ctor); deferred
- 82599A58: owner cTrainingRouteData.cpp but Fun_Runtime::cParser body decompiles with unmodeled helpers (82599610/8237CC00 family); deferred
- 825B8F30: cGlobalLight-family (cGlobalLightManager.cpp) light-colour scale; vector arg passing + fStack locals unclear; deferred
- 826A8940 (startup.cpp): MSGS.bik loader via cFile::Open/ReadFile/AllocatePhysical, arg is index into path table 82BA6E60; helper arities (sub_8237A240/82743DF0/82742D18) unmodeled; deferred. 826A8B68 (1080 B) deferred
- 8270FD48 CEventId::Register (736 B): needs 82AB6918 string build, 82710708 table insert, 823816E0 alloc, global bucket table 832855C8; deferred (S171)
- 82130318 (static list/delegate teardown 82DE5228/522C), 82131698 (slot comparator, vslot 0xD4, no owner), 821314D0 (cActivityManager reset: needs 8213CB58/821352A8/82132DD0/82132248 + list at 0x304): deferred (S171)
- 82131758 / 821314D0 cActivityManager per-frame/reset (628/452 B): need 8213CB58, 821354C0, 82132248, 8213A900 sort, 82139178, 824578F8 list ops and the 0x250C slot array model; deferred (S171)
- 82605F08 cWorldManager::IsCollisionLoadedAt(Vec3, f1 extent) (96 B): needs functor thunks 82605EE0/82603518 + 82136C90 spatial query (504 B) unmodelled; header sig lacks the float (f1) arg (S171)
- 8227FC60 (music_text.xml parser family 8227ECC8-82281320, mostly Linear_* in LinearFuncs.cpp): parser class unnamed/unmodeled; owner unevidenced (S171)
82209618/82209508 (cRooftopRaceMission distance-to-checkpoint + progress ratio): VMX vmsum3fp128 distance loop, sret Vec3 vcall on checkpoint (+0xC-0x20 slot 3), cAITriggerZone::IsInTriggerZone arg types, vtbl +0x490 on player; unmodeled Vec3/VMX style in raw-offset file.
82208E10 (dtor of class with vtbl 820E5958, link record 8207B734 + cMemoryBlock): owner not evidenced.
8220B870 (612 B, %leavingplayer%/%remainingplayer%): deferred, RooftopRace_GetPlayerBase + many unknown helpers.
82200198/82200680/82201698/82201760 (8220xxxx small virtuals near cCheckPointMission/RooftopRace): no owner class evidenced (no strings, no vtable xref in src); left todo. MIGRATE_ONLY.txt checked: only shared/core/LinearFuncs*.cpp relevant, not touched.
8220A810 (652 B): Live::cSingleton, 64-bit stores, class-registry hash walk; deferred.
82258800 (VoiceSounds.apk loader; only caller is migrate-only Linear_82B0FCE8, no owner), 82295598 (BoxSpin_anim.anm lookup method; anim/camera class unmodeled): left todo.
822A60E8 (ctor with attr packet 'body'/'head', vtbl 8208B1D0, Linear_82484068 base): class not evidenced; left todo.
82504C18 (dtor, vtbl 820BC228 5-vtable class + Linear_825054C0): class not evidenced.
82506610/82506700 (helicam record/playback file open, .hrep): helicam module has no evidenced owner file; only consumers are ConsoleCmd_recordhelicam/playbackhelicam.
825068E8 (sends msgs 830A3478/830A3480 by flag bits of *(this+8)): owner class not evidenced. 82503218 (axis-angle helper, callers cPlayer 82500E20 and 826A7AD0): ambiguous owner.
82507130 (268 B): console cmd 'give weapon by name' (cParser + LinearHelper_823925C0 + sub_822B7210); no owner file evidenced (not in cDebugConsoleCommands*); not registered.
825092B0 (208 B): callback walking a container from 8213BD68 comparing +0xA0 to player entity; owner/container type not evidenced.
82507240 (296 B): handler with this=r5-0xab8 builds unknown 0x90 stack struct via sub_82317E18 then vcall 0x114 on entity; struct/owner not evidenced.
82507688 (316 B): console cmd (swscanf + cGameBase::SetHealth, clamps to +-health); sibling of 82507130/82507240/825077C8/82507900 = unregistered local-player debug console cmd family (this=r5-0xab8); no owner file/registration evidenced.
82134620/82133510/821341D0 (8213xxxx cluster): unmodeled 0x34-subobject + health-like floats at +0x190..0x198; no owner file evidenced.
821348D8 (160 B): Vec4 stack temp via lvx128 (VMX) + 821349D8; Vec modeling needed (cActivityManager caller).
82131698 (192 B): handle comparator (+0x1C/+0xC handle, vslot 0xD4 float compare); no callers/owner evidenced.
822056B8 cRaceMission::SpawnMarkerEffect (304 B): VMX matrix scale (vmulfp128/vspltw) + SpawnParticleEffect; needs matrix/VMX modeling.
822066D0 (292 B, cRaceMission area): finds nearest checkpoint within radius via vsubfp/vmsum3fp128 distance-sq; VMX Vec modeling needed.
82204458 (244 B): vector<cDistributionEntry> erase/insert template instance; not modeled.
822087F8 (272 B): dtor body behind DeletingDtor_82208790 (string+list+MemoryBlock members); class not evidenced.
8231D9D8 (116 B): std::allocator<wchar_t>::allocate instance (overflow check + _Raise + operator new); STL template, no owner source file.
82313550 (180 B): character state-machine state entry (sets +0x49F=0x1B on actor, state fn ptrs 82299000); owning state class not evidenced (callers 82312F30/823134C8 unmodeled).
8242B600 (104 B): container range-erase helper (iterator pairs on stack, 824487A8); STL template instance, string hint belongs to caller; no owner.
824C47A8 (144 B): vslot 0x1EC then bone 'BODY' lookup (8247F3D8) + vcall 0xC on +0xB0; class with +0x1970 member not evidenced.
825031E8 (44 B), 8250D1C8 (72 B): tiny wrappers around unmodeled 82680648 / 8250CFB8 (6-entry GOM prototype resolve loop); no owner evidenced.
82516250 (104 B): builds a cSpawner (proto,pos?,arg) + GOM Spawn; callers 82514900/825162B8/82516390/825165A8 unmodeled, owner class not evidenced. 82519140 (128 B): no calls/strings, no owner.
822084E0 cRooftopRaceMission ctor (688 B): deferred (>600 B; many unmodeled float consts, string at +0x134, 82DE2674/23CC singleton reads).
821FE900/821FE9E8/821FEB38 (race text-slot helpers): format localized string 0x60F via wsprintfW into slot ring and call HUDSingleton_SetTextAndStartTimer, which is declared with const std::string& in HUD_cTimer.cpp (wide-vs-narrow string type unresolved -> mangling risk); arg layouts unverified.
821FFA38 (168 B): cBaseMission dtor body (vtables 82083DC8/DFC/E04/E20, calls DeleteAllMissions + ~cVector@+0x2C + ~cScriptHost); needs virtual dtor modeling in cBaseMission.h (cMissionIF2/cMissionSaveIF).
82201B20 (412 B, cMission spawning): RNG LCG on g82DE2368 + cInfo::RetMatrix 4x Vec4 copy + 822037F0; needs cMission spawn-entry/Matrix types. 82201348 = cMission dtor body, 821FEFF0 = derived-mission dtor body: need dtor modeling.
8220DDD0 (cCheckPointMission dtor body), 8220D8F8/8220F050/8220FB08/8220FFA8/8220FD28 (pool/vector template helpers): dtor/STL template instances, no owner source.
82210770/822107F0/82211C78: STL string/Memory.h template helpers (std::string _Tidy/assign wrappers), no owner source.
82212878/82212A88: Lua C-function bindings (lua_touserdata/tonumber), no callers, no registered name string; owner unevidenced.
82335A98 (484 B), 82343ED8, 82332EC8, 82330038: crowd physics internals, many unmodeled globals/matrix helpers; deferred.
82334398: crowd physics hash-grid lookup, VMX compare/vmsum3fp128 modeling needed; deferred.
82469050/824694D8/824696A0/82469218 (CWNet sync-entry cluster), 8246A5C0 (616 B, many unmodeled callees), 8246AB78 (1236 B), 8246B890 (700 B ReceiveType27), 8246EA58 (std::_Tree insert): deferred, unmodeled vtable interfaces / size.
8237DAB8: generic tracked-pointer Set (old->slot1(holder), new->slot0(holder)), 27 callers, no owner.
82428EC0: XL_cStatistics async-task alloc (virtual-inheritance object vtables 820ACAC8.., unmodeled class); deferred.
825B8F30: cGlobalLightManager scaled-colour virtual call with struct-by-value args (ld r4..r7); deferred.
82166368: cTraversalCallback init (cMemoryBlock alloc + VMX distance), unmodeled 82167F08; deferred.
824CCA98: cLandVehicle wheel-distance loop (VMX vsubfp/vmsum3fp128, +0xD54/+0xFE0 unmodeled); deferred.
8266DD30: XUIFE object unsubscribing two Live::cSignal slots (+0x3c/+0x84), class not evidenced.
826E1AC0/826E1828/826DD880 and other Xui* 8269xxxx-826Exxxx small fns: XDK xuirun library code (see learnings 2026-12-14, 2026-12-17); not written in our sources, marked only via work/libmark.py when name is unique.
82295598/82295710: BoxSpin_anim.anm lookup (map at this+0x191c), owning class not evidenced.
8213AD40/8213AD90: virtual-slot 0xBC length-squared (VMX) getters, owner class not evidenced; left todo.
8213E4F8: 0x60-byte float-struct ctor (shared, 6 callers across classes), owner not evidenced; left todo.
8213CCC8: array-of-0x14 container dtor (vtable 82075170->82075178), shared by 5 classes, owner not evidenced; left todo.
82144810/821448E8/821449F8/82144BA0: debug 'Scripts' directory-listing menu (luafile %s%S, D:\Scripts\%s*.lua); owner class/file not evidenced; left todo.
8214C940 (cCharacterEntityIF, posts event 16 + calls 823CBA98 on +0xC68 + virtual 0x18C): report fields +0x68/+0x80/+0x84 and 0xC68 member unmodeled; 821471C0 (cAiManager message handler): event-id globals 831A4680/4698, 830BE940/948 and callees 82146428/821472F8 unwritten; left todo.
82154428: free-function-style Init helper (out RetVal, entity, proto) on cCharacterEntityIF/cAiPlayer chain, caller 8214B590 todo; owner/signature unconfirmed; left todo.
82169D28/82169F38/8216A460/8216A510 (traversal request helpers filling global 82DEE200 / calling Kynapse 82A2xxxx): owner within cTraversalService not proven, unmodeled request struct; left todo.
82154350: cCharacterEntityIF dtor body (8 vtable stores, members at +0x994/+0xA08/+0xA18/+0xA4C); class has no modeled virtual dtor/vtable layout; left todo. AUDIT NEEDED: cCharacterEntityIF.cpp holds foreign helpers (cGraphTracker, cValuedProp, cUnknownSpeedListener, sub_82159E58/EA8/EF8, AI_cCharacterEntityIF_*_82154610/82503AC8) to migrate/confirm.
- cCharacterEntityIF.cpp audit: 8214B7E8/B8E8/B9B8/82154610/82503AC8 and local helpers (cGraphTracker, cValuedProp, cUnknownSpeedListener) have no evidenced alternative owner (names carry cCharacterEntityIF prefix, 0 callers = vtable slots); left in place until the class vtable is modeled.
- 8213EEA8: thunk calling vtable slot 3 of (obj+0x104 ptr, null-safe) with this=r3; owner class unevidenced.
- 82140D80: deleting dtor, vtable 8207C68C, class unevidenced (no source hits).
- 821427F8: deleting dtor, vtable 8207C7E4 (calls Linear_82142728 + free via 82BA2BFC), class unevidenced.
- 82141F48: Lua binding (area query via 824930A0 into vector 82DEBF98, pushes instance tables); owner class unevidenced.
- 82150F50: deleting dtor, vtable 8207B3B4 (same shape as 821427F8, calls Linear_82142728), class unevidenced.
- 82159FE0: deleting dtor, vtable 8208E040, 5 freed buffer triples at +0xC0 stride 0x10; class unevidenced.
- 82150248: comparison predicate (priority table lookup via +0x114/+0x64, type-check vtable slot 1 with global 830A33AC), only caller is giant 8214E770; owner unevidenced.
- 821540B0: cAiPlayer base ctor (vtable 8207B900, 11x0xB0 sub-objects via vector ctor 821A0C30, target stack ctor 821F2728, 82BAAE84 constants struct); needs full cAiPlayer field model, deferred.
- 82162578: tiny wrapper (82A6F250 test then Linear_82A6EF08), owner unevidenced.
- 82160228: deleting dtor (resets +0x70 subobject vtable 8208E040 — same base as 82159FE0, then Linear_82A197B8); owner unevidenced.
- 82161BE0/82161930/82161A20: nav-edge segment test (edge verts from table via +0x38/+0x3C/+0x18 of struct at +4); owner file unevidenced.
- 8215D7A0: cost accumulator (sums +0x110/0x114/0x118 costs and vector at +0x130..0x120 via 8213E918), class unevidenced.
- 82176020: trivial base deleting dtor (vtable 8207CAEC, shared sub-object vtable used in 40+ places); class name unevidenced.
- 82173EF8: container clear (821751B0 twice, free buffer at +4), class unevidenced.
- 82178CA8: STL/library helper (82A13110 family, 13 callers); library code, unmodeled.
- 8219BB50: cMoveAgent-family override (type == 82DECB5C check then 82192FF8, else PathFilter_821904D8); subclass owner unevidenced.
- 8219C758: sibling of 8219BB50 (offset +0x13C instead of +0x138), owner unevidenced.
- 82199DA0: deleting dtor of a cMoveAgent subclass (safe pointer at +0x110, base dtor 82190328); subclass unevidenced.
- 821C21D0/821CAB40: deleting dtor (vtable 8207F670, shared with LinearFuncs 821C2090) and std::list push_back at +0xC; class unevidenced.
- 821C6330: std::ostream-based writer (821D2C58 sentry + vtable slot 0x30 call), library code, unmodeled.
- 82202A80/82202AC8: save-stream loader for a 26-entry stride-8 table at obj+(idx+5)*4 (SaveGame::cLoadStream::Read x26); sits beside cMission code (82202B30) but owner unevidenced.
- 822016E0: counter ++ at this+(idx+0x1A)*4 (+0x68 array of unknown length, overlaps m_n64Unknown68/70/m_nUnknown78), then vcall 0x2C on +0x28 parent and own vslot 0x3C(idx); cBaseMission virtual slots 11/15 unmodelled, array extent unevidenced; left todo.
- 82203428: flag sync on the 0x70-byte spawn object (flags +0x64 vs 82BADDC8, calls 822037F0); object class unnamed (cMission.h comment only).
- 82215360: two-call helper on sub-struct at +0x984 via 82249090 (iterator-like {obj,idx} pair); class unevidenced.
- 82215F28: reset (release handle at +4 via 822213D0 on 82DE23D4, clear 6 sub-objects of 0xB0 at +0xB0); class unevidenced.
- 8220C8A8 (+ caller 8220AC98): wstring formatter using cLocalisedString::GetString + snwprintf; UI class unevidenced.
- 8229FD08/FDB0/FE28/FEA0: character-side forwarders into cActionManager at +0x1430 (+0xF4/+0xF8 attached objects, vtbl slot 0x44); owner class (8229F range) unevidenced.
- 822823D8: std::map<string,...> node insert helper (called from 82281F20), library STL instance.
- 82297F10: Havok-style array-owner dtor body (frees arrays at +0x1A0/+0x1AC with flag-bit capacity, then 82297B80); 11 callers; class unevidenced.
- 82167AE8/821625C0: AI-node helper (cPointLockQuery scan + AddEstimatedAiTimeForJob(6) + 82492A58) called from 82166C70 (cAiNodeFactories family); node class unevidenced.
- 82163078..821645E8 (16 fns): Kynapse KaimSkel big-file reader family (owner file ai/kaimskel/rsaibigfiledatareader.cpp per string at 821638E8; allocator wrapper via cMemoryBlock::Allocate(Physical), cAIFileIO::Read); needs Kynapse types, no src file yet.
- CORRECTION to the 82163078..821645E8 line: only 82163680 and 82164020 (+0x8000-range reader state, singleton 82DE2388) are evidenced as rsaibigfiledatareader.cpp; 82163078 is an agent hysteresis check (class 82DECFAC), others unevidenced; 82164318 is a deleting dtor (member at +0x10 via 8213EC88).
- 82164108: Kynapse callback-table filler (SDK interface struct of ~20 fn pointers into 82163xxx/82164xxx, cAiManager+0x1B8 sizes); needs those callbacks written first; called from 82162358 (game.kbf).
- 821378F0/82138280 (cActivityManager persistence slot helpers): need sub_8252D768 list-node model + slot struct; deferred
- 823179E8/82317A38: wrapper calling 8298B220 then this+0x50 vtable slot 0x54; owner class not evidenced
- 8213A6F8: std::list sentinel-node alloc w/ inlined allocator-policy objects (8209EE54/74/94); needs allocator model
- 8213C558/8213CAD8/8213D000/8213DFF0: same inlined-allocator (8209EE54/74/94) STL allocate helper family; library code, skipped
- 82169268: vector-distance sort helper (this+0x240 array, vmsum3fp, sort 82180508 w/ cmp 82169248); owner unmodeled (likely cTraversalService), skipped
- 82165A70/82165AF8/82165D68: state-callback helpers on r5->+0x20 entity (flag +0xBB, vslots 0xC4/0x18C); owning state class not evidenced
- 82182200: Lua expose glue (ExposeGetSubscriptionID); script-binding module unmodeled
- 821849C8: Kynapse-range helper (counter +0x4C, lookup 82179A28 then 82179940); owner unmodeled
- 822E6FE0..822ECCD8 smalls (e.g. 822E83D8 called only from 822E4618 prologue stub in HandSmall14): owner module not evidenced, skipped
- 823026F8/82302780 (82301Bxx/82301Exx neighbours): update-step helper on unmodeled class (flags +0x17D/+0x17F/+0x180, state +0x38); owner not evidenced
- 82307558: clamps vec3 at arg+0x30 via 823075C8; owner not evidenced
- 823096B8 (+ callers 82309018..82309978): player/character state-machine step on unmodeled state class (+0x10 owner, +0x104 entity); owner not evidenced
- 8230xxxx-8232xxxx smalls (e.g. 82313450): player state-machine states (+0x10 ctrl, +0x104 entity, +0x1A state id); state classes unmodeled, skip whole family
- 8247DDB0/8247EBA0..8247F038: multiple-inheritance event thunks (this+0x10 sub-object, vslot 0x1D8) on unmodeled class; owner not evidenced
- 82480750: bool = vslot 0x51C() && byte +0x17C5; large unmodeled class, owner not evidenced
- 82480A18: ctor, vtable 820B4AB8, 16 list slots at +0x50 (vtable 8207B734), sub-object +0x3030 via 824AA9D0; class not named/evidenced
- 824899A8/82489B00/82489B80/82489CF8: vec3->vec4 pad then vslot 0x33C etc. on unmodeled entity base; owner not evidenced
- 82499B00: deleting dtor, vtable 820B4B84 (sibling of 82480A18's 820B4AB8 class; sub-objects +0x10/+0x3020 via 82499B88); class unnamed
- 8249AAF0 + 82480750: same large unmodeled class (flag bytes +0x17C5/+0x17E4); owner not evidenced
- 8249DA38/8249E1C8/8249E230: pooled deleting dtors (vtable 820E5958, pool global 82D1AEE8 slot 0x14); class unnamed
- 824A7420: unregisters this from r4's pointer array (+0xAC/+0xB0) via 8298B2B8, clears +0xD8; owner class unmodeled
- 824A7B58/824A8778/824A8E58: same unregister-from-array family as 824A7420 (no named caller in src); skipped
- 824B78E8 (+ 824BC180/824BC1F0/824BE1A8/824BEC28..): RWS (RenderWare Studio) event/runtime code; middleware, skipped
- 824C4470: bounds-checked slot getter (idx<vslot 0x1AC(), &this[0x19A0+idx*0x20]); unmodeled owner
- 824C4728/824C5580/824C5F48: same unmodeled class as 824C4470 (vslots 0x1A8/0x1AC, slot type byte +0x14); skipped
- 82514A78/82514B20: iterate cActivityManager (82DE2338) +0x260 activity list, call vslot 0x18 then 82136E88 on a this+0x114-holding object; virtual-only, owner class not evidenced
- 82517728: sets entity+0x170 LOD clump (RetLODClumpToUse/InitLOD) from +0x98->+0x80; cLODClump not modeled, class owner not evidenced
- 8251E700: prop-class toggle (ToggleMode518950, +0x84C sub-object, +0x8C0 flag, 8234C630 over its contacts); prop owner class (door/dynamic prop) not evidenced
- 8251E7C0/8251EEE0/8251FA20: same prop class as 8251E700 (+0x8C0 flag, vslot 0x260); owner unmodeled
- 82522110: callback on sub-object at prop+0x840 (SetMotionType 2, vslot 0xC, 82257E20); sub-object class unmodeled
- 825254C0/82525FD0/82526F38/825272D8: callbacks on sub-object at prop+0x840 (vec +0x860..0x868, vslots 0x480/0x488); listener class unmodeled
- 825256D8: listener callback (vslots 0x484/0x48C on prop = listener-0x840); +0x840 listener base is shared by hinged (82522110) and prismatic (825254C0) props, owner ambiguous
- 82529FE8: listener callback twin of 82522110 (SetMotionType 2 on prop=listener-0x840, vslot 0xC if flag +0xBB); same unmodeled listener base
- 8252AA20/8252AAA8: callback functor (this unused, r4=listener at door+0x840, calls 82525090, vslot 0 of obj +0x910); functor class unmodeled
- 8252CE70/8252D870/8252DB38: STL list/vector helpers (8252D768 insert, 'list<T> too long'); library code
- 82530290/825302F8: same +0x840 listener-callback functor family (82525090 + vslot 0x28C); skipped
- 82531690: sets 3 light-ref floats (+0x7C..0x88 of objs at +0x964/968/96C) after 82517FF0; likely traffic-light-like prop but class size/members not evidenced
- 82531D18: compiler-unrolled 2-iteration loop (825042B0/82130998 getters, vslot 0xC on +0x20 subobjs); owner not evidenced
- 82679E00 (L"Start %d" XUI screen helper): screen owner file not evidenced (neighbours 82676160 Music, 826731D0 Save); skipped
- 82640FB8/82641080/8263xxxx map-screen helpers: map screen owner file not evidenced; skipped
- 82137270: clears an 88x88 grid of {array ptr, count byte} cells (8 B each) then 5 header fields at +0xF200; called from Dtor_82130FD0 (class unnamed, near cActivityManager); owner not evidenced
82139510: deletes every object in global vector at *82D30F80+0x108 (cNonGameBase list); owner class unevidenced
826091C0: script-glue (vslot3 result -> ExposePushObject); owner unevidenced
82613B00: XUI frontend element (singleton 8268CD00, +0xA0 child vslot 0x6C); owner class unevidenced
82614928 82614D18 826148B8: XUI frontend element family (singleton 8268CD00); owner unevidenced
8244B178: std::deque push_back instantiation (XL player-change event elem, vtbl 820ACF70); STL, owner unevidenced
821D4128 821D8610: STL container instantiations (list insert / allocator push); owner unevidenced
8233B428: crowd ObjectShader_NGD.fx compile helper (caller 8233B2A0 unmodeled); owner unevidenced
823D5660: HUD text-style struct ctor (vtbl 820A7EE4, +0x48 string 'Arial Unicode MS'); class name unevidenced (only LinearFuncs ref)
8252D8F8 8252FB10 8253F4B0 8253FA80 825F9608 825FAB18: STL/library instantiations (list/allocator); owner unevidenced
82134BB0 82134E10 82134F80: activity-manager-adjacent (callers 821309C0/825034C8, std::_Tree erase); owner class unevidenced
82135A48 82136B10: vec3 getter via +0x24 ring link / +0x124 chain (caller 8250FBB8); owner class unevidenced
82168028 82165498: dtor-like with vtbls 8207C81C/C2F0/C840 unreferenced in src; owner unevidenced
82169330 82169BD8 82169DE0 821717A8: no strings/names; owner unevidenced
82352AE8 82352F18 82352FB8: prop-class helpers (vslots 0x46C/0x4F8, +0x480); owner class unevidenced
82369AD0 82362AE8: same prop family (+0x480 member, vslot 0x46C, 8237DAB8); owner unevidenced
826240A8 82624120 82624208 82624300 82624380 826243F8: XUI options-screen helpers (XuiContainerGetItemControl); owner screen unevidenced
82626C88 82626E48 and 82625D48..82626DB8 neighbours: XUI screen/vector helpers; owner unevidenced
82724E28 8273F640 and 8272xxxx-8274xxxx: SpeedTree middleware (lod parse, IdvSpline) + STL; owner files not modeled
824277F8, 82427910: XL search-manager Update/timer class (this+0x168/0x170 timestamps); unmodeled owner, 82418938 has no row
824285C0: STL map lookup + wstring return glue (called by 8264CC08); no evidenced owner
82428C70: stat-row text (cStatistics column table walk + STL iterators, +0x24/+0x28 vector of 0xC entries); unmodeled leaderboard column types
82429090: XL async-op lookup (std::map<u64,...> at +0x40 + weak RefPtr 820ACE50); unmodeled owner
82421510: XL_cSessionSearch tick via secondary base (this-0x6c); task-object (+0x10/+0x11/+0x14/+0x38) fields unmodeled - revisit after modelling session task struct
824292C0: sibling of 82429090 (position-keyed async-op map lookup); unmodeled owner
824294E8: leaderboard stat removal (std::map iterator erase + wstring log, 608 B); defer until map node types modeled
82437C20: cMonitorPlayer::ReadResults - builds cMonitoredPresence copies (virtual-base ctor/vector push_back/ptr release) unmodeled; 82437678 UpdateSubscriptions same family
8243A470: cGamerTile expiry sweep - STL map lower_bound/iterator + RefList loop unmodeled
8243A230: cGamerTile dtor - virtual dtor slot/vtable ordering of cGamerTile not modeled (cUpdate base dtors inlined)
8243B138: session-list notify (list at +8, 0x24-byte key compare, listener vector +0x48) - owner class not evidenced (callers in XL_cSession but this differs)
8243B280/8243B3B0/8243B588-8243C198: Live::cStreamListener family (list iteration 8244BFE8, peer addr) - class unmodeled, no XL_cStreamListener file
8243EE28/8243F3E8: Live dtor with virtual-base thunk (vbtable adjust -0x40) - unmodeled virtual-base layout
8240CB30: input-binding value scaled via powf (+6 flag, +0xc==3, +0x10==2) - owner class not evidenced
8240D270: debug dump via sprintf (2 virtual calls slot 0x24/0x28, 12-byte records) - owner class not evidenced
8241E8A0: XL_cSessionInfo map insert + operator_new (STL map node) - blocked on map modeling
82420528: XL session deque pop/trim (deque iterator + CallVirt0Range) - blocked on deque modeling
8240C948/8240CA58/8240CB30: input axis value scaling (ceil, clamp +-127; +6 flag, +0xc mode 3, +0x10 mode 2) - owner class (control binding value) not evidenced
- 8245F520/8245F670/8245F7C8/8245F998/8245FA70/8245FC20 (HOSTING/CONNECTING/CWNTMANSTATE replay state): owner (cCWNetManager vs base) not evidenced beyond address adjacency; no cCWNetManager.cpp exists
- 8245E1E8/8245E328 (exporterout3b.bin / TextureDictionary.rx2 loaders, called from 826A6168 static-env zone loader): owner file not evidenced
- 82493FF8/82494178/82494348/82494FA8 (TtcRayCast::*): inline profiler-scope (TLS r13 stack + mftb) not modeled; no TtcRayCast owner file
- 82509380/82509508/825097E0/82509C78/8250A060/8250CC40/8250D268 (Stun/Apocalypse/summon console actions near cSummoner.cpp 8250B518): owner/file not proven beyond address adjacency; no cSummoner.cpp exists
- 824E4D10 (cEnvColLoader.cpp, 848 B): allocator virtual calls + unmodeled stream/list subs; deferred
- 82539308/8253E6B8 (arena asset duplicate-id log w/ cStringStream1024; async ReadFile completion): owner file not evidenced / stream ops unmodeled
- 8253D358 (zlib one-shot inflate w/ 64KB stack buffer, caller 825399E8 via cResourceManager): owner file not evidenced
- 825616D0/82561F40/82561788/82561AF8 (cExposeManager container internals: vector erase/list clear/expose entry teardown): STL-heavy, deferred
- 8247C158 (cScalerManager: registers 'setscaler' console cmd via Cmd::cConsoleCommand::Add + vector internals): unmodeled console-command registration
- 8247B738 (cScalerManager dtor: save INI + vector teardown, CEventId dtor): STL/RWS inlines
- 8247C3A8/8247C4C8 (cScalerManager INI save): OpenForWrite called with 4 args (differs from modeled cFile) + vector/string teardown
- 82466AC0/82466BC8 (net chat/text msg senders via cNetCommManager::SendMsgTo; owner class unevidenced, packed byte-msg stack layout)
- 82464210 (CWNet sync-entry scan; unmodeled cCWNetManager structs/globals 82D98EFC,82DE3EA0)
- 825172F0 (cProp::Init-like: cDynamicBody::Init + float clamp consts at 820722CC, MI vtable calls; needs cProp layout)
- 82510690 (cPopulationManager ctor: nested sub-object ctors, global config block 830A5B68 init; unmodeled)
- 82523AA8/82523CF8 (hk constraint-data ctor/creator, vtable 820C0B24; Havok owner unevidenced)
- 825204D8/825236B8 (hinged/sliding prop script-method exposure lists, RotToMax/SlideToMax): need cExposedTarget_* placeholders that live only in migrate-only ScriptMethodExposures.cpp
- 82543460/825433A0 (5-byte savegame record read/write at +8; owner class unevidenced)
- 824E57D8 (shape-type lookup via vtable slot2 ==0x18/0x10; owner unevidenced, callers TtcRayCast)
- 821309C0 (cActivityManager ctor, 752 B: inlined std::set sentinel, slot-array init loops, PersistenceSettings ctor; deferred), 82134D80 (activity sub-list dtor body, vtable 82074D34 unowned)
- 8233B2A0 (crowd/object shader+constants init at 83058B00; vector const inits, 8233B520 helper)
- 82341620 (ambient ped spawn script runner; inlined tracked-ref dtor, owner file of 82340C58 unevidenced)
- 8238CB78 (cGameManager-derived ctor, vtable 820A0600, iMsgPlayerDied; class unevidenced, no callers)
- 8238DD00/8238E4A8/8238E750/8238D4A0 (RollIt-area team/sphere logic using game-state global 82DE27E4 +0x2fe/+0x416; owner class unevidenced)
- 82192520 (agent Init after cMoveAgent_Init with LCG speed/range randomize; intermediate agent class unevidenced)
- 825B0218 (vfx shader-pair compile helper with macro stack buffers via 825B0028/825B0180, virtual +0x14/+0x18 entry names; vfx shader base class unevidenced)
- 8227ECC8-8227FEF8 (music_text.xml XML parser family; no owner file evidenced)
- 82258800 (VoiceSounds.apk header loader into audio globals 82BAE150; 4-arg cFile::Open, owner unevidenced)
- 8241C8F0, 8241CB10, 8241CDF8: XL_cSession async-op starters (virtual-base cUpdate subclasses 820ACF98/820ACFE8 ctor/vtable inline + stack param object); needs unmodeled Live op classes
- 8242B600: leaderboard-writes-canceled STL deque iterator range helper (calls 824487A8); STL internals unmodeled
- 8245F520, 8245F998: HOSTING/CONNECTING state replay reader (82DE3F90 globals, RWS 82537xxx); owner unevidenced
- 82493FF8: TtcRayCast::CastThatRay (inline profiler scope + 82DE3EE8 ray ctx); owner file unevidenced
- 82506610, 82506700: .hrep helicam recorder file-name builders (callers ConsoleCmd_recordhelicam); owner class unevidenced
- 82959520/82959600/8295CF88/82960588/8299C878/829AE2F0/829AE538/829D46D0/829DD3B0/829DE178/829E65C0/829EF498 etc: Havok internal inline-profiler-scope functions (hk timer strings); owner Havok source files unmodeled
- 82200458, 82200680, 82131698: unowned helpers (secondary-base this-adjust / comparator), no caller names
- 82203428: flag-clear helper (+0x64 bits) near cCharacterInterface callers; owner class unevidenced
- 82204338: tick-step catch-up helper (+0xD4/+0xD8), owner unevidenced
- 82208E10: dtor body w/ cMemoryBlock, class unevidenced (vtable 820E5958)
- 82351158 (cGlassWall mesh rebuild), 82351470, 82351B48, 82351F60: VMX128 vertex-buffer math + D3D lock; intrinsics not modelable
- 82352AE8: deleting dtor, vtable 820E5958 (same unnamed class as 82208E10)
- 82352F18, 82350A10, 82351AF8: tiny virtual-slot helpers (slots 0x46C/0x4F8/0x2C4), owner class unevidenced
- 8236ABF8: cProp member (+0x48C) pool Clear (list via item+0x604); pool class unevidenced
- 8235D098: deleting dtor (vtable 8209C354), class unevidenced
- 82144BA0, 82144440, 821449F8: debug scripts menu (vector<string> + FindFirstFile); STL internals
- 82155BB8: cCharacterEntityIF visibility check (672B), depends on todo 82155E58/82163F88/82160698; do after those
- 82160698 (cAiViewPoint::IsVisible), 821607A0: provisional class declared only in cCharacterEntityIF.h; no owner file evidenced
- 82164A50: agent attribute parse (UsePOI/ComputeWith), agent class unevidenced
- 82154428: cCharacterEntityIF prototype-Init variant (sret RetVal, 82398F38/821F28B0); slot/signature unevidenced vs header Init(attr)
- 82159FE0, 82160228, 82150F50, 8215D008/8215D1A0, 82161BE0: deleting dtors / net-role object / raycast helper; classes unevidenced
- 8217A078..8217A480 family: AI StopCondition class ctors/dtors (ReachableStopCondition, SimpleStopCondition via static init); source file path unevidenced
- 82299808: eCharacterStateProfile Lua enum/CreateReadOnly registration with inlined lua stack API + pcall; not modelable
- 822A34E0: cCharacter matrix concat (VMX128 vector math); 822A1C38: needs unmodeled cParticleEffectInstance stop 825E3F38
- 822A3640: needs unmodeled 0xD0-byte stack object (ctor 8213E760/dtor 8213EC88)
- 822A67F8/822A6050: unmodeled hierarchy/stack structs (8213BD00, 823976C8)
- 822A68F0: same unmodeled hierarchy walk as 822A67F8 (8213BD00, 829550C0)
- 822A7890: init of unmodeled object (vec init from 8306F4A0, +0x3EA flags); owner unevidenced
- 822ACF68/822AF8C8: cCharacterController internals using Havok/VMX stack args (829D3580, vmsum3)
- 822B6E60: cCharacterInterface link-pair setter using inline link nodes (vtable 820E5958 unmodeled)
- 822B3B30: VMX128 contact-normal accumulation with 0x1E0 stack struct
- 822B6850: cCharacterInterface ctor (needs member modelling of +0x100..0x150; header has no ctor)
- 822B8628: std::string stack temp (8213BF98/82282AB0)
- 822B76A8: VMX vector normalize + viewcone check
- 8238CB78: ctor of unnamed class (vtable 820A0600) registering iMsgPlayerDied; owner unevidenced
- 82135A48/82134D80: unowned position-getter (caller 8250FBB8) / deleting dtor family
8213BB60: attribute-packet matrix reader (216 B); no owner evidenced, 19 callers declare conflicting return types (Mtx/sEngineMtx/sPointMtx/void*); left todo
8213D000/8213DFF0/8213CCC8/8213CAD8: unnamed pooled-object cluster (callers 8213D0C8, 8213D4D0, 82130318), no owner evidenced; left todo
8213F1A8: ground-probe helper (calls 8248C978, callers AI::FindPositionOnGround/cVehicle::RetGetClearPosition); owner not evidenced; left todo
82173CC8/82173EF8/82176020/82178CA8/82179B20/8217D868: unnamed callers, Lua inline or unmodeled owners; left todo
8219E230/8219FEA0/8219FED8/8219FF20: thin wrappers over unmodeled 821EB298/821EA858 (graph vector helpers); owner not evidenced; left todo
821D3C28/821CAB40/821C21D0: STL vector/list template internals (range virtual-dtor loop, list _Insert, vector tidy); no owner; left todo
82202A80: loads 26 dwords stride 8 from stream into object+0x14 (no callers listed, owner not evidenced); 82201698/82201760: unowned wrappers; left todo
82245DA8/82248EC0/82249090/82249100/82249728/8224ADA0/8224DDC8/82261E68: STL vector _Xlen internals, XM quaternion slerp, unowned math helpers; left todo
822C34C0: dtor body of class behind DeletingDtor_822C3458 (unnamed class, migrate-only file); 82282D48/82282F48 inline Lua; 822D34B8/822E83D8 unowned; left todo
822E9560/822F8B50/822FD338/822E7AE8..822FDF10 small block: unnamed callers, no owner; left todo
822994E0: deleting dtor of unnamed class (pool members at +0x60/+0x3D00/+0x3D30/+0x3DF0, base DtorBody8239AE50); owner not evidenced; left todo

822994E0: cCharacterManager deleting dtor (pools at +0x60/+0x3D00/+0x3D30/+0x3DF0, base DtorBody8239AE50); needs 82316548/82316A00/823163D0/82316900 externs + vtables; deferred8229AF78: walks global list at 82DE4448 (nodes +0xA4/+0x144) matching arg+4 then sets low nibble of node+0x90 under 82D9D8F0+0x32C lock; takes no cCharacterManager fields, owner not evidenced; left todo
8229B0B8 cCharacterManager ctor (multi-vtable, needs 8229E920 base ctor + vtables 8208B82C..); deferred
8229B1E0 cCharacterManager dtor (vtables 8208B280.., 8229EB40 base dtor); deferred
8229B4A8 cCharacter effect-slot update via vslots 0x4E4/4F0/4F8 (unmodeled vtable); deferred
8229CB18 cCharacter-derived ctor (vtables 8208B8A0..); deferred, ctor/dtor run 8229B0B8..8229EB40 needs vtable modeling
822A8ED8 VMX128 local vec + allocator 82D1AEE8 vslot 0x10 + 82956810 (owner unevidenced)
822B08C0 float getter via this+0x200 char (+0x15D4/+0x1534, vslot 0x16C); owner unevidenced
8229CC48/CDE0/D878/D9D8/EB40 cCharacter-family ctors/dtors (vtables 8208Bxxx unmodeled); deferred
822A3640 cCharacter stream write via local 8213E760/EC88 helper (unmodeled); deferred
822A7810 cCharacterController dtor body (vtable 820E5958, 822A8BC8 base); deferred
822A46C0 cCharacter secondary-base (this=char+0x2D0) message handler, vslot 0x134 + cHud::PostMessage; deferred (large)
822A67F8 inlined tree lookup (+0x24 node walk, 8213BD00, 829560C8) unmodeled; deferred
822A7A98 cCharacterController VMX128 save/restore of +0x294 matrices; deferred
822BE400 stack Linear_82297E40 object + vslot 0x14 wrapper; owner unevidenced (822BE range)
822BAC90 position getter (+0x20 obj vslot 0xC, vslot 0x198 Y add, VMX store); owner cCharacterInterface? unproven; deferred
822BB838 builds vec from float3 + 820ED650 const, calls 822B3530 on this+0x540; owner unproven; deferred
8218F840 calls 82A25E38(this[0x68]+0x70) then vslot 0x30; owner unevidenced
821859E8 mesh-index lookup + vslot 0x8 callback (Kynapse-like graph, unmodeled); deferred
82325EC8/82325FB8/82326038/82326280 atomic counter helpers on 82DE25BC with 82743890/98 lock pair; owner unevidenced
82321DA8 std::string uninitialized fill (STL); 823242A8/8233AD70 same family; deferred
82211BE0 array-new of 0x1c-byte elements via cMemoryBlock (STL allocator family); deferred
82221718/82221FF8/822226E0 per-slot table setup via 82DE23D4+0xFB4/0xFC0 tables (owner class unnamed); deferred
8221AC88 rotation angle helper (Mtx::GetAxisAngle on 821858C0 output); owner unevidenced
822144A0 STL map find chain (82248B30/82248E08); deferred
822151D8 identity-matrix ctor of unnamed class (82223780 base init); deferred
82163190 cMemoryBlock allocation wrapper (alignment 0x10, operator-new family); deferred
821DEA10/EA78/EAE8 STL uninitialized_copy of 0x5C-byte vtable objects (vtable 8207FBB4 unnamed); deferred
821E8110 link(+0x4C of arg)->obj vslot 0xB8(this) returns this; owner unevidenced
821D36A0 iostream-style ctor with virtual base (vtables 8207CCDC/8208E090); deferred
821F2838 dtor body with two cVector members + intrusive-link base (820E5958); owner unevidenced
821FEDF8 ctor {u64 id; std::string name}; owner unevidenced
821FAA70/821FAAD8 Lua thunk (lua_tonumber -> callback -> ExposePushObject); script-glue family, migrate-only; deferred
821DF7C8/821DFE58/821E0350 Lua thunks (lua_tostring/toboolean); script-glue family; deferred
821EB128 remove-pointer from bucketed array (+0xC key, 821EB730 count); owner unevidenced; 821D7A30/821D7AA8/821DCCF0/821DE2C0/821E7258/821F2838 same unowned set
8248CFF8 deleting dtor of unnamed class (vtable 82096E80); deferred
ParticleNodeFactoryVariants.cpp is a grab-bag (function-family file, no original path evidence); added 825F6358/6440/66D0/6948/6860/6E70/7180/7408/7788 in S171 by mistake - migrate to per-node owner classes (cParticleEffectNode etc., by vtable 820DAxxx) and do not add more
825F7318/7470/76A0 node fixup family (belongs with ParticleNodeFixup_*, owner unevidenced); deferred
825FFDF8 Lua thunk (script glue); deferred
825F99A8 std::map<string,...>::lower_bound (STL tree); deferred
825E5C40 deleting dtor (vtables 820DAC54/82080E3C, 827101E0 base); deferred
825F2E40 static refcount release (82D99AEC counter, 82D9D66C/70 resource+object); owner unevidenced
825F8DB0 deleting dtor of singleton-like class (vtable 820DA414, clears 82D9D678); owner unevidenced
825F1E88 deleting dtor of node class (vtable 820DB178->820D9E08); unmodeled; deferred
8293FB38..8293FF70 cluster: tagged-pointer (low nibble 1/2/3) struct decoding, Xbox lib internals (8293FA80/F970); owner unevidenced
8294xxxx shader-text emitters (sprintf-based, neighbours live in migrate-only Linear_*): 8294C198/C1E8/C428/C4D8/C540/C9D0/CA28 etc.; no owner file evidenced; deferred
829xxxxx todos (8292F-8295x) are XDK D3D/GPU static-lib internals (cmd-buffer, resource decode); owner unevidenced, skip range
82A00xxx EH funclets (r12-relative thunks) and 82A0xxxx Linear-family helpers: no owner evidenced, skip
82299DF0 cCharacterManager link-char-into-list (inlined 8236AF60 list node insert with stack node vtbl 8207B734; list type unmodeled)
82299358 cCharacterManager registration/ctor-like (388B, calls Linear_8239ADE8; manager ctor unmodeled)
8229B608 cCharacterManager-range 352B: calls 82351AF8/82317E18/822A0350, globals 82DE2638/8306F480 unmodeled
- 824DEBE8: vector<{cParticleEffectInstance*,u16 id}> erase-by-id at 82C62870 (STL erase + refcounted instance release); STL template instance
- 824DDB58: vehicle damage-impact helper filling a ~0x80-byte stack param block for 82375558; param struct unmodeled
- 824D66A0: vehicle death/explode transition; inlines two intrusive weak-ref handle assignments (vtbl 8207B734/820E5958 temporaries at +0xBC4/+0xBD4) — handle template unmodeled
824D0F90: cVehicle dtor with std::string/CEventId members, members unmodeled
824DADD0: cVehicle angle-limit test: VMX normalize/dot + unresolved libm call (acos?) at ADDC
824DD930: cVehicle persistence/health restore; needs cGameBase (no header) + cPersistenceSlot calls
824DFC58: called from many unrelated modules (8219B460, 822DA9E0..), owner not evidenced
824D04E8: cVehicle init (allocs, light pool, controller status) - many unmodeled calls/members
824E1F08 (+824E1E40..824E5C70 range): vehicle subclass using +0x146C; owner class (cLandVehicle vs other subclass) not evidenced
824E9750: struct-return vslot 0xB8 wrapper on +0x2A0 linked object; owner not evidenced
82612130: 'Idle %s' formatter (vslot 8 string getter on r4); owner class not evidenced
82164A50: attribute parser 'UsePOI' (sets +0xD4 byte, 82185C30 ComputeWith); owner class not evidenced
- 824C6FB8: cLandVehicle-secondary-base (this-0x18) event handler with std::string compare; sret/string types unmodeled
- 824C93B8, 824C98A0, 824C9608, 824C9A48, 824C81A0: cLandVehicle light-pool (0x340-stride 82DE2708 pool) helpers; callee signatures unknown
- 824CBAB0, 824CBC20, 824CD388, 824CD500, 824C60A0: cLandVehicle VMX-heavy / truncated decompile, deferred
- 824CB648: cLandVehicle teardown with 82981920/82981678 broadphase calls, args unevidenced
- 82480128 (+ small 8248xxxx stubs): vtable slot of a vehicle base class (820B4574); owner class not evidenced
- 82164A50: attribute "UsePOI" handler; owner class not evidenced
- 829FF004..829FF34C (40 B each): linker/LTCG far-call thunks (r12-relative), no source owner
- 82498390 / 82498600 (cTrajectory): runtime-type queries via DAT globals + VMX distance + stack-struct helper 82498E38; needs type modeling.
- 824E91E8 (cObjectPathPhantom): intrusive-list relink + stack matrix/shape temps; needs list/shape types.
- 826156C0 (cSaveGame): cString temps + session-manager chain; needs cString/GameSessionManager layout.
- 82952838 (3x hkArray-style ctor + "Simulate" name at +0x24, 8294EAC8 reserve): owner class not evidenced (only caller is cPhysicsUniverse 8248E8A8).
- 824C47A8 (BODY lookup via vtbl 0x1EC, 8247F3D8): lives in the unmodeled vehicle base-class range before cLandVehicle; owner not evidenced.
- 82347388 (collision-event handler: walks parent-chain entities via 8213BD00 handles, vslot 0x320 on both; calls from 820B..?): not a damage-manager member; owner not evidenced.
- 823474B0 / 823476D0 / 82348BB8 (cVehicleDamageManager collision-impact handlers): stack damage-event structs, 82317E18 9-arg call with unknown stack temps, VMX; needs event struct modeling.
- 824DDB58 / 824D56D0 / 824DD930: stack event struct for 82375558 (824DDB58); 824D56D0 is 812 B with static RNG init + intrusive-list temps; 824DD930 is a secondary-base thunk (this-0x480) with persistence-set types.
- 823A0890 (SEH-style 82A01110/82A01210 wrapper, unknown types); 823A1060 ctor / 823A1140 / 823A1218 (vtable 820A4158, class tied only to a "CSystemCommands" string - owner/class unproven, no source file); 823A2D20 = implicit cNodeInfo::operator= (documented in cLOD0Resource.cpp).
- 823A1B98/823A1DC8/823A2130/823A2410 (clump draw-list family in 823A1B98..823A2500; owner file not evidenced, large, dcbt + unmodelled globals).
- 822BAF90 (cCharacterMotion.cpp: VMX normalize + atan2 heading, doubleword-swapped copy at +0x140..; needs VMX modelling).
- 8238DD00 (cCharacterInterface.h/GameManager team-list walk; global 82DE27E4 manager layout unmodelled).
- 82391530 (Supply Point debug-name formatter; VMX nearest-point search, owner unevidenced).
- 82395CD0 (CSystemCommands/rwID_CLUMP attribute-cursor scan returning string; CAttributeCursor stack types unmodelled).
- 82160698, 82182FD8, 82504188, 8250FBB8, 821305A0, 822955F8, 8257F008, 821B6A78: owner class of the first argument not evidenced (callee-side helper of foreign class / VMX / stack structs).
- 82513DE8: cOctree-derived ctor (vtable 820bcedc, PopulationManager octree); owner class name not evidenced.
- 825165A8, 82516970: helper on unmodeled container/spawn structs (callers in cPopulationManager); owner of param_1 not evidenced.
- 821427F8, 82140D80, 82144810, 82513CA8: scalar-deleting dtors / spawn helpers; owner class not evidenced.
- 82446780, 82457EC0, 8213F1A8, 82141F48, 8214B590, 821472F8, 8214C940: std/vector shrink, stack-struct or lua-push helpers; owner/hidden-return types not evidenced.
- 82592EF0, 825930A0: countdown-timer tick (vslot 0x14 on expiry, short counter +0x12/+0xE); owner class not evidenced.
- 82594278 (and VehicleController 8259xxxx family: 82594F88, 82596830, 825988B8 callees): class of this-pointer (vslot 0x134, floats at +0x96C..) not evidenced beyond cVehicleController.cpp having only 823982A8/82398F38/82597790.
- 8263FE48, 82640FB8, 82641080, 82612130, 8262E378: XUIFE map-item/pause-screen ctors (virtual-base screens, hidden-return strings); owner class files not yet created/evidenced (8262E378 likely XUIFE_S_R_cPause ctor, needs virtual-base modelling).
- 82200458, 82200198, 82200278 (cBaseMission range): depend on 82200370 (VMX nearest-player distance cache, returns r3+f1); 82201698/82201760 are adjustor thunks of unmodeled derived mission classes.
- 823030D8, 823087C0 (8230xxxx range): no named owner file; neighbours only in migrate-only files.
821320E8: size-accumulator (this+0x38 double, +0x4A count) of an unmodeled class (not cActivityManager); owner unevidenced
82136B10: remove-entry from 0x20-byte table (+0x10/+0x16) + 0x24 table (+8/+0xE) fixup; owner class unevidenced (stand-alone container)
- 8227ECC8..82283000 cAudioMusicText XML track-list parser (owner audiologic/logic/caudiomusictext.cpp, source_paths.txt:664; no src file yet): needs parser class (UTF-8 buffer +0xE8, wstring name +0xB8, pos +0xE0/size +0xE4) and hidden-return string helpers (Linear_8227F938..FD68 calls into it); 82281320 is the error formatter, 82280630/82280940 the expect/skip helpers.
- 82341620 (ambient ped spawn-script runner, called by 82340C58 2148 B ambient-ped spawner): no owner class/file evidenced (populationmanager vs ai/ambientcrimemanager)
- XL_cStatistics.cpp 8242xxxx: 82428C70, 824292C0, 82429090, 824294E8, 82429748, 824298B0, 82428EC0 (inline virtual-base stream build), 8242A2E8..8242BDA0: refptr/map-find/virtual-base tangles; need cStatistics/sLeaderboard class layout.
- 8243B138..8243C198 socket/connection class (recv into cStream at +0x60, socket at +0x14, state +0x10): owner file unevidenced in live/ (xl_u_cmessage.cpp candidate, no string evidence); 8243AB38 cache-expiry map loop needs map iterator type.
- 82445440 (date formatter '%d/%m/%y', caller 82445188 <- 82440940 cAchievementReadQueue.cpp region): owner of the formatter pair unevidenced.
- 82509380/82509508/8250A270/8250CC40: console cheat-command handlers (Stun/Apocalypse/combust/spawn); no owner file evidenced. 82618230/82616728: XUIFE_G_cServer virtual-base ctor/adjusted-this thunks, skipped.
- 8253DBB8 (RESCATENTRY stream writer), 8253E6B8 (file read thread): no owner file evidenced.
- 8238DD00 (cCharacterInterface.h inline, touches GameManager +0x2fe/+0x2ff/+0x410 lists; used by 8238E4A8/8238E750): owning class not evidenced.
- 82391530 (supply-point name lookup, VMX, no owner): skipped.
- 82164A50/82185C30/82165458 (UsePOI/ComputeWith script-attribute parsers): owner class not evidenced.
- 82567280: 8-byte save write at idx*8+0x2c of an unmodelled class (not cTODNotification); owner unknown.
- cTimeOfDay ctor 82565B88 (844 B): inlines unmodelled base chain + multiset sentinel alloc; needs base layouts.
- 8220B870 (cRooftopRaceMission player-leaving handler, 612 B): no cRooftopRaceMission.cpp/layout modelled; needs the mission class + 8220C070/8220C108/8220CA68 helpers.
- cRooftopRaceMission::AddPlayer-like 82209780 (1012 B, owner ai/missionmanager/cRooftopRaceMission.cpp evidenced): needs event-pool 82bacf78 (821E69E0), hash-map insert 8220FA18, weak-ref list node layout and the mission class layout; deferred.
- 8272xxxx SpeedTreeRT parser functions (82722AB0..82726178 etc.): middleware with C++ exceptions and unmodelled BranchInfo/TreeInfo types; no src/middleware/speedtree layout; deferred.
- 8291xxxx-8294xxxx todos (e.g. 8292F840 lazy-init getter): static XDK/CRT library region, no owner file; skipped.
- 8220CDF0 (cRooftopRaceMission checkpoint effect spawn): VMX matrix math (vmsum3fp128) - unmodelled.
- 8220BAD8 (cRooftopRaceMission finish handler, 1048B): float/double args, many unmodelled calls (sub_8220C108, 82211A68).
- 821E8058 / 82341620: owner event class for ' Toucher: ' RetDebugString not evidenced (header-only events, no vtable match); 82341620 ambient-ped spawn script runner caller 82340C58 unowned.
- 8260BC58 (frontend automation log, flag at singleton 835AA6C4+0x328) / 82612130 ('Idle %s' string builder) / 8242B600 (inlined std::list erase): no owner file evidenced.
- 823FC580 (HUD element ctor, 400 x 0x480 slots, EnforcerRatingIcons; 'HUD_cTimer.h' is only the new-site assert): owner class unevidenced.
- 82373DD8 (cExplosionManager ctor, 608B): multi-base layout with 64x0x20E0-byte pool + 250-entry pool; vtables unmodelled.
- 8239EE98 (occlusion.txt loader, caller 82322F28 startup): owner unevidenced.
- 8238B028 (tunnel trigger-zone enable, TZ*Tunnel* names via 826A3D80): no owner file evidenced, unmodelled state at +0x274.
- 82324DC0 (game-mode load/start flow, 684B): dozens of unmodelled globals (82DE25xx/82DE4xxx), owner file unevidenced.
- 8224BC18 (cDamageMorphManager section builder, 604B): float/struct-return, unmodelled morph pool.
- 0x8293E028-0x8296CF38 Havok collide agents (TtrcBox/Cylinder/Triangle/BvShape, LthkBvAgent, LtBvTree, TtListAgent, LtCvxList): no Havok collide source files/classes modelled in src/havok; timer-record macro only. Needs a modelled hkCollide agent family before any can be written.
- 8263FE48 / 82640FB8 / 82641080 (XUI main-map supply-point/crime icon element ctors, 'Button' child lookup): no XUIFE map-screen owner file in src/shared/xuifrontend; needs XUIFE_S_MM_* owner evidence.
- 82258F28 (AudioPlatform routing table builder #2, 808B): heavily unrolled nested-pointer loop; 822562B0 (AudioCore impulse loader, 708B): float output + file/stream path; deferred.
- 82255F60 (AudioCore init: thread + global pool arrays at 82D575B8/82D3B898, 844B): unmodelled global arrays and loop-unrolled init; deferred.
- 82256C00 (AudioCore reverb/impulse setup): float scale args dropped by decompile (0x3f9eb851 = 1.24f?), depends on 822562B0; deferred.
- 8225DFF8 (AudioPlatform async wavebank open into 100-slot table 82D33A30, 752B): unrolled slot search + FNV hash table + overlapped IO; deferred.
- 82202EB8 (cSpawnInfo spawn/ForceSpawn, 1044B; ai/missionmanager/cSpawnInfo.cpp): needs cSpawnInfo layout (+0x18 spawned obj, +0x64 flags), class-typecheck bitset at 8309E218, and 825113B8/82391F58 externs; deferred >600B.
- 823C45D8 (Massive ad-client init: gamertag->settings struct, caller 8266C7D8): struct for 82A99D58 unmodelled; owner file unevidenced.
- 822995B8 ('Civilian1' debug spawner over list at this+0x3D1C, count +0x3D1C): owner class unevidenced.
- 82395CD0 (attribute-packet walker returning a string; finds first non-'rwID_CLUMP' resource name): sibling of 82394600 GenerateName but owner class/file not evidenced beyond address; needs cString hidden-return + resource name lookup.
- 82334C98 (crowdCacheRTW cache entry add): VMX vor128/vaddfp128 on this object.
- 8233B2A0 (crowd object shader init): VMX tail (lvlx/stvx constants), skip.
- 82332600 (crowd car texture load from crowdConcat.ccf): unmodelled stack structs/cMemoryBlock inlines, 664 B; deferred.
- 82201698: secondary-base adjustor thunk (this-0x1c vtbl+0x40), owner unevidenced.
- 82201760: small virt-0x40 + 82200520 forwarder, owner unevidenced.
- 82200458: float return/args dropped by decompile, owner unevidenced.
- 82202AC8: save-stream loop over 0x1a items, args dropped, owner unevidenced.
- 8220B870 (cRooftopRaceMission leaving-player; 612 B): std::string temp + localised string + vtbl 0x7c, deferred (needs string/NotifyCustomEvent modelling).
- 82258800 (VoiceSounds.apk header load): cFile/std::string inlines + unmodelled globals bae45c..bae47c, owner only address-adjacent; deferred.
- 82280DB8 / 822809F8 (cAudioMusicText ReadUntil / Expect; 936/956 B): heavy std::wstring insert/compare/operator+ inlines, deferred; 822806E0 and 8227FC60 done in cAudioMusicText.cpp.
- 82297210: std::list<T>::_Insert instantiation, skip.
- 822BAF90 (cCharacterMotion heading from dir): VMX normalise + atan2 float, skip.
- 822DE1D8: VMX matrix-vector bounds loop, skip. 822A60E8 (cCharacter ctor) done as raw-offset in cCharacter.cpp.
- 8231BC58 / 8231CDB8 / 8231D9D8 / 8231F308 (Memory.cpp hints): std allocator/basic_string instantiations, skip.
- 823DF300 / 823DF3E8 / 823E1600 (HUD box.png / boxglows.png / PercentageBox.png element ctors): owner class unnamed (vtbl 820A8098 family, base ctor 823DEAA8 w/ float pair args), skip.
- 82391530 (supply point name lookup): VMX distance loop, skip.
- 823B8638 / 823B8718 / 823B8810 / 823BADA8 (texture/mesh name parsing: .dds/.ddst/.b_pskn, dif/norm/level): owner file unevidenced (caller 823BB630 not in src), skip.
- 82428EC0 (XL_cStatistics async-op alloc 0x28, virtual-base ctor inline): skip.
- 82429748 (XL leaderboard stat tick; timers +0x70/+0x78): many unmodelled live singletons, 360 B, deferred.
- 82420528 (Live 'Denied' dialog result cleanup): owner unevidenced, skip.
- 82506610 / 82506700 (.hrep log file open for heli-cam record): owner class unevidenced (only caller is ConsoleCmd_recordhelicam), skip.
- 82667238 (XUIFE_S_MM_cServerSelection ctor): virtual-base screen ctor, skip.
- 82605D90 (env block fade/release vs registry 82DE4498+0xA30): function itself has no strings; owner cWorldManager vs cStaticEnvironment unevidenced, 332 B.
- 829B2940 (vehicle-targeting float/VMX search loop): skip. 0x82900000-0x82B00000 remaining todos are Havok (Ttrc/Tthk/TtList/TtRay/ContactMgr) with no owner files.
- 8227F318 (cAudioMusicText entry reader, 1272 B) / 8227FEF8 (1656 B) / 8227ECC8 (1104 B): large string-struct (7-wstring entry at +0..+0xB0) parsers, deferred; ReadTrackList/Expect/ReadUntil/SkipWS/ParseInfoEntry done.
- 82166368 (cTraversalCallback init): VMX distance + float arg, skip.
- 821BF8E0 / 821BFAF0 / 821C57C8 / 821C5A58 (cStandInPatrolRoute text-stream Load/Save): iostream/getline inlines, skip. 821A1B30 cDriveToAgent ctor done.
- 821C0A40 (cNavigationManager graph file open/read, inline cFile): deferred.
- 82164A50 (UsePOI/ComputeWith attribute handler): owner class unevidenced.
8227FEF8 (1656 B, cAudioMusicText tag/attribute reader): needs std::map<wstring,wstring> insert helpers 82282FA8/82186880/82281868 + erase-whitespace string helper unmodelled; defer.
822815C0/82281868/82281B90/82281F20/82282468 (cAudioMusicText std::map<wstring,..> insert/tree internals): unmodelled template internals; skip unless map value type evidenced.
8220F0D0/8220FD28/8220FEB8/8220FFA8 (cRegion vector<cStringc, cAllocator<..,38>> push_back/reserve/construct/destroy): cRegion.h now uses the 38 allocator; template instances not yet mapped/anchored at retail addresses (comdat_map shows only other-allocator cStringc vectors). Needs map anchors before registering.
- 82243978/82243AA8/82243BD0/82243DD0 (cAnimActions, 'Main Animation being set is Invalid' asserts): owner file cAnimActions.cpp but exact method names unevidenced (caller 822435C0); needs sAnimActionArgs + cCharacterAnimation(82219370) modelling.
- 82209508/82209618 (cRooftopRaceMission progress/distance, VMX vmsum3fp + 826A0550/82209D10 helpers) and 8220CDF0: deferred, VMX dot-product code needs a vector-intrinsic recipe.
- 82164A50 (UsePOI/ComputeWith 82185C30 attribute parser): no owner evidenced (not cNavNodeXml; address range 82164xxx).
- 82163AE8 (VMX line-clearance test calling 82494600/AddEstimatedAiTimeForJob): VMX cross-product, owner unevidenced, skip.
- 821448E8 (debug spawn menu 'luafile %s%S' command echo): owner class unevidenced.
- 82341620 (ambient ped spawn script runner, weak link pair; caller 82340C58 todo 2148 B): ambient spawner class unmodelled.
- 82245DA8 (cStateAnimActions-like, picks 0xB55-57 from anim+0x3C, Play82219C80): owner class not evidenced (neighbours are cProfileData*).
- 8221BE08 (cCharacterAnimation track-set helper using 82215278 on 0xB0-stride tracks): track struct unmodeled.
- 822226E0/82221FF8/82221718..: owner unevidenced (DAT_82de23d4 globals block / unmodeled); 82248EC0,82249090,82249100,82249728,82249BD8: STL instantiations, no owner.
82530198 owner unproven (address-adjacent to cAgencyGaragePlatform only; +0x8D0 tick increment, calls 82524028)
- 8256EE28 (subtitle parser error reporter, ST_cFile.cpp owner): needs the parser class layout (reader at +0x20/+0x24, filename ptr at +0) and wide cString::Format; not modeled yet. Range 82540000-82600000 small todo functions are otherwise unnamed STL/ctor/savegame helpers with no evidenced owner.
82640FB8 and 82641080 (XUI MainMap SupplyPoint screen helpers): owner class not evidenced, whole 8263xxxx-8264xxxx frontend screen unmodelled
- 8238B028 (cGameManager::Virtual_118, owner cGameManager.cpp by vtable +0x118 slot): needs the 82DE44F4 zone-registry object type (826A3D80 FNV lookup by name -> object with sret vslot +0x34) for the TZ*Tunnel* calls; not modeled.
- 823893E8 (cGameManager::Virtual_110 slot), 8238DD00/8238E750/8238DE98/8238F4A8 (cJammerGame/cRollIt team-score helpers on 82DE2674+0x2c0/0x2c4/0x274): team/score sub-objects unmodeled, owner class per function unproven.
- 82394FE8: byte-identical twin of cGameBase::cGameBase (82395168) in another TU; no distinct owner/name evidenced.
- 82391210/823912D8 (save/load of a 0xa38-array object): owner is the TeleporterDoor slot-table class (MarkSlot neighbours), file off-limits this pass; 82391530 ("Supply Point %d") owner is the 8263xxxx frontend screen, unmodelled.
- 82386740/82386828/82386BE8: std::vector<cLexer::LexState> instantiations, skipped.
- cGameManager 8238AC10 (Virtual_164, 532 B): two stack temporaries via 8213C980/82710498 (list iterator types) + unmodelled sub_822A30D8/82510C60/82629C48 types unknown; left todo.
- cGameManager 8238BF88/8238A690/8238A3C8/8238A1E0/82389AE0: owner not evidenced as cGameManager (8238A3C8 called from 8266D000 packageinfo/Agents.txt loader; 82389AE0 agent/character-model table; 8238A690 cFile text-line reader); left todo until owner class file found.
- nbr sweep (0x82400000-0x82540000, 0x822A0000-0x82320000): neighbour-class todo fns (cPickup ctor 824EFD98, cRagdollManager dtor 822D0C18, cCarDamageProfile dtor 824B1A38, cStaticBody 824818D0, 82480128, 824EB550, 8252B018, 82530290, 8251B0F8) need unmodelled bases/members or have no evidenced owner; left todo.
- 8218A6E8 (172 B, +0xD4 list/dtor): object has +0xD4 so it is not cAnimationFinishedEvent (0x48 B); owner unevidenced; 821870C8/82168028/82150F50/82140D80 likewise unowned deleting-dtors; 8213EEA8, 826A4198 (profiling loop), 821366D0 (cOctree, VMX), 82173648 unresolved.
82A04F30: owner not evidenced (ShareBrainAction property string only; class unknown)
- nbr2 sweep (82000000-82100000: no todo hits; 82A50000-82C00000): 82A6F250/82A6F308 are Kynapse middleware callback thunks (DAT_82d2b034/82d2b03c), not cAiKynapseHandle members; 82B1C078 is a dynamic initializer of a multi-base global (cGlassWall-like, 83069df0 block) needing unmodeled vtables; 82A592B0/82A68478/82AB4xxx/82B411C0/82B653B0 neighbours are library/STL/initializer, no evidenced owner; left todo.
