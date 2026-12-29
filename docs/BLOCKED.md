# Blocked functions and open regressions
One line per blocker: what it needs. Delete a line once it is resolved. `HANDOFF.md` holds only the current session's status and next step.

## Regressions

## Script
- 825649E0..82564F98 Lua glue/expose helpers: owner file unknown (`CreateReadOnly` 82564E10, enum setter 82564F98 with 38 callers).
- `cScriptManager` ctor 8255E348: needs the class layout (uses a vector<cStringc> push_back at 825633C0).
- `OnEndPlay` `8255FBF0` + `82561F40` + dtors `82560628`/`82561A68`; `82561268`; `cScriptManager` callstack dump `8255FF30`/`82560008`/`825604B0`.
- `8217xxxx` Lua glue thunks.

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
- cAIEventManager (RuffKing PDB AI/Event/cAIEventManager.h names; retail size 0x2208, MakeNew-like 821E5988, ctor 821E59D0, dtor body 821E5DA0 via deleting 821E5CC8, Update = primary slot +0x10 821E6488, Unsubscribe 821E5F20, RemoveEvent-like 821E6800): blocked on bases. +0x00 an unknown 8-byte base (ctor vtable 8207B8E4 with pure +0x14, dtor base vtable 8207CAEC, shared by many AI classes 82142728..821AA488), Network::cNetRoleObject at +0x08, an unknown 8-byte base at +0x60 (vtable 820E5958, +0x64 = 0). Then m_lEvents sentinel cAIEvent +0x68, m_nEventQueueSize +0xA8, 141 cAIEventSubscription (0x3C, vtable 82080C6C) at +0xAC, pending +0x21B8, current subscription +0x21F4, current event +0x21F8, flags +0x21FC..+0x21FE, frame end time +0x2200 (from 82BAC938). Subclass ctors 8213FFB0 (AIE_OBJECT_APPROACHING, RetObject/RetInstigator), 821401A8 (0x29), 82140298, 82140388..82140638 (AIE_FRIENDLY_FIRE..AIE_ENEMY_DETECTED): class names unknown (CD2's are stand-ins).
- `cProximityCheck` update 82172E28 (called by 821472F8): posts AIE_TARGET_IN_PROXIMITY / AIE_TARGET_NOT_IN_PROXIMITY through an unnamed 0x44-byte cAIEvent subclass (vtables 8207B740 / 8207B764, check ID at +0x40, script method HasProximityCheckID 82172C38, registration 82BAB32C) via the event pool 82BACF90 and Post 82140A40: needs cAIEventManager.
- Subtitle module 8256A590..8256F640: almost no names (only file names); ST_cInterface = vptr 820CA434 + cConsoleCommand +0x04 + std::set<ctrl*> +0x24 + object +0x30 (map<wstring,?> plus D:\local\<lang>\Subtitle.xzp load).
- Base vtable 8207CAEC (dtor-only base 82176020; subclass ctors e.g. 8217A078 = named static-init instances ReachableStopCondition 82AFD400/SimpleStopCondition 82B50C00): derived layout name char[0x100] at +4, callback ptr +0x104, registry index +0x108 (82183218 presence check, 8217AEA0 registry, count at +0x40 minus 1). Class name unknown (no PDB/CD2 hit for StopCondition): leave todo.
- AILib SpawnNPCWithScript 82141DE8 / SpawnNPCAtNamedLocationWithScript 82141E48 need the cNonGameBase -> cScriptHost (+0x20) conversion; SpawnNPCIntoVehicle 82141EA8 needs 8213C980, 822B74A8 and vcalls +0x150/+0x178 of the character. (SpawnNPC, ...WithMatrix, ...AtNamedLocation are written.)
- cCharacterEntityIF.h / cMission.h use user-approved FILLER arrays (0xA90 / 0xD0) because their base chains are unmodelled; replace with real fields when cCharacterInterface..cCharacterEntityIF (0x150..0xAB0) and cBaseMission..cMission are modelled.
- Audio profiles (82263xxx MakeNews, cAudioBaseProfile 8226F168..8226F7A0): 4-vtable multiple inheritance, base ctor 8226F450, helper string/hash container 8270xxxx (8270E378/8270FD48/82710028/827101E0) unmodelled. Model the 8270xxxx container + cAudioBaseProfile first.
- cTimeOfDay (82565B88 ctor, 82566188, 82566D00, 82566E28/82566F20 = post AIE_TODDAWN/AIE_TODDUSK, 825665D8 attr handler): need cSmallBlockAllocator.h (alloc 82140960, free 821409C0, instances 82BACF90), cAIEventManager::Post 82140A40 (+0x84 list, +0xA8 count), cTimeOfDay base chain. Write the allocator + Post first.
- HUD_cConfig.cpp 82404E18..82405690: string-keyed map getters; need cConfig/value classes, no reference in CD2.
- S96 8217AA80 decoded: std::list<record> (proxy +0, head +4, size +8), node {next, prev, value@+8}; value {vptr, sdp(+4..0x14: ptr at +0x10 = key, compared with target+0x20), float}. Find = linear by key. Insert 8217A930 (list +0xBC8, record built by 8213F8F8) and merge-or-push-front 8217AAE0 (lists +0xBDC/+0xBF0; vcall slot 2 merges, then splice to front). Lists live at +0xBA8/+0xBC8/+0xBDC/+0xBF0 of the member's entity, a class PAST cCharacterEntityIF (size 0xAB0), likely cNPC/cCharacter, unmodelled: model that class first.
- S97 cTeam SetLeader 8216E910, AddEnemy 8216E9A0 (via cEnemyInfo 8216B380 SetStatus-like), AddEnemyWithPosition: post unnamed cAIEvent subclasses (event IDs 0x56/0x54, vtables 8207B710/8207B6C8, deleting dtors 82516C80/82484658); name/model the cAIEvent subclass family first. IsAnyoneWithinActivityVolume 8216DAC8: 82136200(mgr+0x120, pos) walks volume pointers at +0x140 (count byte +0x148) of the object at cActivityManager+0x120, which contradicts the PROVISIONAL cPersistenceController[2] at +0x120 in cActivityManager.h; fix that layout first.
- S98 cMemberInfo dtor 8216BD30 / 8216BF20 / 8216BEA0 / 8216BB80: go through the owner's cAiTargetStack (cAiPlayer +0x994): find 821F2BB8 (target list begin/end +0x28/+0x2C, key = cAiTargetInfo slot +0x4C RetTarget) and 821F2EE8 (add target); then counters cAiTargetInfo +0x9A/+0xAA. Model cAiTargetStack's list first.
- S98 cAiTargetInfo: CanLeanOverWall 821F17C0 needs 82159258 (cCharacterEntityIF, arg pRooftopInfo + Vec3); CanUseVehicle 821F1260 needs vehicle +0xC40/+0xBC internals; Update 821EE1A0, Calc*Info 821EFDC0/821EFED8/821F01E0/821F0480/821F0998/821F0E70, slot +0x54 821EE4A8 still todo (now declared in cAiTargetInfo.h).
- S99 cAiTargetInfo: CalcFacingTargetInfo 821EFDC0 calls two unnamed helpers: 82186568 (leaf, no .pdata, owner unknown; true when two Vec3s match in x and z within 0.0001, float arg ignored) and 821F4E18 (returns {sinf(a), cosf(a)} as an 8-byte pair; RuffKing Vec2 is 16 bytes, so not Vec2). Name both first. CalcTargetPrimaryFireInfo 821EFED8 (and secondary/throw 821F01E0/821F0480) need the owner's weapon (character +0x18A0 via owner +0x124 - 0x20) and its vtable +0x3AC..+0x3BC. UpdateTargetVisibilityInfo 821EE4A8 and Update{Target*Fire,Throw,InventoryWeapon,AreaWeapon,AreaVehicle,DangerousObject}Info 821EEBD8..821EFB00 are time-sliced through 82A13D68 / 82178CA8(slot, 82DE2368+0x1F0, owner +0x9D4) / 82A13468: model that scheduler first. Events 0x32/0x33 (vtables 82081CE4/82081D08) and 0x4A..0x4D (vtables 82081FFC/82082020/82082044/82082068) still need event classes; the fire/throw updaters' events are not checked yet.
- S100 cMemberInfo: OnEnemyAdded/OnEnemyRemoved done (cCharacterEntityIF == cGameBase start; m_TargetStack +0x994; RetTarget returns cScriptHost*). Ctor 8216BB80 and dtor 8216BD30 call the member's slot +0x1C4 (SetTeam-like, (team)/(0)) on the unmodelled character vtable; the +0x40 qword is unnamed. cTeam.cpp IsVisible/RetNumberOfMembersWhoCanSeeEntity cast m_pEntity - 0x20 to cCharacterEntityIF, which now looks 0x20 off (cMemberInfo shows the entity IS the cGameBase): recheck against 8216D9A8. cAiTargetStack tick 821F29E0 needs the static counter 82DE23AC (name unknown); AddTarget 821F2EE8 needs cAiTargetObjectInfo/CharacterInfo ctors 821F5A40/821F4FE8 (object ctor stores a cScriptHost* target, character ctor converts its target +0x20).
- S101 cAiTargetInfo::UpdateTargetVisibilityInfo 821EE4A8: time-sliced through the unnamed singleton 82A13D68 (0x54 bytes, ctor 82A13778) with 82178CA8/82A13468 and cAiManager +0x1F0; posts AIE_TARGET_APPEARED/DISAPPEARED (event vtables 82081CE4/82081D08, slot +0x04 821EBDD0/821EBDE0). CalcFacingTargetInfo 821EFDC0 needs no-pdata vector compare 82186568, legacy GetDegrees2A0 8213EF28 and heading->direction 821F4E18 (unnamed).
- S102 AiTargetingScalars: exposure 821F3610 and the script thunks 821F4788..821F4C68 need the cFunctorFactory.h functor templates (functor vtables 820A50DC/82082134/82082138). No-pdata 821F39E8 (vector-reg args, reads a scalar set's +0x190) not identified. 82BA9090 is g_fMinusOne (defined in cDebugConsoleCommands3.cpp; HandSmall18 still externs it as g_82BA9090).
- S102 cAmbientCrimeManager (cNonGameBase, ctor 821F7C80/dtor 821F7E20, static lists at 82E03CA0): exposure 821F77D0 blocked on cFunctorFactory; SetHasEnded 821F83E8 and RetInstanceInfo 821F84C0 declared only (need the record list type, 821F9EA8 list<T>). Record creators 821F8290 (0x54 cAmbientCrimeInstanceInfo) and 821F8318 (0x50 cAmbientCrimeInstance) need the list push_backs 821F98C0/821F9DC8. Instance vtable slot +0x04 821F7010 and +0x0C 821E3748 (folded) not written; instance exposure 821F7128 blocked on cFunctorFactory.
- S103 missions: cBaseMission (0x80) has bases at +0x1C (unnamed 8-byte state object, vtable 82082440: dtor 821F6E40, SetState 821F6EC8 "SetTarget", OnEnter/OnExit slots +8/+C) and +0x24 (cRegisteredClass-like, vtable 82083E20); ctor 821FF868, cMission ctor 82201230. Mission factories 821FFB68.. are cMissionManager methods (vector at +0x2C). Base class name needed first.
- S104 (ctor 821F7C80 now functional as cAmbientCrimeManager_ConstructBody) cAmbientCrimeManager dtor 821F7E20 / spawn check 821F8848: class is cNonGameBase + m_n100; its cNetRoleObject vtable (820828EC) overrides slot +0x04 (empty) and +0x0C with 821F8DB0, a checksum accumulator (adds container sizes into +0x38, bumps +0x4A) that doesn't fit Burn's slot name OnEnterNetRoleSimulated. 821F8848 also needs 82136200 (cPersistenceController test, this = cActivityManager+0x120). NewType's inlined cSafeDeletable ctor stays out of line in ours (bl).
- S105 cAIInterestingObjectManager (cScriptHost base, ~0xBC0 bytes, singleton 82DE23BC, only +0x23C/+0x23E modelled): ctor 821FB308 / dtor 821FB518 need a pool at +0x250 (vtable 82082FB0, 0x40 x 0x1C) and 16 cSafeDeletablePointer-like entries at +0xA70, cRandGen at +0x244; 821FC060 (reaction pick) calls character vslots +0x1A8/+0x1AC; 821FD5B0 iterates a spatial query (82A17240/82A16D00, cAiManager 82DE2368+0x1C0) and needs 821FD700. cStaticInterestingObject RetScriptPosition 821FB158 reads +0xA0 (needs its RWS bases at +0x40/+0x58). cDynamicInterestingObject exposure 821FD308 blocked on cFunctorFactory.
- 821E61C0 (cAIEventManager::ProcessSubscription, RuffKing name) / 821E6488 (Update): need the timer API 82A13D68/82A12A98/82A12AF8/82A12B70/82A13020/82A13318/82A135F8 and replay mode 82DE3F90 + script VM 82DE403C layouts.
- S107 cAIEvent::RetDebugString 821E5610 (+ overrides 821E57B0/821E5840/821E7D50/821E8058): needs the class-membership virtual at slot +4 of cScriptHost's +0x14 subobject (checked against g_pClass_cNonGameBase 830747C8 / g_pClass_cAiTargetInfo 82DFB478) and cString append helpers 821E8CD8/821E8D28/82185618.
- S107 AI time-budget singleton: getter 82A13D68 (lazy new 0x54, ctor 82A13778, instance 82D1FF10, 90 callers incl. the cAiPlayer OnNPC* script callbacks 8214E260..8214E668 which also add a constant to float 82D1FF20). No class name found in RuffKing/CD2; callers' strings (82144440 "Total Estimated Time", 82146A98) may name it.
- S110 cEnemyInfo ctor 8216AD88 / SetStatus 8216B380 / cTeam::AddEnemyWithPosition 8216EA30: each ends with a g_pHud (82DE40A8) message post 8258D0F0 ({0x6C, entity}) when ((cTeam+0x1C)->+0x64 == 1, status 4, entity +0x124's owner byte +0x234D bit 7). cTeam +0x1C is dereferenced as a pointer here (header calls it int m_nTeamSide), the HUD class isn't modelled, and SetStatus / AddEnemyWithPosition also post 0x50-byte AIE_TEAM_ENEMY_STATUS_CHANGED / AIE_TEAM_ENEMY_ADDED events (vtables 8207B6C8 / 8207B638, cSafeDeletablePointer<cGameBase> at +0x40, shared deleting dtor 82484658).
- S110 cMemberInfo ctor 8216BB80 (cMemberInfo(cTeam*, cGameBase*): +0x34 team, +0x40 = 820ED4C0 double, then entity vslot +0x1C4(team), then OnEnemyAdded per enemy) / dtor 8216BD30: entity (cGameBase) vtable slots +0x1C4 (team setter?) and +0x1C8 (team getter, compared with the team in AddEnemyWithPosition) aren't modelled or named (no CD2/trail hit).
  Same blocker: cTeam 8216D820 (IsA(cAiPlayer) && entity vslot +0x1C8 == this; caller 82170928).
- S111 cTeam OnEvent override 82170928 (vslot +0x08): needs 821501A8, 8216D8B0 (no .pdata), blocked 8216D820 and entity vslot +0xC4; its helpers 82170190 OnNPCInFriendlyFire / 82170410 OnNPCAttacked / 821702E8 / 82170538 need the S107 time-budget singleton 82A13D68 and 0x60-byte NPC events with out-of-line ctors 82140388 / 82140568.
- S112 cTeamManager team update 82171570 (cAiManager::Update 821472F8 calls it: deletes m_bDestroy teams, else runs 8216B518 on each cEnemyInfo and clears +0xBE): needs 8216B518 (cEnemyInfo visibility update: entity vslots +0xC4/+0xBC/+0x0C, posts 0x50-byte team events 0x52/0x53 with vtables 8207B680/8207B6A4). 821714E0 (removes an entity from every team's enemy list via 8216F338 + RemoveEnemy) and 8216F338 (no .pdata, enemy-list contains) have no name evidence.
- S113 8214B868 is vslot +0x18 of vtable 8207BB20 (ctor 8214A900, dtor 8214ACE8; base vtable 8207BAE8, ctor 821540B0, base slot 821544E8): takes a cAiPlayer, calls its vslot +0x68, team(+0xAE8)->RemoveEntity, UnsubscribeFromEvents, ReleaseOwnedVehicle, then the base slot. No class-name evidence for the owner (spawns cAiPlayers via GOM in 8214B590).
- S113 cEnemyInfo::SetStatus 8216B380: status 5 stamps m_fLastSeenTime from game time 83071084, clears team +0xBE, sets +0xC8, posts cTeamEnemyStatusChangedEvent (pool alloc 82140960). Blocked on the tail: team +0x1C pointer ->+0x64 == 1 and status 4 reads entity +0x124 (less 0x20) byte +0x234D bit 7, then 8258D0F0(*82DE40A8, {0x6C, 0}) (96 callers, unnamed). Same sink blocks cEnemyInfo ctor? 8216AD88 and AddEnemyWithPosition 8216EA30. cMemberInfo ctor 8216BB80 needs entity vslot +0x1C4.
- 82442800 cAchievementAndLeaderBoardInfoHandler::MakeNew: ctor calls XL_U_cSingleton<?>::GetInstance (82211A68; 0x15F8-byte cUpdate-derived singleton, ctor 82440D38, vtable 820AC94C) whose class is unnamed (S117).
- S118 cGameBase prototype ctor 82397BB0 (10 MakeNews: cTargetMarker 821F25D8, cPhantomBody, cAITrigger, cCharacterPickup, MakeNew_8239DCA0...; vtable 820A188C): needs 82711D98 (attribute block lookup, also called by cObjectPrototype's ctor, arg string 820848D8; result at +0x80) and 82397C80 (540-byte ctor of a +0x70 member: model/anim resource names "RX2"/"proptd"/".anm"), both unnamed. +0x84..+0x90 = float 82C3E5A4, +0xA0..+0xC4 = 82C3E5A8 (byte-counted loop of 10).
- S123 cTeam::AddEnemyWithPosition 8216EA30: first calls cGameBase virtual +0x1C8 (returns the entity's team; compared with this), but cGameBase's vtable is modeled only to +0x108. Rest is known: FindEnemyInfo, SetStatus 8216B380, RetNumberOfMembersAssignedToEnemy, CanReplaceEnemy, cEnemyInfo ctor 8216AD88 (cTeam*, cGameBase*, const Vec3& built from xyz, int nStatus, unsigned nOrder = m_nUnknownC4++), new(0x90, 0x26, cTeam.cpp, 0x3C2), AllocateInline event 0x50.
- S123 cTeam OnNPCInFriendlyFire 82170190 / OnNPCHeardSuspiciousSound 821702E8 / OnNPCAttacked 82170410 / OnNPCDetectedEnemy 82170538 (script posters): each charges an AI time budget: GetInstance 82A13D68 (singleton at 82D1FF10, 0x54 bytes, ctor 82A13778; the 'Total/Estimated Time' debug page 82144440 reads it) then a static float at 82D1FF20 += a constant. The singleton class is unmodeled (only grab-bag stand-ins exist).
- S124 821716C8..82171AA0 (between cTeamManager.cpp and sAiTimer): a cubic Hermite curve (4 Vec4s at this+0x10 p0/p1/t0/t1; 821716C8 Eval(t, Vec4* out), 82171960 builds a Mtx from position + normalized tangent with up 8306F4A0). No name/file evidence (no vtable, no strings, no Burn/CD2 hit); callers 821B8808/821B84D0/82515D90/82136118.
- S124 8216A3B0/8216A460/8216A510 are helpers of the unmodelled traversal-service code (callers 82169F98/82169F38, near script Traverse/Cancel/EvaluatePosition). 8216A698/8216A700 and 8216A788/8216A7F0 are new(0x58)+deleting-dtor pairs (vtables 8207C4E0 / 8207B5C8) over unnamed 82A4xxxx/82A2xxxx bases (82A44948, Linear_82A20960); 8216A700 clears 82DE2368->+0x1C4. No class names.
- S124 UPDATE: cGameBase vslot +0x1C8 is `RetTeam` (script thunk 821848D8; slots +0x10C..+0x1C4 now placeholders in cGameBase.h). 8216D820 IsEntityMemberOfTeam MATCHED; the +0x1C8 part of the S110/S112/S123 blockers above (8216EA30, 821714D0, 82170928) is resolved. Note: IsA on a cGameBase must be `static_cast<Fun_Runtime::cRegisteredClass*>`, not via cScriptHost (extra addi).
- S124 821735F0 (new 8-byte object, vtable 8207B5B4, +4=0; allocator 82185520) and its slot +0x0C 82173648 (filter: StoreFloatFromFn, 82DE2368->+0x158->+0x50 table, 821C9170): unnamed functor class next to cDangerousObjectManager; no name evidence.
- XUIFE_G_cGameWorld.cpp: 82613CC8 (DynamicEntity attr parser, 1112 bytes), 82614228/82614298/82614300 need the XUIFE_U_cSingleton (8268CD00), string member +0x1A4/+0x1A4.. and the cMemoryBlock/Mtx-copy model; DynamicEntity layout only models +0x1C4 clump so far. 826141A0 TermClump is functional only (160/136): ours caches m_pClump in r30 across the calls (retail reloads 0x170(r31)), forcing a helper prologue with frame 0x70 vs retail 0x60.
- PartNameStatics.cpp StaticInit_PartNames_* loop anchor (+0xbc vs retail +0xac): tried store reorder, char* base, nested str struct, std::wstring placement-new — all fail; anchor follows last 32-bit store. diff tool hides d-form displacement diffs.
- cMission/cBaseMission MAP (S131, from retail ctors): cMission ctor=82201230 (calls cBaseMission ctor 821FF868; vtables 0:82083E28, +0x14:82083E6C(cRegisteredClass), +0x1C:82083E74, +0x24:82083F20 [slot0..: 82201650,82201698,..OnLoad 822018A8,OnSave 82201908,..]; cString@0x80 (from const char*), byte@0x9C, +0xA0=0, +0xA4=arg, +0xA8=0, floats 0xAC/0xB0, +0xB4, vector@0xB8 (begin 0xBC), +0xC8=0). cBaseMission vtable 82083DC8 ctor 821FF868, size 0x80, vtables +0:82083DC8 +0x14:82083DFC +0x1C:82083E04 +0x24:82083E20. cBaseMission(821FEFF0)=other ctor w/ vtable 82083E90 (hmm: separate class). 0x70-byte object built by 82202B30 is a spawn-info (cInfo@0x14, matrix@0x20, flags@0x64), added via vector at cMission+0xB8 by AddSpawnInfo 82201E78. CD2 layout (0x3C0) is NOT applicable.
- 82264340 (script PlayVocal-like, Vec3 by value + int): callee 8227C3F0 (VMX-heavy, 1792 B) unmodelled; 822643B0/82264478/82264568 are done.
- 82147E00/82147EB8/82148040/821485F8 (script SpawnAiVehicle*): need 821478E0/82147A00/82148770 and cAiManager vehicle tables; deferred.
82208908/82208A50 cRooftopRaceMission InitRace/TermRace: unmodeled 0x44-byte tracker object (two strings), registry at 82DE23CC+0x4B20 (821EB298)
- 821698C8/821699F0/82169D28 (script Traverse/Cancel/EvaluatePosition): cTraversalService request class (ctor 82168888, 0x440) and its deque (82174730/82175848) unmodeled.
825044F8 GatherNearestObjects / 824D9660 RetGetClearPosition: owner classes unmodeled (members at +0x1658; helpers 821F3AF0/8213F1A8)
- 821EFED8/821F01E0/821F0480 (CalcTarget Primary/Secondary/Throw): unmodelled weapon vtable slots.
- Update*Info time-budget functions: singleton behind 82A13D68 unmodelled. 822D8CA0 (CanCarry): unmodelled +0x34 interface, slot 0x3D0. 82605F08 (IsCollisionLoadedAt): template tree query 82136C90.
- 8220EA20/8220E788 (cCheckPointMission): manager 82DE3F3C unmodelled. 824394B0 (Live::cStorage ctor: two sentinel-node lists at +0xC/+0x18 via cAllocator 82454930/824549C8, wstrings +0x5C/+0x94, +0x28=0x400; container types unmodelled). 825B9F60 (cGlobalLight ctor/reset).
- 2026-12-11: HandleAttributes 825896E0/82585560/825449B8/825DA358 (unmodeled profile tables); 82605F08 (tree-query template); 822D8CA0, 826A2110 (cGameBase+0x34 IsA interface); 821EF778 (4 unnamed callees); 821F6838, 82298CF0 (unknown class / inventory list); 825B9F60 (cGlobalLight ctor/reset).
- 2026-12-11: script methods with unmodeled owners/helpers: 821F1260 (cGameBase+0x34 IsA, 822B75C0, 821A93A0); 821FB870 (custom hash container, node alloc 821FDE48); 821F91B8 (unnamed singletons 821FA2D0/821FA3D8); 82147E00 (spawner 821478E0, 821858C0); 82292770 (owner unknown, VMX matrix).
InitRace 82208908 (cRooftopRaceMission), mission OnGuardAlerted/OnKilled/OnFinaleMissionCompleted, TestSound(ByName): need unmodelled HUD/audio/mission types.
- 826A3180 cPopulationZone::MakeNew: calls unnamed 826A4820 (zone creation on the manager at 82DE44F8).
- 24 XUI header inlines are functional only: build skips CIL-module symbols (work/xuicmp.py shows 19 identical to retail); needs a tools/ objdiff_map entry, user's call.
- 24 XUI header inlines are functional only: build skips CIL-module symbols (work/xuicmp.py shows 19 identical to retail); needs a tools/ objdiff_map entry, user's call.
- Xui CXuiClassBase<T> Create/DestroyInstance todos (12): element classes lack member ctors/dtors (retail calls ??_G, e.g. 826DD6D0).
- 2026-12-11 cVoAProfile 82585560 (helpers 82585D08/82586170/8258D748/8258D7D0 unnamed, entry struct unmodelled) and cStaticInterestingObject 821FCE88 (8213BB60 unnamed, nested blocks + manager globals): handlers deferred.
- Script AddTargetPosition 82168E50 (table 821682E0): owner class unmodelled; inline push of {vec4, cSafeDeletablePointer} into a 1-element fixed vector at this+0x3A0.
- 825361D0-82537xxx replay family (cReplayBinIn/BinOut/IndentedOutput): no member-name evidence in CD2/pdb_refs, cFile/ReadFile callees unmodeled; revisit if names found (825376D8 done in cReplayIndentedOuptut.cpp)
- 82272AD0 cAudioEngineProfile ctor: needs unmodelled sub_8213BFF8 string init, AudioPlatform helpers 82258948/82258F28; skipped (S170)
- cProfileData*/cAnimationProfile handlers (8223B6B0, 82213E88, ...): need std::map<int,...>::operator[] 82248B30 + setters 82214A80/82214AE8 (animation profile module unmodelled); skipped (S170)
- 8238E390 zone base attribute handler (shared by cJammerZone/cRollItGoalZone): base class unnamed + 8213BB60 matrix reader unmodelled; skipped (S170)
825B6F48 cTracers handler: std::vector<0x50> helpers 825FA438/8239D8F8/825F5CD0 unmodelled
- 825D9E58 cVFXSurfaceProfile::HandleAttributes: cString helpers 8213C638/8213BFF8 + 825F55A8, global 0x68-byte record table.
- 82271E60 cAudioEmitterProfile::HandleAttributes (1864 B): sscanf/alloc sub-modules 82381650/82258948/82258F28/82259250/8224EF40 unmodelled; skipped.
82498170 cTrajectory: constructor (not handler), class unmodelled, base 8298C6C8 unmodelled
82133618 cSpawnPoint handler: 1892B, unmodelled singletons/RTTI checks, 823925C0/8239E560/821305A0
825BBFA0 cLightData handler: 2908B, 822834D0 vector reader + Mtx::RotateSet + 825B9CE8
82492448 cPhysicsUniverse handler: VMX gravity vector store at 830987F0, 8298D768, 8248E8A8
- 821E3508 cAIAnimEventProfile / 82213E88 cAnimationProfile handlers: resource-handle ops 827101E0/82710028/8270FD48/827102D0 unmodelled.
- 823649D0 cShrapnelGrenade::HandleAttributes: builds a name lookup via unmodeled 8270FD48/82710028 + RWS::_SendMsg message struct.
- 82213E88 cAnimationProfile::HandleAttributes: script message lookup by name (8270FD48/_SendMsg/LinkMsgToEventHandler) not modeled.
- 824EBA10 cWaterZone init (not an attribute parser): needs the water phantom shape class (vtable 820B3920), 8213C980, 82185FF0 and the manager at 82DE3F28.
- Audio profile virtuals 8226F000-8227A000 (e.g. 82271D78, 822725A8, 82272620): cAudioBaseProfile chain unmodelled, no name evidence.
- cWaterZone/cStuntZone/cPickup/cStaticInterestingObject ctors (824EB7A8, 824EC490, 824EFD98, 821FCB08): classes derive from cNonGameBase etc. whose intermediate base ctors are unmodelled; a derived ctor would auto-call the wrong base.
82565B88 cTimeOfDay ctor blocked: seven-class base chain and script-host members unmodelled.
82373DD8 cExplosionManager ctor blocked: second base at 0x100 plus fixed-pool containers unmodelled.
- 82220578 cCharacterAnimSetManager handler: 38-case switch is easy (deg->rad 8206F070, stores 0x100..0x1E4/0xFC8..0xFD0), but then a CSystemCommands resource walk (GUID lookup, head/body/B_PSKL names) and SIMD sprite setup on unmodelled 0x28-byte pools at +0x16C/+0x174 (8233CCF0)
- cGameManager::Virtual_110 823893E8: needs the character class (+0x1320, vtable +0x1EC) and callees 82503788, 82284948.
- cGameBase::Virtual_10C 82396910: builds an unmodelled event struct (ctor 82317E18, 9+ args).
- 821C4058 SetStreetEnabled: callees 8215CAD8/821C2CF0/821C2E38 unmodeled (street manager lookup + enable); stand-in signature (int,int) is wrong (r3/r4 carry vec3 floats).
- 82605F08 cWorldManager::IsCollisionLoadedAt(Vec3): stack functor (vtbl 82605EE0/82603518) into unmodeled 82136C90.
- 821324A8 cActivityManager factory: needs ctor 821309C0 (752 B, size 0x2cc0) first; 82A13D68 cAiTimeEstimate singleton needs ctor 82A13778 (>60 insns, calls 82185520).
- 8229D9D8, 822C19F8, 822D33E8, 823740A0, 8248DDB8: NonGameBase dtors whose owner classes (vtables 8208A588, 8208A940, 8208A7E8, 8209DEB8, 820B4D38) have no source file/registrar yet; need the class model first.
NonGameBase/GameBase dtors with unknown owner class (vt only): 824B09C0 vt=820B4EE0, 82504C18 vt=820BC228, 82510988 vt=820BCD80, 82532C90 vt=820C5110 (needs 825E3F38 + particle refcount), 825976E8 vt=820D3A20, 825AFE48 vt=820D8490
- 822F99B8/82314DF0/82347A80/8234D518 (BaseCallDeletingDtors.cpp, #if 0): retail keeps flags in r4 across the base-dtor call (custom convention), ours saves r30; unmatched.
- 82165790 (exception-like class, base ctor 82A1CF58 in 82A0xxxx range): not matchable with our flags.
- Post-event fns with unmodeled owner: 821AB7E0/821AB710 (AIE_BRAKEAGENT_FINISHED 107, vtable 8207EC24, owner of +0x98 host unknown), 824880A8 (type 0x62), 82148C80/8214D4E8 (attribute-handler classes).
82407E38 owner-release dtor: needs unmodeled subobjects (823D8240 x4, DtorBodyVT7BD8, 823D6078)
HUD_cConfig getters 82404E18-82405690: need std::map<wstring,cValue*> model + unmodeled 8213BFF8/82296D88/823FFFC0/82402C88/82406B30 (skipped)
- 82400520 push_back / 824036C0 _Insert_n (game vector<T*,cAllocator<..,0x33>>): retail push_back is 320B (size==capacity -> 82402258(this,0) grow, then _Insert_n or direct store); our std::vector<void*,cAllocator<,51>> push_back is 144B, so retail uses a different (custom) vector template; mapping gives DIFF.
- 824B2C60 (cRigidBodyProfile loop, 5 entries stride 0x1C with wstring->cString temporaries) needs cString/std::wstring temp modelling; skipped.
- 8232B468 (Vsync toggle): needs 8232EF40/82930868 D3D present-params helpers + memcpy of 0x60 from 82D08050; 8232C328 (RunFast): needs 8213BF98/8213BFF8 (ini script exec) - unmodeled.
- 82248EC0/82249090 (bitset<N>::reference ops w/ _Xran check at 8224A340; callers unnamed, no bitset include found in xdk/include).
- 82331B48 ReleaseCrowdCharacterSlot (src/shared/crowd/crowdRTW.cpp): 236/240, 24w differ (reg alloc/scheduling); pool is one block at 82E61D30 (slots +0x18, counters +0x2340/44/48, flagged +0x17C730); 82335508 takes (ushort* flags, vec @+0x80, vec @+0x90).
- 82331198 StepCrowdCharacterMove: 140/144, 30w (reg alloc r10/r11 + one reload); sub_82331228/82330E08 externs.
- 824058A8 wstring substr helper: pair-struct passed in caller's home area, no owner
- 82329B38 ConsoleCmd_difficulty: functional, DIFF (76 words); retail uses 3 distinct 0x20-byte wstring temps (frame 0xE0) + out-of-line 821E2AE8 compare, ours frame 0x110
82510EE8 (population activity-radius blend): VMX vmsum3 + unmodeled 82510D80 out-params; DAT_830a5bc4/8 globals unnamed.
82510D80 (per-player terrain/tint sample): unmodeled player chain +0x418/+0x41c/+0x1dc/+0x150c and terrain lookup 826A4E70.
HUD element ctor family (823E4C00, 823E86C0, 823EB078...): base ctor 823D5F98 and element vtables 820A7BC8/820A7FA0 unmodeled; model the HUD_cElement base first.
- 823D6668 sHUDLoopTween::Update: near-miss (4 words, load/store scheduling of floor result; floor helper 82AB5EC8 call unverified). 823D6480 (triangle-wave variant) same helpers.
- 823D7870 (HUD .hcf config parser char reader, family 823D76F8-823D7EC8): parser class unmodeled (cFile at +0x18, mem buffer +0x38/+0x3c/+0x40, unget flag +0x24, cur char +0x26).
- 823DA070: timer-init caller needs float constants at 820722DC/82072F40 (no data reader tool known) and the 823DA0E8/823DA298 callbacks (todo).
- 823D9FA8: skill-strip timer start (MakeTimerCallback is file-static in HUD_cTimer.cpp; owner class unmodeled; calls todo 823DA298).
- Dtor_82630B00: near-miss (6 words, vtable/global register allocation).
- Dtor_82609E50: 2-word near-miss (cmplwi/addi order).
- Dtor_824ED550: 5-word near-miss (lis scheduling).
- Dtor_8251E270 (cProp-derived, global dec between vtable stores): 232/236, retail schedules lis/stores differently and saves r28-r31; not matched.
- Dtor_8242B120 (cUpdate-derived, two-level memblock): 228/240, retail has 3 extra words and r29/r30 swapped (this+4 local vs zero const); registered as functional, not matched.
- Dtor_82607990 (manager pointer-array erase, +0x900/+0x8F0): 228/244, frame 0x70 vs retail 0x80 (retail uses r29-r31); registered functional, not matched.
- Dtor_821B9EE8 (child delete + 6 intrusive-list nodes loop): 236/244, node pointer hoisting differs (retail uses this+0xCC as base reg); registered functional, not matched.
- Enum Expose functions (work/enums.txt, work/genenum.py): adding them costs 7 matched Lua functions (float-constant layout) and they differ too.
- 82613CC8, 8227A810: large handlers over unmodelled types (XUIFE_cGameDynamicEntity, cAudioVocalManager).
- 8269FC40 / 826A1880 (trigger-zone CSystemCommands matrix command): VMX matrix orthonormalise inlined (~500 insns); needs Fun_Runtime::Mtx orthonormalise modelled first.
- 8221EAC8 / 82220578 (cCharacterAnimSetManager ctor + reader): class layout (0xFE0, cNonGameBase base) not modelled.
- 82605F08 cWorldManager::IsCollisionLoadedAt(Vec3): visitor query on the unmodeled tree at this+0xA00 (82136C90, callbacks 82605EE0/82603518).
- 823A0DC0 cNodeInfo::SetAnimTime: unmodeled animation player at cClump+0x308 and unnamed 82A02150/823A0E60.
- 8292F420/8292F228 CoreClose/CoreOpen: needs the core registry hash-map container (8292DA60, 8292E0C0, 8292E1A0) modeled.
- 82208A50 TermRace: race manager (82DE23CC), list/particle teardown helpers unmodeled.
- 821EFED8/821F01E0/821F0480 CalcTarget*FireInfo: weapon virtuals +0x3AC..0x3BC and 821F22C0 unmodeled.
- 8238AE28 cGameManager::Virtual_114: character virtual +0x4C4 and 82543DB0 unmodeled.
- 823969E8 cGameBase::Virtual_110: builds an unmodelled 0xB0-byte record via 82317E18 (mixed float/vector/stack args), passes it to slot 0x114; needs that record type first.
- 8241B608 cPreferenceManager::Update: needs the unmodelled cPreference request layouts and helpers 8241B828/8241BA68/8241BBB8.
82396910 cGameBase::Virtual_10C: builds a struct via 82317E18 (10+ args), not modelled.
824394B0 Live::cStorage ctor: list element types and second base unmodelled.
- 8234AD68 DMG_BODY* name-hash statics (calls 8292D500 string hash, guard-bit function statics at 835AA694): owner class unknown.
- 82493FF8 TtcRayCast::CastThatRay: profiler scope (mftb ring buffer at r13+8, no model) + globals 82DE3EE8/82DE3EEC and callees 8248C0B0/82980D40/8248B660 unmodelled; 82494178/82494348 same family.
- 8225B4F0 (.xwb path builder, D:\Audio\): audio module 8225xxxx unmodelled (callees 8225F308/8225DFF8 have no source); owner unknown.
- cOctree.cpp (activitymanager/WorldMap) 82136608/82136A48/82136348: class unmodelled, only callee names are unnamed (821366D0 -> 821367E0); no method names evidenced; needs whole-class pass.
- 823C8C78 cGangInfo::cGangInfo(int) (1016 B, 255 insns): initialises ~8 unmodelled sub-objects (embedded list +4, 2 vtable'd members +0x14/+0x1c, 3 cStrings, 7-entry and 24-entry struct arrays, civilian/enforcer tables to 0x2FB0); needs the cGangInfo.h member structs modelled first, then a dedicated session.
- 823CD098 cGangManager ctor (356 B): bases cScriptHost+cNetRoleObject(+0x20) plus a debug-page-handler-like base at +0x78 (vtables 82083EB0/820A519C) registered via 821399A0 (std::map<int,..>::insert on global 82DE3FB4, key 5); that map type and base are unmodelled (same gap as cAiTimerManager). Rest is CreateGangs + 21 cBossInfo (0xB0, cGangManager.cpp:254) + g_82DE27F4=this.
- 823EDD10 (HUD_cMap.cpp, 140 B): needs 823EE0B8 (boss lookup) plus the virtual at +0x44 modelled; HUD map class layout (0x4F8) unmodelled.
- 821C2C00 (cNavigationManager.cpp, 236 B): cNavigationManager has no members modelled (+0x20 list end, +0x50); graph class 0x118 (ctor 821C0060, load 821C0A40) unmodelled.
- 823C4BD0/823C5068 (cGameSessionManager.cpp): 823C4BD0 iterates the +0x508 std::list with an indirect call whose this is a stale r3; list node type and 82470950 caller context unmodelled. 823C5068 not examined (696 B).
- 823C45D8 (336 B): Live::cSingleton/cLocalPlayer::Name, MapErrorCode, string temps, 82744510/82186658 callers unmodelled; needs Live local-player API first.
- 823C4018 (1084 B state machine) and 823C3C68 (720 B, 'Sockets'): many unmodelled callees (82257E20, 8248EF70, 8231B9D8, 8231B190, 8245FB70, 826A5BE8); needs net-state and cNetCommManager modelled.
- 823C69E8: switch fn on 82DE27F4 table entries (+0x58 flags, floats +0x50.., calls unmodelled 823CA378/824F2E38); type of 82DE27F4 object unmodelled
- 823C6C88/823C6EC0/823C70B8: unnamed tree/list container (vtbl 820A1900, node erase 823C7310 unmodelled); owner class unknown
- 823C8C78: cGangInfo ctor-like (1016B, 3x new in cGangInfo.cpp, 823C91E0/823EA270 unmodelled, many float consts, map.png/map_icons.png); layout of cGangInfo members beyond m_nRelationship unmodelled
- 823C7408: cQPool-like 10-bucket flush (pool at +0x18, 12B elems, buckets +0x50 stride 0x18, erase 823C7310); template instantiation not modelled; callers 82356258/8236B148
- 823CD098: cGangManager ctor; blocked on 821399A0 (std::_Tree insert into map at 82DE3FB4, unmodelled) and Network::cNetRoleObject ctor. NOTE 82DE27F4 = cGangManager singleton (so 823C69E8/823C6758 operate on gang entries +0x58 etc.)
- 823D0478: HUD scanstrip.png texture-path setter (+0x100 wstring copy, flag +0xFC); owner class unknown, needs 823D1E00 (path builder, itself todo)
- 82405268 (HUD_cConfig.cpp config-map lookup, 528B): calls 82186880/82296D88/823FFFC0/823D7BE0/82406B30 + map iterator 82402C88, all unmodelled; blocks the whole HUD config reader family (823CF038 etc.)
- 823DD778: HUD message element, unnamed call at 823DD7A4 (blank) + 82400B78 on a deque/vector at +0x30; unmodelled
- 823E04A0: NetConnection.png HUD element ctor (628B): image objects +0x48/+0x1AC via 823D03C0/823D0550/82400520, ~8 float consts from 82070C0C pool, fcfid ratio math; deferred (large, not blocked)
- 823E1600: PercentageBox.png element ctor; passes packed 12-byte float vec by value in r6/r7 to 823E0890 (signature unresolved); deferred
- 823E7590 (vehicle revs dial ctor, 984B: localised string 0xAA + two fonts, deferred); 823E5C90 (HUD_cVehicle 2300B ctor, deferred)
- 823F0738 (HUD dossier ctor, 712B: 823DF300/823DF078/823DF3E8 sprite ctors + 823D5990 out-struct + float math, deferred)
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
8220F050/82210770: string-node pool (vtbl 820A1900, ring free list at +0x14/+0x10) used by 8220D8F8/8220FB08; class name unevidenced
8220FFA8: vector<{int,std::string}>::_Destroy range template (stride 0x1C), no owner file (7 callers)
824783D8 (836 B net prop receive/validate): needs DAT_82de3ea0 session layout, sub_82396CF0, gap_8247B3A0 float tail; blocked.
8247A0D0 (1560 B cNetVehicle receive/interp): VMX + XMQuaternionSlerp + 824671A0 time delta; blocked.
82478C48 (1072 B, cNetProp record apply w/ vmsum3fp128 distance/velocity thresholds 35.0/20.0, 4 vslot vector reads): skipped, needs vec3 intrinsic modeling
82473410: 848-byte VMX quaternion-slerp interpolation (XMQuaternionSlerpV), deferred - needs owner object layout
- 82470180/82470370/824706E8: STL introsort/heap on int array (std::_Sort/_Make_heap, template instantiation); needs templated model, deferred.
- 82470C20 (364B): peer/player readiness check with several vcalls; Ghidra output muddled, deferred to large pass.
- cScalerManager.cpp family 8247B000..8247C6A0 (16 todo; no Burn data): STL wstring/vector/event-id heavy (8247B738 dtor body, 8247C158 clear, 8247C270, 8247C3A8, 8247C4C8, 8247C6A0); needs std::wstring + cMemoryBlock models first. Small ones 8247B1C8/8247B858 have no proven owner yet.
- 822253A8 (268B) / 82245DA8 (124B): animation request handlers 0x1A/0x1B; `this`=handler, r4=cCharacterAnimation (+0x3C/+0x29/+0x960 match header) but the signature has extra args (not HandleRequest(pAnim,args)); owner class unknown without vtable evidence.
- 8246A5C0 cSyncManager per-frame update (616 B): many unmodeled globals (82DE27E4, 82DE2674 vtable+0x10C, 82DE4498, 82DE450A) and callees; deferred.
- 8246A828 cSyncManager list-verify (844 B): unmodeled vector 82BAEB88 of players, 82BAEBB0 double, 8231B8E8, pool alloc 8246DEF8/82549F80; deferred.
- cCrowdPhysicsManager 82344E50 (sync work thread proc): globals 82BAEFB0/82BAEFA8/82DE2624 and 82335928/82343B50 unmodeled; family deferred.
- 82324330 render-frame callback (1540 B): spans leaderboards/XInput/D3D/particles/crowd; many unmodeled globals; deferred.
- 8233A3C0 (168 B) pooled 24-byte entry alloc (array 83056E80+, count 830579D8, mixed float/int args) and 823401D0 (148 B, VMX zero-init of 0x37-byte struct): owner file unknown / VMX; deferred.
- 8234C5A0/8234C630/8234B298/8234B300/8234D2B0/8234BB48 vehicle damage component-base handlers (flag +0x12, target +0x44, owner vehicle +0x18): base class unnamed (legacy IsActiveAndHasTarget in HandSmall12.cpp); deferred until the component class is identified.
- 823578E8 (548 B) cEquipmentInventory next-item search: same inline stack-iterator list walk as 82356FC8; deferred until the iterator type (vtable 820E5958, sub_82459DA8) is modeled.
- 82356E18 (288 B) cEquipmentInventory sorted insert: same inline stack-iterator list walk; deferred with 82356FC8/823578E8.
- 82355DC0 (dtor) and 82356080 (364 B ctor, many embedded vtables) cEquipmentInventory owner: vtable-storing, deferred.
- NOTE: 82356E18/823578E8 were written without the inline safe-iterator (register/unregister has no net effect); 82356FC8 still deferred (pool node return + virtual 0x21C).
- 82358560/8235D480/82360148: stat-accumulator helpers on a secondary base (this-0x40 virtuals 0x420/0x4D0); owner class unproven, deferred
- 8235D4D0 (inline std::string + 8213B9D8 call), 8235DD30 (owner via this+0x98 unproven): deferred
- 8235DDD0: sibling of 8235DD30 (DAT_82de2644 slot dispatch via this+0x98), owner unproven: deferred
- 8235E880/8235EC50: same +0x38/+0x4A accumulator family, owner unproven: deferred
- 82362FA8 (cGrenade?, AI event alloc + ctor 823581C8 + inline arena), 82362F20 (script-call helper), 823630E8: deferred
- 82363BF0/82363C90/82363D10: same DAT_82de2644 slot-dispatch family as 8235DD30 (weapon-subclass fire handlers, per-class proto offset 0x2bf), owner unproven: deferred
- 82362010: vtable-storing ctor of the cGrenade-subclass base (8 vtable stores, called by 82363460 and cSmokeGrenade spawn): deferred
- 82362278: cGrenade-family dtor (vtable stores), deferred
- 82369578/823691A0: cWeapon, return the (unknown-typed) result of 8237DAB8; its return type is unproven and MSVC mangles return types for free functions, deferred
- 823684E8/82368468: cWeapon slot-dispatch via DAT_82de2644, tail-call 823737E8/823739B0 with passthrough args of unknown types: deferred (same family as 8235DD30)
- 823667C8: builds a __vector4 on stack (lvx128/stvx) and calls 82317748 via this+0x1C object, deferred
- 823674F8: VMX normalize/rsqrt, deferred
- 82368218: water-level check (globals DAT_82de3f00/4338 + cWater call, owner unproven), deferred
- 82365D60: copies two vec3 from r5 and calls vslot 0x488 (no callers listed, owner unproven), deferred
- 823662C0: VMX vector math (cHWProjectile range), deferred
- 8236AB40/8236ABF8/8236AEF8: intrusive-list pool manager (nodes +0x604/+0x608 on satchel objects, release via vslot 8) with unmodeled owner class, deferred
- 8236BAD0: VMX matrix transpose/copy (lvx128/stvx); deferred.
- 8236F420/8236F4B8/8236F698: global-state init/teardown on unmodeled singletons (8307100C, 831A4688, 8306D7C8); deferred.
- 8236BF88: dtor of unmodeled class (vtbl 8209DD00, intrusive list at 82DE4448); deferred.
- 82374EE8 (secondary-base thunk this-0x18, unknown class), 823739B0 (VMX distance test): deferred.
- 8237DAB8: observer-slot setter (vtbl +0/+4 attach/detach), owner unknown, already extern'd as sub_8237DAB8 in cWeapon.cpp; deferred.
- 82383AF0: uninitialized_fill_n<wstring> (inline STL, size 0x1c); deferred.
- 82385168: std::allocator<T>::allocate(n) inline STL; deferred.
- 82373DD8: cExplosionManager ctor, 0x91980-byte class with inlined pool/free-list inits (many unmodeled members); deferred.
- 8238DE98/8238DF88/8238BF88: game-timer subclass Virtual_08/Virtual_04 overrides (extra bytes +0xb4/+0xa0 of 82DE2674 +0x2c0/+0x2c4 objects); owning timer vtable unproven. 8238D338/8238CB78: unmodeled list 82E523F0 / vtable ctor.
- 82383AF0, 82385168: inline STL (wstring fill, allocator<T*>::allocate) - deferred.
- 823A0338..823A0890 (823A0430 DMG_BODY* hash->part lookup, 823A0580 morph set value setter): called only from cDamageMorphManager 82348138; owner class (morph target list at +0xC0) unmodeled.
- HUD image-load helpers (823D0478 scanstrip, 823DF300 box, 823DF3E8 boxglows, 823E1600 PercentageBox): methods of unmodeled HUD classes sharing a +0x100 32-byte image struct/+0xFC flag; needs 823D1E00 (HUD image lookup) + class models.
- 82412AC0 and the rest of 82410B70-82414400: cGameControlManager virtual calls on unmodeled device/slot objects.
- 82507368-8250A998 (skill/pos/tyre debug console commands, 8250xxxx): need cPlayer secondary-base (this-0xAB8, +0x994 link) and its virtuals (+0xC4,+0xE4,+0x4C4) modeled; 82480128-82480208: unnamed 8248xxxx container/vtable dtors with no owner evidence.
8253A808: cResourceCache slot-array alloc; sub_82381650/82380E50 arities conflict with existing externs (cNetProp/cPlayerSession), 8253A0D8 unmodeled
825479A8: VMX vector distance + particle effect scale; unmodeled attach/skill-pickup entry
82548C28: deleting dtor of unmodeled class (vtbl 82075144, sets g_RPG 82DE3FA0=0, member dtor 8270E458 at +8)
8254C3F8: angle-difference (fmod 360 wrap) free fn used by PlayerCam; owner file unknown
82551BD8: std::map/set head-node ctor (inline STL, container type unknown)
8254F348: SaveGame op-queue pump with inline list + unmodeled SaveGame helpers (8254F088/8254EFC8)
82506700/82506610: .hrep log open with inline std::wstring + cString::Printf (unmodeled globals 8306F3E4/82C62B20)
8250A570: rain-effect console cmd; float constant pool 82071F00 + 9-arg 822A4ED0 (spawn effect) unmodeled
8250E520: std::sort introsort on 8-byte elements (8250E7B0/ED00/EF00 helpers); STL template, element type unknown
8250C908: cSummoner ctor (class unmodeled, 8250B518 4KB registrar)
8250CFB8/8250D1C8: cSummoner member (cClass bitmask checks, game-object iterator, std::sort); class unmodeled
- 823030D8: no owner-class evidence (hints empty; callee 82303D28 todo, 444 B).
- 8250EE50: std::sort median-of-3 swap helper (STL inline, compare 82506AD0); with 8250E520.
- 8250D9A0: std::vector<8B>::push_back instantiation (callees 8250DAF0/8250DCB0 todo); owner cSummoner file unmodeled.
- 8256B540/8256B420: no owner class evidence (831A4680 global; dtor of unmodeled 0x820CA428 class).
- 825F8DB0: deleting dtor w/ inline cMemoryBlock dealloc (unmodeled class vtbl 820DA414).
- 825F99A8: std::map<string,..>::lower_bound instantiation (STL inline).
- 8265BD40: XUI menu focus helper (owner class unmodeled; 826E04C8/8265B240/826DF800 todo).
- 82660130/826626B8: XUI screen helpers, owner class unmodeled.
- 823DE598: HUD timer init wrapper, owner of param_1 (+0x68 vtable obj, +0x30 timer) unmodeled
- 8231D9D8/8231BC58/8231CDB8: Memory.cpp STL allocate wrappers (_Raise/overflow check), need std::exception modeling
- 825BF1E0/825BF518: ctors of unmodeled TSM shader-set class (vtable 820D9648/820D9678, global 82DE42EC, calls sub_825AFEE8 per-bone); needs class model
- 8253EE50 FileListThread starter: owner file unknown; thread proc 8253E918 and globals 82C63190/82C6321C/82C63334/82DE3F9A unmodeled (called by 82324A40 frontend).
- 8253C640 ResCache log opener: inline std::wstring concat + 8253B268 unmodeled owner.
- 82549EB0 cQList<12-byte T,61,0> ctor: element type unknown; owner is 825458E0 (Player-related, 1272 B, unmodeled).
- 82375070 ring-buffer alloc on object with +0x83AB4..0x83AC4 (owner unmodeled, shared by Satchel/HWProjectile Init); 82374EE8 adjustor thunk this-0x18 vcall 0x58 (owner unknown).
- 82428EC0 (XL_cStatistics async-op MakeNew: virtual-base ctor inline, refcount) deferred; XL_* Live smalls share this pattern (model the async-op base first).
- 82333538 (220 B): VMX (lvlx/vrlimi128) crowd step; skipped.
- 82362010 (208 B): multi-vtable ctor of a cWeapon-derived class (grenade); vtables unmodeled; skipped.
- 8234C5A0 (144 B): unknown owner (IsActiveAndHasTarget class), writable float globals, float arg in f1; skipped.
- 823007B8 (132 B): state-machine step storing unnamed gap_ function pointers (82302808, 82299000); skipped.
- 82304E30 (172 B): action-state class (same family as 823007B8, cBaseActionIF unmodeled); skipped.
- 8231D9D8 (116 B): std::allocator<wchar_t>::allocate with _Raise length error; STL template, skipped.
- 8231BC58/8231CDB8/8231F308 (Memory.cpp hint): STL locale/facet internals; skipped.
- 8243B900 (136 B): XL_U_cStream factory; callees 829296E0/8243B988 unnamed/todo; skipped.
- 8243F5C0 (128 B): cAchievementSetCache map insert; callees 82457FA0/8244A368/8245B9B8 unnamed; skipped.
- Family: action-state enter handlers (set char+0x49E state byte, +0x114 = this+0x18): 823007B8, 82304E30, 82314BA8 (+HandSmall13/6 precedents). Needs the cStateMachine2/cBaseActionIF state base modeled before writing.
- 8233F0B0 (220 B): VMX vupkd3d; skipped.
- 82690470 (196 B): cObserverSet list insert; callees 82695470/82694E80/82682EF0/82699C70 unnamed; skipped.
- XUIFE_G_cServer.cpp 826163E8..82619488 (12 fns): class cServer unmodeled; methods are secondary-base thunk-adjusted (this-0x124) with unknown 826151F8/82693878/8241C078 signatures; model cServer (file Game/XUIFE_G_cServer.cpp) first.
- 8219BB50/8219C758 path-filter delegates (slot 0x10 class == 82DECB5C, then 82192FF8 on agent+0x138/0x13C, else 821904D8): owner class not evidenced.
- 821B0E90, 821A9F40, 821A9DE0, 821A99A0 (agent event posters: alloc 82140960(pool 82BACF90,0x48) -> ctor -> Post 82140A40 on g_i_82DE23A4 mgr; owner agent class unevidenced); 821BF2C0, 821BFC00 (route classes, owner unevidenced); 821BA138 (cVehicleSensing, float args to virtual).
- 8218C300 (+ family 8218B680/8218B8C8/8218BE38/8218C970, cMoveAgent-derived, event type 0x2B poster): owner class unevidenced; 82154B10/82154C00 (cInterestingObjectEvent posters), 8214C940, 82155528, 8218F970: owner unevidenced.
- 821C6180/821C6258/821C6330 (stream-serializer on-stack file stream 0xA0, owner unevidenced), 821C4E78/821C4A80 (float args / bad Ghidra tail), 82164E10/8216B518/82154D10 (large event posters) deferred.
- 82196188, 82196878 (agent member with fixed-size ring/array at +0x1A0, owner unevidenced), 82185C30 (ComputeWith, stack-arg), 82186D68 (heading atan2 helper, no owner), 8218A798 deferred.
- 82AA9918 and unnamed 82AA9A58..82AAAD08 block: owner unknown (no strings, callees outside Massive: 8292DE98, 82742560); needs owner id
82AA3B88: HTTP header wrap, needs asm-level args for 82A9D050/82ABD620 (snprintf fmt order)
- 82A99F10 (Shutdown AdClient Library) and 82A9A988 MassiveAdClientTick: call CRequestManager/CRequestProcessor/CNetworkManager statics, whose classes are defined only inside network/*.cpp; need a shared network header first.
- 82A99D58 CMassiveClientCore init (creates CRequestManager/CNetworkManager via 82A9C9A0/82A9D490; needs shared network header)
- 82AA0920 (856 B): LSP enumeration needs the Massive server-list class (82A9B290/B2C8/B2A0/B3B8/B400 list helpers) + XDK enumerator structs; frame 0x1120. Deferred.
- 82A18768/82A186B0..82A18C88 XML node helpers (children array +0x18, count +0x20, name +0x10; 82ABD120 = string compare): no XML node class modeled/named in retail strings; needs owner class evidence.
- 82A46640 (ComputeWith, 240 B): owner class unknown (this+4 -> list at +0x54/+0x5c; 82A1C9F0 predicate, 821796C8 helper).
- Havok shape funcs 82954860/82954BC8/829558F8... (BoxShape/TtrcBox/...): entries of a per-shape function table at 82047514 (82954860,829A4CD0,82954A38,82954F70,82954BC8,82954FE0,829548C0,82954B50) preceded by the 'BoxShape' name; also pointed from 821158D8 table. Table owner/slot meaning unknown, so no real names yet.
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
- 82332930 (crowd Render/obj VB/IB header fixup, string 82096858), 82353BF8 (cDynamicBody::Init caller + PlayAmbientSound(4), r4 is object), 823B8810 (parse 'level<N>' index via _strlwr/strstr/atoi): owner unnamed.
- 8242B600 (leaderboard writes queue cursor): owner container unknown, left todo.
- 82612130: 'Idle %s' builder; virtual slot 2 on arg returns wstring, result built via todo 8267C5D0 into 0xC-byte struct; type unknown.
- 826EFEC0/826E6308: XUI SDK internals (XuiResourceComposeLocator/'://'), library code; skipped.
- 8263FE48: Button binder with VMX vector (lvx128/stvx) args; deferred.
- 8260BC58: 'frontend automation - ' log builder (Linear_82282B00 + wstring operator+, result discarded); owner unknown; deferred.
- 821E8058: cAIEvent-derived RetDebugString (' Toucher: ', obj ptr at +0x4C, name via cScriptHost slot +0x10); owner event class not identified.
- 823DB218/823DB908/823DB150: HUD skill-strip config readers (skills.* via 823CF528/823D8168/82405268, all todo); owner class unnamed (callers 823DADE0, 823DA298/823DA568 'skillstrip.png').
- 825877E0: console cmd 'Showing PoS for %s. %f' (cParser + 825871E8/82587148/825875C8 todo); owner unknown.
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
- 8245B4A0: introsort over 20-byte elements (needs 8245BBB8 partition + insertion sort helpers); deferred.
- 8245B710/8245B4A0/8245BBB8: introsort family over RefPtr heaps; needs helpers 8245C178, 8245C880, 8245CEA0, 8245D348 first. 8245B630: basic_string assign (unmodeled std::string).
- 8245DD88: owner class unknown; globals 82BA6426, 82BA888C, 82DE3E88/8C, 82C438A0 unmodeled.
- 8245DE28: unknown owner (1280x720 display-mode setup), callee 8245D990 unmodeled.
- 8245E508: operates on global object 82C438A0 (subscriber array, count at +0x1EB10); global/class not modeled (same as 8245DD88).
- 8245C9F8: uninit-copy of 0xD4-byte class with virtual base (vtables 820ACA54/58, 820E5958); class unknown.
- 8245E1E8: loads d:\exporterout3b.bin (fopen/fread/fclose = 82AB6F80/82AB7B98/82AB7048); owner file and globals 82C623B0/B4/B5, 82C448B0 unknown.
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
82470C20 (364 B): player-slot update, Ghidra arg mix-up (this vs param_2) and unclear vtable call args; deferred
82470180 (492 B), 82470370: int introsort/partition (std::sort of ints, calls 824706E8 heap); same family as 8245B4A0, deferred
8247B5A0..8247C6A0 PerformanceScaler/cScalerManager family (+8247B858): needs cParser/vector/cMemoryBlock modelling and new file src/shared/performancescaler/cScalerManager.cpp; deferred
8247D000-82482000 small functions (82480128, 8247DD38, 8247E350 ...): owner classes unmodeled (vehicle/phantom body profiles), left todo
TtcRayCast::* (82493FF8, 82494178, ...) and other profiler-scoped functions: need a modeled profiler scope (TLS r13 buffer at +0xC/+0x10, TB timestamp, DAT_82BA1BE8); no pattern in repo yet
HUD_cTimer.h family (82403E60, 82403FF8, 82404668, 82405F18): delegate objects need unmodeled vtables 820A7AE8/7AF0/7AFC and sub_82381650 pool alloc; deferred
82400AB0, 82400C88: ring-buffer queue of wstring ptrs (clear/pop_back); caller 823DD5E0 unmodeled, owner file unknown; deferred
8241B608 (540 B): XL_cPreference per-frame update; Ghidra negative offsets from this+0x28 sub-object, many unmodeled helpers; deferred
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
- 821E7D50 (Amount/Type RetDebugString, likely cDamageEvent, vtable 820E8058 slot unverified; xref.py found no vtable ref): skipped with 821E8058.
- ScriptGlue.cpp (src/shared/script) is an invented grab-bag name. Retail glue thunks (8217B2xx-8217FCxx) are instantiations of the cMethodFunctor_{0..7}Arg / cConstMethodFunctor templates (source_paths.txt: shared\script\exposure\*.h) registered via cMethodInstanceRegistrar/cGlobalRegistrar/cRegistrar. Migrate by modeling those functor templates; append nothing more to ScriptGlue.cpp until then.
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
- 82166368 cTraversalCallback: inlined cMemoryBlock allocator + vmsum3 float; skipped.
- 821C2608 cNavigationManager ctor: std::list inserts via 827133F8/82552BC0 with temps; 82214BA0 cAnimEventSequence: Ghidra garbage, needs asm.
- 82209180 cRooftopRaceMission: vector push_back with stack temp (821EB298) + vec4 copy; skipped.
- 823FC580 HUD ctor (400x 0x480-byte sub-objects, timer 820A7AF0): owner unknown (HUD_cTimer.h is only the inlined timer); no owner file evidenced.
82714EB0 attributehandlerstrfuncs: stack-built alloc-descriptor objects (vtbls 8209EE94/54/74) + inlined wstring 8213BC38; unmodeled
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
826A6570: startup string -> static vector assign (831A4650); string temp
826DA268 and other 826Dxxxx-826Fxxxx Xui:: runtime (XuiElement register etc.): XDK xuirun library code, writing it gives LNK1169 (see learning 2026-12-14)
82A24608, 82A0E8E8, 82A106F0, 82A2EC00, 82A30DC8, 82A6F050: Kynapse RawData property loaders; depend on unmodeled 82A231B0 (1064B)/82A18768 and no owner files
82164A50: UsePOI attribute parse (Kynapse/Game XML), no owner
- 8254A028 (240 B): std::vector<unsigned>::resize template instance (calls 825FB928 insert-n); no owner file.
- 8254C3F8 (128 B): fmod-based degree delta normalize (-180..180), 6 callers in 8228xxxx; no owner file evidenced.
- 82166368 (cTraversalCallback): vmsum3fp128 + vector subtract VMX intrinsics.
- 8238DD00 (cCharacterInterface): iterates GameManager (DAT_82de27e4) 16-entry slot arrays with frame-linked loop; GameManager layout unmodeled.
- 823FB248 (XL_cGamerTile.h): member of an unmodeled screen class (+0x2D8 flag, +0x2678 handle), not cGamerTile itself.
- 82714EB0 (attributehandlerstrfuncs): needs AllocateNormalForced with size from a field + inlined std::string temp (8213BC38) + factory 8270E560.
- 82670408 (XUIFE_S_SI_cAbsorbtion): vector<entry>::erase/push_back instances (82452E40/8267FBE0) + observer-set Add with member-function pointer.
82676160 XUIFE_S_M_cMusic ctor: virtual-base class (vbase offset via vtbl+4, 82627528 base ctor) unmodeled
82691400 SG_X_cSelectDevice.h inline (SetListener-style; 12-byte struct args x2, 0x24 listener vtbl 820E69B4): header-only inline emitted in caller 82674040's module; no owner cpp until that screen is identified
82334C98 crowdCacheRTW: VMX + global scratch table
823DBB28 HUD element ctor w/ embedded timer (callback 823DC188, HUD_cTimer.h line 0x1E7): owner class file unidentified
823E8280 HUD_cObserver.h ctor (string temps, font): header-inline ownerless
- 824E91E8 cObjectPathPhantom: inlined intrusive list splice + vector-register args, not modeled.
- 82506610 / 82506700 helicam .hrep record open: no owner file evidenced (only called by ConsoleCmd_recordhelicam); logic is OutputDir+LogFiles\+name_RunNum+.hrep -> cFile::OpenForWrite(82C62B20).
- 825431D8: XL_cGamerTile.h inline (AgentSkills.sav), no owner file.
82428EC0: inlined virtual-base ctor (0x28 obj, vbase offsets), classes unmodeled
8241CDF8: inlined virtual-base ctors (cSession player state objects)
8241E8A0: map find-or-insert with inlined session-info object ctor
826A8940: stack-built cFile/allocator objects (vtables 8209EE54/94/74) unmodeled
82618FC0: XUIFE_G_cServer entry ctor with virtual base (vtable 820E7070), class unmodeled
82599A58: route loader, parse loop with wcscmp tokens and float lanes, 648 B; research cap
82439DD8: XL_cStorage save node insert with inlined list<T> too-long throw
824B2C60: cRigidBodyProfile loop with inlined wstring temporaries and RWS event
825F4410: shader define-list string builder (inlined strcat), no owner file evidenced
821E8058: cAIEvent subclass RetDebugString (' Toucher: '), owning event class not evidenced
ScriptMethod_821809B0 family (821809B0..824F1A98): functor template Call instantiations (member-pointer thunks); no owner source file, ABI of float args unclear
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
- 82335928 (crowd cache rebuild, 364 B): vector arg (lvx128) to 82340268 plus inlined cMemoryBlock alloc via pool vtable; blocked.
- 8236F120 (364 B): VMX vsubfp/vmsum3fp128 ray-vs-sphere math; blocked.
- 8242FA40 (XL stats request ctor, vtable 820ACB88, weak ref at +0xC): class name unevidenced.
- 8242FCE8/8244D8E0/82428450 (XL stats op ctors with vtable 820ACB90 etc.): class names unevidenced.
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
- 826034A0 (cVector dtor w/ cMemoryBlock), 82603708 (inlined intrusive msg-list temp + send via 82608480; owner unevidenced): blocked
- 82603820 (bounds test; VMX lvx128/vmulfp128): blocked
- 82611B40 (deleting dtor vtbl 820E6CD8, class unevidenced), 82612130 (cString::Format + inlined std::string _Tidy): blocked
- 823D0350 (HUD deleting dtor vtbl 820A7B4C w/ cVector member, class unevidenced), 823D1A70 (704B, deferred), 823CE0D0 (ExposePushObject glue thunk): blocked/deferred
- 82481028: this-adjusted (this-0x3abc) vcall wrapper around 824CCA98; owner class unevidenced.
- 82509380 (Stun claims %d victims console cmd): inlined list iteration + stack action message + cMemoryBlock dtor; deferred.
- 82506610/82506700: .hrep log-file open (cString::Printf on unmodelled 8306F348 object + global cFile 82C62B20); deferred.
- 82518B18, 8251C4A0, 82517CF8: small vtable-only methods; owner class unevidenced.
- 8256EE28: subtitle parse-error reporter uses unmodelled stream helpers 8261F090/826211C0/8261F1F0; deferred.
- 822057E8/822056B8: effect-instance release/spawn on unidentified race checkpoint object (+0x1624); owner unevidenced.
- 823DDB70: HUD message pump (circular buffer + inlined wstring + global history array 82de2834); 823DDAE0 vtable-only dtor, no owner.
- 825092B0 (list sweep, no string/name evidence), 8250A570 (rain effect, unmodelled 822A4ED0 spawn-effect signature + matrix layout): no command name evidenced.
- 8250A678: console cmd (swscanf float -> 824EDF38 on player+0x2d0), command name not evidenced.
- 82203A20 (cDistributionEntry ctor, 488 B): inlined cSafeDeletablePointer link/unlink + SpawnNPC with vector args; 82204338: unmodelled mission subclass (+0xD4/+0xD8/+0x90), no owner.
- 82510988 (cNonGameBase-derived dtor, 0x40-array delete loop), 8250FB00 (VMX lerp), 8250D1C8 (loop over sub_8250CFB8, no owner evidenced), 8250E720 (script glue thunk, ownerless): skipped.
- 823DF290 (callee 823DEFC0 has no function row/tool output unreliable), 823DE3C8 (dtor w/ vtable chains), 823DE598 (HUDTimerInit_82405C10 args unresolved), 823DBAB8 (gap_823D2538 sig unknown), 823DC188 (700 B, deferred): skipped.
- 8240C240/8240B128 (font/input area, no owner), 8220D8F8/8220F050 (pool dtor chain), 82213AC8 (vtable-assign ctor helper, class unknown), 82211C78 (inlined std::string copy): skipped.
- 82503AC8, 82504098, 82504A18, 825031E8 (unnamed console/player helpers in 8250xxxx, no strings/callers evidencing a command name): skipped.
- 82248EC0/82249090/82249100/82248F30/82249728 (std::vector<bool> reference/iterator proxies, STL template instances; _Xlen at 8224A340): skipped, would need template-instance modelling.
- Anim-profile family (82213AC8, 8223B5D0, 82224708, 82227868 ...): all depend on 82248B30 = std::map<int,V>::operator[] instance (insert helper 822491E8); blocked until a map<int,V> instance is modelled.
- XUIFE frontend (82612130, 82616728, 82618FC0 ...): virtual-base stream/string-heavy members with this adjusted by negative offsets; owner classes unmodelled. Skipped.
- 82400B78 (deque<cString>::push_front, allocator gap_823802D0/82380A78/823808C8 sigs unknown), 823FB248 (Live gamer-tile callback registration, 82418938/82744B50 unmodelled): skipped.
- 8231D9D8/8231CDB8 (std::string _Copy alloc / std::locale facet init, MSVC lib internals): skipped.
- 82506610/82506700 (helicam record/playback file open): needs global cString 8306F3E4 (path prefix) type, cString::Printf 821E8A98 sig and cFile 82C62B20 Open/OpenForWrite sigs; skipped.
8250CC40/8250CDA8: console history navigation with inlined vector/min-max logic (HUD console UI); skipped
82509380/82509508: Stun/Apocalypse console cmds need 8213BD68 (global registry lookup, DAT_82DE267C/82E523F0) + inlined cString; unmodelled
8250A270 (combust): calls sub_824EDF38 whose arity/6th-arg type conflicts with cAmbientVFX.cpp:104 float decl (retail passes int bool); fix signature first
8250A060 (possess): inlined cString temp (8213E4F8/8213EC88) + player vtable 0x104 chains; unmodelled
823DDAE0 (vector dtor chain), 823DE4B8 (needs blocked 823DE598/823DE630): skipped
823DFFB0: HUD scalar-deleting dtor chain (82403E00/82404800/823D6A58 ...)
823D76F8: config token reader, wstring::insert(end iterator) inline 8213C750 with control-flow gotos; deferred
823DB628/823DFFB0/823DDAE0: HUD scalar-deleting dtors (vector/base term chains); 823D6480 needs 82AB8200/82AB5EC8 (fmod/float->int libm) callee typing
- 823E5018 (HUD_cEquipment): loops on unmodelled 823E5410 (todo) with local struct; skipped
- 823E6AB8 (HUD_cVehicle): VMX matrix multiply; blocks callers 823E6CD0/823E6D38
- 823E9850/823E91B8 (HUD sret 8-byte struct via vtable, struct unmodelled); 823E8C08/823EA538/823E8470 dtor chains: skipped
- 82407458/82408198 (HUD containers): STL uninitialized copy / element copy ctor; skipped
- 82517CF8/8251C4A0/8251CFA0: ownerless (props base class near cTransVehicleDamageProp not modelled); skipped
- 823434E8 (cCrowdPhysicsManager): VMX; 82164A50: unknown libc callees 82ABD120/82AB5EA8 + todo 82185C30; skipped
- 82295598 (needs todo map-find 82296D88); 8238CB78 (cGameManager-derived ctor w/ vtable setup): skipped
- 823EB3D8/823EF050 (HUD dtor chains): skipped
- 8247B738 (cScalerManager dtor body w/ inlined string ops): skipped
- 8247C158 (scaler list clear + setscaler console cmd): inlined vector element delete via cMemoryBlock dealloc + std::string _Tidy; blocked
- 8247C3A8 (scaler ini save helper): Printf format strings at 820AF4D0/E4/F8/510 and bool globals 82BAA3B5/A7/A8/AA unnamed/unevidenced; blocked until strings dumped
- 82419FF8 (left/right string select): inlined std::string assign/_Tidy; blocked
- 8242B600 (leaderboard thunk to 824487A8): no owner class evidenced; blocked
- 82445440 (date formatter): inlined std::string ctor/_Tidy; blocked
- 8245F520 (replay HOSTING reader, sret-style return of global): sub-reader locals 82537E00/82537FF8/82537F20/82536E78/82536EF0 untyped; blocked
- 8245F998 (replay CONNECTING reader): same as 8245F520; blocked
- 8247E9A8 (log Report/Warning/Assert/Error dispatch): varargs forwarding on unmodeled logger class (vtable+0x10 enable check); blocked
- 8248D2D8 (Havok hkError message dispatch HK_REPORT/WARNING/ASSERT/ERROR): hkError class not modeled; blocked
- 8225B4F0 (.xwb wave bank open): XACT wavebank class not modeled, helpers 8225DFF8/8225F308 unnamed; blocked
- 8231BC58/8231CDB8/8231D9D8/8231F308 (hint 'Memory.cpp' bogus): CRT std::locale facet code (numpunct/_Locinfo); blocked as STL
- 82341620 (AmbientPedSpawnScript runner): inlined intrusive-list unlink on iterator param, vtable reset; owner unclear; blocked
- 8239EE98 (occlusion.txt loader): global occlusion array 82C40F30/40 unmodeled (sizeof 0x24 elems); blocked
- 823B8638/823B8718/823B8810/823BADA8/823BBA10 (DDST/RX2/PSKN resource-name parsing, 'level' suffix): no owner file evidenced; blocked
- 826A5BE8 (%S%S.dff search over path list): globals 831A4654/58, 82DE4518 unmodeled, no owner; blocked
- 826A6570 (resets path-list 831A4654/58, memset + 826A8FA0): same unmodeled globals as 826A5BE8; blocked
- 82506610/82506700 (.hrep log file open): inlined std::wstring/_Tidy; blocked
- 82400D10 (std::list<node with string>::erase): STL instance; blocked
- 82401280 (std::map<string,..>::lower_bound): STL instance; blocked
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
822B7DE0: returns sret RetVal via sub_82484D88, globals 82E508B8/82DE3EE8 unmodeled - blocked.
822B8628: std::string temp via sub_8213BF98/sub_82282AB0 compare, unmodeled string wrapper - blocked.
822B9190: VMX vmulfp128/vaddfp128 physics impulse - blocked.
822BAC90/822BAD10/822BAF90: cCharacter base math (VMX / sub_82186A18 unmodeled), no evidenced owner file - blocked.
82258800: voice-bank loader, many unmodeled globals (82BAE458..82BAE47C) - blocked.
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
- 822A6050, 822BE400 (stack structs unmodeled), 822C5FD0 (singleton attribute-handler deleting dtor, vtable 82075144 class unnamed, clears g 82DE258C): skipped.
- 822C8F20 (refcounted global release), 822D11C0 (loop over unmodeled container), 822D34B8 (skin matrix palette loop): skipped.
- 8231D9D8, 8231BC58 (std::string/locale internals), 823030D8, 82317868: no owner; skipped.
- 822A8ED8 (alloc via 82d1aee8 vtable + unmodeled stack structs), 822B08C0 (needs class-descriptor global 83098230 + owner class): skipped.
- 822BB838, 822BE060, 822BE368, 822C34C0: stack structs / multi-base dtors unmodeled; skipped.
- 823909B0: std::uninitialized_copy instantiation for 0x40-byte element; skipped.
- 823FD980: HUD timer callback (virtual slot 8 of +0x28, clear byte +0xC); owner class of 823FD6A8..823FDC48 file not evidenced; extern in HUD_cTimer.cpp is declared void() (mismatched arity)
- 82350A10 (atan2 of virtual-returned vec, unknown consts/owner), 82351AF8 (stack out-param, ownerless 823525D0): unmodeled owner; 82347A80/8234D518: deleting dtors with stack cMemoryBlock temp
- 82352B60 (stack struct), 82353028 (unknown owner, global 8306BC80+vslot 0x500 float compare)
- 82354010 (vslot 0x208/0x204 pair), 82354768 (cGameBase-derived this, RetGameBaseOwner virtual 0x148): owner class not evidenced
- 8235D480 (likely cCWHeavyWeapon range; callee 82360148 undeclared, +0x38 double accumulation): layout unmodeled
- 823C1468: D3D-style 829399B0 wrapper (0x3C/0x48/0x4C), owner unevidenced
- 823CE0D0: Lua getter functor (fnptr at +0xC then ExposePushObject), owner class unevidenced
- 823D6920: VMX/float helper 82AB8200 + two virtual slot-1 calls, owner unevidenced
- 82404190: wstring temporaries + HUD_cConfig lookups (stack structs)
- 8240B128 (cNetRoleObject-derived ctor, vtbl 820AACF8), 82408198 (copy-ctor tail of 82408218), 82407458/82407E38 (STL/stack cMemoryBlock): ownerless
- 0x8270-0x8273 small fns: D3D/XDK lib glue and STL fill/copy templates, ownerless
- 82408438: std::vector<int*> operator= (memmove_s, stack cMemoryBlock), STL template
- 82400DF8: fixed-capacity container shrink (0x164-byte HUD elements, 82401FD8 resize) STL-like
- 82539618, 82539730: ownerless r12-relative setters (lib thunk style); 82500BA8, 82503AC8: debug/char-owner class (offset 0x124 base, 0x9d4 member) unmodeled; 825031E8: stack-arg thunk to 82680648 (lib).
- 82516250 (Spawn wrapper, stack struct), 82517CF8 (vslot 0x174 wrapper w/ stack vec), 82518A70 (vslot 0x16c, owner unknown): ownerless, unmodeled class.
- 82519FB0: this-adjusted (-0x480) vslot 0x45c call, owner unmodeled.
- 8251C4A0: setter + vslot+4 call on unmodeled class.
- 8251CFA0: counter/accumulator update on unmodeled class (0x4a,0x38,0x890).
- 82530198: same counter/accumulator family as 8251CFA0 (unmodeled).
- 821CAB40: std::list push_back wrapper (STL); 8219E230: bool wrapper of 82A271F0, ownerless.
- 8219FEA0: stack-struct copy wrapper (821EB298); 8215CFC0/8215D008: 0x180-byte cNetRoleObject-derived factory+ctor, class name not evidenced.
- 821E7218: vslot+0xc forwarder via +0x38 member, owner unknown.
- 821FA948: Lua glue (lua_tostring callback).
- 82404E18 (HUD_cConfig map<string,T*> find-or-insert): needs std::map/string template instantiations; deferred.
- 824058A8 (wstring range ctor), 82407458 (wstring uninitialized copy): STL string templates.
- 82400AB0: hash-table clear with stack cMemoryBlock temporaries (known blocker).
- 8240D1B8: serializer (vslots 0x24/0x28, writer 82537280) for a cGameControlManager sub-object class (0x3C28/0x43B4 members); class name unevidenced.
- 8240D270: text serializer (825379E0 printf-style) twin of 8240D1B8; same unevidenced class.
- 8240CB30: input-entry value accessor using CRT 82AB5FD0 (no row, name unknown; likely floor/ceil/round).
- 8240C808: action registration with wstring temporaries/std::map insert (82415D68); STL string blocker.
- 8240CA58: clamped analog accessor, depends on unnamed CRT 82AB5FD0 like 8240CB30.
- 8240C948: same clamp+CRT 82AB5FD0 blocker.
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
- 8247B738, 82419FF8: std::wstring stack temporaries (8213BFF8/8213BF98) - blocked on STL string.
- 8245F998: stack stream temporaries (82537FF8/82537F20/82536E78) - blocked.
- 82604438: inlined vector erase (memmove_s 82AB62C8) + unmodeled 82136C90/82605AD8 - deferred.
- 82605D90: inlined find+erase on vector at +0xA30 with unmodeled 82608270/82608368 - deferred.
- 82618FC0: std::wstring members (XUIFE ctor) - blocked on STL.
- XUI frontend 8262xxxx-826Axxxx: all use stack cString/cMemoryBlock temporaries + XUI observer thunks (e.g. 82679D28) - blocked as a family.
- 825758F8: TargetMarker-related ctor, unmodeled class (8257B2C0 base) - deferred.
- 82564E10: Lua binding helper with inlined stack ops/settable and unnamed vcalls (slots 4/8 on unmodeled class) - deferred.
- 8256BE60: std::map head alloc + wstring paths (subtitle load) - blocked on STL.
- 82554D48 (ReflectionBHF.dds loader): no evidenced owner file (shared globals 82DE4018/401C, D3D glue) - left todo.
- 826156C0: cSaveGame glue with std::string + singleton chain (>490 B) - deferred.
- 82420528: STL vector erase + COM-like vcalls (XL_cSession) - blocked on STL.
- 82414E50: VMX distance (vmsum3fp) rumble falloff - blocked. 824127E8: deleting dtor with stack cMemoryBlock - blocked.
- 824123E0: stream reads via unnamed 82537F20 with stack temporaries (note: iVar1 += reads reuse locals; loop logic unclear) - deferred.
- 82410978: std::wstring + std::map key lookup (bind key name) - blocked on STL. 82413A90 (1980 B XInputGetKeystroke poll) deferred.
- 82414948: rumble state machine (>600 B, globals 82C436D4/DC, vector at PTR_DAT_82C434C0) - deferred.
- 82415C30: std::map<string> lookup (VK name table) - blocked on STL.
- 825F4410: shader define-list string builder (owner of vfx_shaders.spk loader unknown) - left todo.
- 82467AA0, 8245F520: replay/net stream reader temporaries (82537E00/82537FF8/82537F20/82536E78) - blocked.
- 82445440: FILETIME->wstring date format (std::wstring) - blocked.
- 82539268/82539308: asset-handler list lookup ("RX2", head 82DE4FA0) - no evidenced owner file.
- 8250A570: SFXWA007_Rain rain-effect spawn; vslot 0x154 into stack vec, unknown owner/prototype.
- 824C3828: cRigidBodyProfile* event-id scoped helper; owner (caller 824C2978) not evidenced.
- 82506610/82506700 (.hrep helicam record): wstring temporaries (8213BFF8) + cFile::OpenForWrite; blocked on STL.
- 824F7530: AgencyCharacter message handler; stack cMemoryBlock + unmodeled class (this-0x18).
- 8248D2D8: HK_REPORT/WARNING/ASSERT/ERROR message handler (game-side hkError subclass); owner file not evidenced.
- 8231BC58/8231CDB8/8231D9D8/8231F308 (Memory.cpp): STL allocator/string templates (std::exception::_Raise); no template file modeled.
- 82312548/82312640/82313608: cBaseActionIF state-machine state fns; derived action class not evidenced.
- 82164A50/82185C30: UsePOI/ComputeWith script-param parsing; owner class unevidenced.
- 82188E40: std::ios_base init (locale/new); STL blocked.
- 82612130: 'Idle %s' wstring/cString::Format temporaries; STL blocked.
- 82700000-82900000 small unnamed fns (8270D0B8, 82700630...): COM/D3D/XDK glue, no owner or strings; leave todo.
- 825367C0: cReplay stream functions (82537FF8/82537F20 stack stream temporaries); blocked.
- 82166368: cTraversalCallback VMX vmsum3fp + stack cMemoryBlock; blocked.
- 82146428: AI OnBeginPlay (wstring temporaries + Lua call); STL blocked.
- 82185C30: ComputeWith param parser (UsePOI sibling); unevidenced class. 82146A98: 884 B profiler-id registration in cAiManager (deferred: large, needs string table).
- 82952838: 'Simulate' triple-hkArray ctor (called by cPhysicsUniverse); Havok owner class unevidenced.
- 8227ECC8/8227F118/8227F318/8227FC60/8227FEF8/82281320: audio music track-list XML parser class (wstring + cMemoryBlock temporaries); needs parser class header.
- 822BAF90: cCharacterMotion heading from vector, VMX normalize (vmsum3fp/rsqrt); blocked on VMX.
- 822995B8: Civilian1 spawn loop (stack arrays, unknown class).
- 823DE1C0/823D9B98: HUD observer ctors with many unmodeled sub-ctors (823D6978/823D6208/823D03C0) and cString temporaries.
- 823EEE40 HUD_cEnforcerRating ctor: needs unmodeled 823EF680/823EF0C8 subobjects + string table 820A65E0..6684; deferred
- 823ECEA0 HUD_cMap ctor: many unmodeled vtables + stack cMemoryBlock; deferred
- 82407458/824058A8 wstring STL internals (uninit-construct/assign range): no owner file
- 823163D0: dtor of vtbl 820A1900 intrusive-list owner (callee 82316B58 todo); owner class not evidenced
- 82316450/82316548/82316628: intrusive-list/pool template internals (vtbl 820A1900/8207B734), no owner file evidenced
- 821448E8: 'Debug Spawn' console-style status message; no owner class evidenced
822D34B8 (stride-0x30 loop calling 829A35D0, unknown callee/owner), 822D9980 (unmodeled)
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
- 823075C8 (VMX), 82306D58 (stack struct built by sub_82317E18, unclear args): left todo
- 82316628: std::vector insert internals (intrusive node copy), no owner: left todo
- 82316FE8: Lua binding member-pointer thunk (lua_touserdata + member ptr in stack), owner unmodeled: left todo
- 822E2F88, 822E8D28, 822E9EC8, 822E7138: VMX math (lvx/vmsum), skipped
- 8225F368: VMX math, skipped
- 8225F598: VMX math, skipped
- 82262D68, 82262E30, 82262F18-ish XAudio lib internals (no owner file evidenced): skipped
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
- 822C5FD0: scalar-deleting dtor (vtable 82075144, clears Glob_82DE258C), owner unmodeled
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
- 8251A930: cProp stop-effect slot; needs VFX::cParticleEffectInstance scalar deleting dtor + 82205280
- 8251A9D0: cProp matrix transform w/ physics virtual 0xC branch; long, unmodeled matrix helper
- 8251ADE8: cProp VMX
- 8251C4A0/8251C4E8: owner unknown (this+0x19C target, this+4 subobject); not cProp
- 82510988 (+8251xxxx 82510000-82516000): cPopulationManager multi-vtable class unmodeled (dtor/ctor family)
- 82523AA8: constraint ctor VMX copy
- 82523CF8: constraint-data clone via Havok allocator 82D1AEE8, owner unknown (calls VMX ctor 82523AA8)
- 82525090/82525130: cPrismaticProp VMX
- 82525420: handler on cPrismaticProp +0x840 subobject, owner unknown
- 82527720: cSpinningProp +0x840 subobject handler (owner class unmodeled, same family as 82525420)
- 825277B0: same +0x840 handler family as 82527720
- 82529B98: cAiObstacleHolder secondary-base Register wrapper (this=+0x8D0)
- 824015A0: std::vector<0x1C-byte>::_Buy template instance
- 824058A8: std::wstring range ctor template
- 82446780: std::vector<RangeRecord> erase-tail template (used by Live::cFriendList)
- 82446D70: std::vector<8B>::erase tail template
- 82457EC0: wstring format helper template
- 82295598: owner of map member +0x191C unknown; std::map find via 82296D88
- 82164A50: UsePOI xml attribute handler; unresolved callee names (bl blank), owner unknown
- 821E8058: cAIEvent subclass RetDebugString (' Toucher: '), event class unidentified (likely cProximityEvent/touch event; no vtable evidence)
- 82341620: weak-handle intrusive list template (event handler running AmbientPedSpawnScript)
- 8231D9D8 (+8231BC58/8231CDB8/8231F308 Memory.cpp): std::allocator<T>::allocate template instances (_Raise on overflow)
- 8252A070: +0x840 listener family (r4-0x840 = owning prop; listener class unmodeled)
- 82581CA8: array-of-6 (12B) element dtor helper for Dtor_82581BF0; owner unknown
- 82582B58: std::list<T>[6] member init (cTriggerManager), list template
- 82581530/825815B0: weak-handle container swap templates
- 825102B8: VMX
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
- 82298218/822982C8/82298380/82298430/822986A0: body-object (+0x929/+0x934) methods, owner class unidentified; 82297778/822969E8/82297B80 VMX
- 82314500: scalar-deleting dtor (vtbl 820E5958), unknown class
- 82314DF0: scalar-deleting dtor (vtbl 8208D508), unknown class
- 823163D0/82316548/82316B58: container (vtbl 820A1900) list-clear helpers, no owner evidenced (caller 822994E0 todo)
- 8231BBD8/8231CE88/8231D500: no owner class evidenced (823xxxxx unmodeled sub-module)
- 82248EC0/82248F30/82249090/82249100/82249728: std::vector instances (caller 82222F90)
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
- 821C3668: std::string temporaries with inlined _Tidy (cNavigationManager name lookup)
- 821B6970: ctor of unnamed class with two std::list sentinels (owner unevidenced)
- 821B7FE8: VMX + std::list::_Insert
- 82191750: 8215C6F8 called with 6-arg shape (conflicts with the 5-arg decl in AIUtil); arity unclear
- 821962E0: brain-state transition chain walk, owner unevidenced
- 821970B0: agent Reset override (caller 8219F2F0 thunk), concrete class unevidenced
- 82195E28: FixedVector inline layouts (+0xF0/+0x110 lists) plus path-object stack copy
- 82196A90: agent ctor vtable 8207DED8, class name unevidenced
- 82180170/821801D8 and the 8218xxxx run: Lua stack-push functor thunks (ScriptGlue only)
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
- 829AE2F0: Havok sector-walk statistics helper called by hkBvTreeAgent_CalcContentStatistics, owner type unmodeled
- 82A24608 / RawData family (82A0E8E8, 82A106F0, 82A2EC00, 82A30DC8, 82A6F050): XML-node child lookup 82A18768 + 82A231B0 loaders, owner lib unevidenced
- 8242B600 (deque iterator range ctor), 82295598 (std::string BoxSpin_anim temp): STL template, blocked
- 82164A50: XML attribute parse (UsePOI) with unresolved string stubs, owner unevidenced
- 823F0218: HUD_cEnforcerRating colour-flash lerp, VMX vector lerp (608 B)
- 823F0A00: HUD_cEnforcerRating scalar-deleting dtor
- 823D6920: HUD element update with unresolved (nameless) call at +0x18
- 823D7960: std::map find/contains template (82296D88/823FFFC0)
- 823D6480: HUD timer wrap/step with nameless math calls (fmod/floor) at 64A8/64F8
- 823D3038, 823D3460, 823D2B58: cImage-family ctors (vtbl 820A7DC4), exact owner (cImage/cMask) unevidenced
- 8247B738: cScalerManager dtor saving PerformanceScaler.ini (CEventId dtor, string concat, EH)
- 8247C158: cScalerManager reset + setscaler command registration (inline vector clear/memmove_s)
- 82445440: FILETIME -> wcsftime date string (%d/%m/%y), only caller 82445188 (save/storage info), owner unevidenced
- 82419FF8: left/right UI choice (XL singleton 821FA3D8 +0x430), owner unevidenced (callers SL_8241A6C0, 82632770)
- 82506610/82506700: .hrep log open uses std::wstring temporaries + cString::Printf; owner class unevidenced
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
- 82419098: iostream-derived virtual-base init (vbase ptr +0xC, vslot 0 then slot 1 + flag +0x70); stream class unmodeled
- 82418B00: XL_cPreference wstring/array element dtor-like (12 callers); unmodeled
- 82418C10: adjusted dtor of XL preference class (multi-base, vbase iostream, inlined list walk); unmodeled
- 82417FE8: cMemoryBlock dealloc pattern; owner unevidenced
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
- 82480128: vslot 0x51c gate + flag +0x7DE; class unevidenced (no named callers)
- 82480368/82480208/82480268/824803D0: pool-deleting dtor bodies (82480xxx); owner classes unevidenced
- 82481100: Havok timer-stream record (HK_TIMER log, 82492118); Havok internals unmodeled
- 824818D0: profiling-counter accumulate (+0x38 double, +0x4A count) after 82395940; owner (caller 82484E10) unevidenced
- 82483838: cDynamicBody-base range (82480000-82490000) fn calling 8224AE08; base unmodeled
- 824C47A8: vehicle method (vslot 0x1EC, 'BODY' lookup, +0x1970 member); class unevidenced, no named callers
- 824E43C8: Havok vehicle range helper; unmodeled
- 824E4670: cMemoryBlock dealloc pattern; unevidenced owner
- 824E4AD8: cMemoryBlock dealloc pattern
- 824E4B60: cMemoryBlock dealloc pattern
- 824E4D10 (848B), 824E5180: cEnvColLoader.cpp has no model (RW stream reads, 8254A6F8/8247EE90/824F0B18 unnamed); deferred
- 825031E8/82680648: wrapper over unnamed 82680648 (cStaticEnvironment attr helper); owner unevidenced
- 82504098: secondary-base thunk-style method (this-0x990 body vslots 0x4C4/0x4C0) calling 82543700; class unevidenced
- 82500BA8/82500C10: debug position HUD helpers (82500E20 4488B); owner unevidenced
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
- 825CD888: cMemoryBlock dealloc pattern (cWater release); 825CD150 cWater unmodeled fields, deferred
- 825C22C0,825C3828: VMX/cMemoryBlock (cShadows matrix build)
- 825F6358..825F7E70 small family (offset-align + sub-call layout helpers, e.g. 825F6E70): no owner module evidenced, callees 825F4E88/825F4E28 unnamed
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
- 82348138: vehicle damage morph apply (callees 823A3620/823A0580/823A0430 unnamed, 3 float consts, owner class unevidenced); 82166368/821C2608 cMemoryBlock/list
- 82334C98: crowdCacheRTW init, 3 unnamed callees, class unmodeled
- 823BD270: RWCommandBuffer load (uncompress + cMemoryBlock), 736 B
- 823B8638/823B8718/823B8810: resource-name parse helpers (level/dif/norm, .dds suffixes) for 823BB630 (CSystemCommands handler); owner file unevidenced
- 821E8058: cAIEvent debug string (wstring append + EH)
- 823FB248: XL_cGamerTile singleton create (Live singleton family)
- 823DE598: HUD timer-init wrapper; owner class (HUD_cPrompt-adjacent) unevidenced, signature mismatch with HUDTimerInit_82405C10
- 823DF300/823DF3E8/823E1600: HUD texture loaders (box/boxglows/PercentageBox.png) use std::wstring+EH temp, same as HUD_LoadScanStripTexture; blocked on wstring model
- 823FC580: HUD_cEnforcerRating-area ctor (0x18F-element array ctor 823FB7E0, unresolved call at C684, inline-new functor); class layout unmodeled
- 82341620: AmbientPedSpawnScript message handler w/ inlined intrusive-list node unlink; owner (caller 82340C58 unmodeled) unevidenced
- 82166368: cTraversalCallback init; cMemoryBlock stack temp + VMX vmsum3fp128 distance
- 82258800: VoiceSounds.apk loader (cString temp + EH, unnamed callee); blocked
- 82295598: BoxSpin_anim.anm lookup (cString temp + map find 82296D88 at this+0x191c); owner anim-manager class unevidenced
- 82164A50: attribute parse handler (UsePOI) with 3 unresolved callees + 8290FF18 + 82185C30; owner unevidenced
- 825E5C40/825F6E70: scalar-deleting dtor w/ cMemoryBlock pattern; serialize helpers w/ unnamed callees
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
- 823D3038: HUD element ctor (vtbl 820A7DC4, base 823D2B58, floats +0xEC..0x104; used by 823F30E0 HealthBar); owner class unevidenced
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
- 82173EF8/82173CC8 (+821751B0): Fun_Runtime container dtor/clear; owner file not evidenced (caller 8214ACE8 also todo)
- 823DB4B0/823DB628/823DCFD8 (+823DC188/823DC678/823DC908): HUD skill/health strip observer ctor+dtors; many unmodeled helper bases (823D2488, 823D6C10/6398, 8213BF98, 823FBAB0), deferred
- 82417FE8 (+82418068), 82414BC8 (cTactileFeedBackManager.cpp loader; cParser/lexer unmodeled), 82414848: owner unevidenced or deps unmodeled
- 82252068 (VMX lvx128 listener update), 822580A0 (audio debug queue; globals 82DE2458/82E437F0 unmodeled, owner unevidenced)
- 82250DE0, 822574F0 (audio shutdown; 82256FE0/8225D650/82257D50/82A496B0 unmodeled): deferred
- 82326038 (state reset, vtable-only, class not evidenced), 8225A828/8225F368 (VMX), 82325EC8 (lwarx atomic inc), 823DDAE0/823DD5E0 (HUD base deleting dtors; owner unknown)
- 82260598/82261E68/82262328 (audio DSP effect ctor + class-factory CreateInstance; vtbls 82085720/82085740; class not evidenced)
82275828 (152B ambient-sound start helper, writes this+0x368): owner class not evidenced; 82273098 (272B name lookup over list DAT_82de4fa0): owner not evidenced
8227FC60/8227F118/8227F318/8227FEF8/8227ECC8 (audio music-track XML parser): parser class + wstring helpers unmodelled, owner file not evidenced
8229EC68 (412B cCharacter init tail): needs unmodelled cCharacter layout (+0x1070/+0x1430/+0x2000 fields), 822B7DE0/822D36F0 unmodelled
822BAF90 (328B cCharacterMotion heading set): VMX (vmsum3fp128/rsqrte) + unmodelled layout
8231D9D8/8231BC58/8231CDB8/8231F308 (Memory.cpp hits): STL basic_string/vector allocate instantiations, no owner file
82428EC0 (340B XL_cStatistics): virtual-inheritance callback object ctor (vtbls 820ACAC8/820ACECC), class unmodelled
826A8940 (284B startup bik-file loader): cFile/XDK file helpers (8237A240/82743DF0/82742D18) unmodelled
82667238 (336B XUIFE_S_MM_cServerSelection ctor): virtual-inheritance screen ctor, many unmodelled XUIFE bases/helpers
82164A50/82185C30 (UsePOI/ComputeWith property parsers): owning AI class not evidenced, helpers 8290FF18/82AB5EA8 unmodelled
82166368 (332B cTraversalCallback init): VMX vmsum3fp128 + unmodelled layout
821448E8/821449F8/82144BA0/82144440 (debug script/spawn menu, 'luafile %s%S'): owning debug-menu class not evidenced
82146428 (768B AiTargetingScalars OnBeginPlay): lua call + wstring/inlined stack-frame pushes, unmodelled
82258800 (328B AudioPlatform VoiceSounds.apk header load): cString + cFile/overlapped reads with stack-frame temporaries, unmodelled
8225B5A0 (604B AudioPlatform xwb bank open): cMemoryBlock Allocate/AllocatePhysical select idiom x3 + cString/cFile temporaries; deferred
82ABF000-82B90000 small todos (36-220B): CRT/SEH unwind funclets using in_r12 frame (e.g. 82AD0880 lowio unlock); not representable in C++
822731D0 (276B text line reader on cursor +4, wstring insert): reader class unmodelled, owner not evidenced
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
824E91E8 (cObjectPathPhantom attach/unlink with intrusive lists): unmodelled phantom/owner layouts, float-first args
826156C0 (cSaveGame start-save flow): needs cGameSessionManager/XUIFE singleton layouts, unmodelled
82670408 (XUIFE_S_SI_cAbsorbtion populate friend tiles): unmodelled XUI observer/cPtr/vector layouts and member-function-pointer args
8225C538 (AudioPlatform stream service thread, 716 B): depends on blocked 8225BF00, 9-entry pending ring at 82D33BC0..BE8 and 3 event APIs (82A4FA70 set/82A499C0 stop) unmodelled; deferred
82262E30 (factory, 0x30-byte object, vtbl 82085760; same family as 82262328/82261E68): class unnamed, vtable xref only from the factory
82130318 (teardown of global list 82DE5228 with callbacks): owner not evidenced
82132DD0: cResourceHelper list pump; needs 821326B0 (blocked) and list erase 821CFDC0
821C6330/821C63A0: Save-to-file wrappers (vtbl +0x30/+0x2c) of unevidenced owner class near cNavigationManager; stream/cFile stack layouts unmodelled
821C7448: serializes two u16 + fixed-point u16 via cAIFileIO; struct owner unevidenced (no direct callers)
821CA800: nav-graph edge cost select helper (called by 821CD498); raw graph structs unmodelled, no owner evidence
823F51C0: VMX lvlx/lvrx vec3 helper, no owner
82201698: secondary-base thunk (this-0x1C, vtbl+0x40 then 82200680); class unevidenced
82202A80: load 26 u32 at stride 8 via cLoadStream::Read; owner unevidenced
82202AC8: save 26 u32 via cSaveStream::Write_Direct (pair of 82202A80); owner unevidenced
82204338: timer/accumulator helper calling 82201B20; class unevidenced
822580A0: pushes aligned 4x4 matrix into 0x70-byte debug-entry array at 82E437F0 (max 0x32); entry struct/owner unevidenced
8225A828: VMX velocity-from-matrix update (called by 82252150), no owner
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
8231D9D8 (+Memory.cpp 8231BC58/8231CDB8/8231F308): std allocator<wchar_t>::allocate/STL instantiations, no owner file
821305A0: VMX matrix scale/copy (cSpawnPoint area), no model
8213AD40/8213AD90: VMX vector-length thunks via vtbl slot, no owner
8213A7D0: allocator wrapper (cMemoryBlock via 823802D0 pool test, +0x18 user ptr) called from CRT/lib code; owner file unevidenced
8213BB60: byte-swapped 4x4 matrix read for HandleAttributes (19 callers); owner (attribute/blob reader) unevidenced
82144BA0/821449F8/821448E8: AI debug 'Scripts' listing page (FindFirstFile *.lua into vector of 256-char names + sort); page class and vector layout unmodelled
82144810: deleting dtor of a cDebugPageHandler-derived page (vector at +0x10, base vtbl 820A1B44); leaf page class/file unevidenced
821427F8: deleting dtor vtbl 8207C7E4 freeing via allocator fn ptr at 82BA2BFC; class unevidenced
82140D80: deleting dtor vtbl 8207C68C (no src references), class unevidenced
82159FE0/82150F50: deleting dtors (4 cVector-like members at +0x10 stride 0x10; base vtbl 8208E040) owners unevidenced
8238DD00: GameManager (DAT_82de27e4) team-switch routine, GameManager layout (+0x2fe/0x410/0x498) unmodeled; 8213AD40 vtable-only thunk, owner unknown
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
82209508/82209618: race-progress ratio compare (likely rooftop race, caller 8220B430), helpers 82209D10 unmodeled, owner file bracketing weak
82130318: global callback-list teardown (DAT_82DE5228/522C), no global modeled, owner unevidenced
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
823921D8: GOM::cGameObjectManager ctor (0x2C0xx-byte object, sub-objects 8239B550/8239B950, 3 console cmds); GOM class unmodeled
823909B0: std::_Uninit_copy-style template instance (elem 0x40, ctor 82390888); element type not evidenced
8236F4B8: global event handler (ids DAT_8307100c/DAT_831a4688, vector DAT_8306d7cc); owner not evidenced (near cCrowdPhysicsManager 8236E660 but no link)
8236F420: deleting dtor of listener class (vtbl 8209DCE8, handler 8236F4B8); class unnamed, 827101E0 arity conflict
82261E68/82262328/82262E30: audio object-factory table entries (table @82072768, 400-byte object, ctor 82260598); object classes unnamed
82140D80/82144810: deleting dtors (vtbl 8207C68C; base vtbl 820A1B44 vector owner); classes unnamed
82150F50: deleting dtor (vtbl 8207B3B4, body 82142728); class unnamed
82414848: input action-name map lookup (map @83085658, used by ConsoleCmd_minp); owner input class not evidenced. 82419098: virtual-base iostream-style helper, class unnamed
8241A338: dtor-body clearing wstring arrays (+0x9C x4, +0x1E4 x10); class unnamed
82428EC0: XL_cStatistics op-object ctor with virtual bases (vtbls 820ACAC8..); XL virtual-base objects unmodeled
826A8940: startup.cpp bik/media file loader (cFile::Open + physical alloc, globals 82DE4F20/28); cFile and 8274xxxx calls unmodeled
82340338/823401D0: crowd helper structs (iterator over DAT_82D7B630 table / 0x37-byte zero-init); struct types unnamed
82340268: crowd cache query (buffer from 82A24880 with unclear out param, tables DAT_82D7B634/638); unclear signature
- 823921D8 (516 B): cGameObjectManager ctor; members at +0x10 (8239B550), +0x20040 (8239B950), 830747A8 static, console cmds listpt/sizeof/classhierarchy; sub-member types unmodeled.
- 8239BF58 (std::ios deleting-dtor thunk), 8239D240/8239D358 (Lua glue, ExposeGetVector3; registered via table at file 0xfa9f0): owner class unnamed.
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
823BD900: far-headlight loader (d:\headlights.hdl, fscanf-style); owner class unnamed (only evidence is ConsoleCmd_reloadfarheadlights)
8231D9D8: std::allocator<wchar_t>::allocate (overflow check + _Raise + operator new(n*2)); STL template family, hint Memory.cpp unreliable; not a cAllocator instance
823A0890: serializer (82A01110/82A01210/82A00FB0/82A01228 stream writes, header bytes 1,3,0,0), owner class unnamed
823A1060: ctor of class made by MakeNew_823A0F60 (named CEntity.h in csv, no CEntity source/class modeled; vtbls 820A4158/820A4190, 3x4 float matrix at +0x40)
823A2D20: compiler-generated cNodeInfo::operator= (0x70-byte copy); implicit in cClump.h, no source to write
823A2410: prefetch+frame-update helper (statics 82BA8EC0/82D852B0, 823A2130/823A1DC8), owner unnamed
824CCA98: all-wheels-within-radius check (this+0xD54 wheel table, +0xFE0 transform array stride 0xC0); no string use in body, caller 82481028 is in 8248xxxx not cLandVehicle; owner unevidenced
8241A6E8: serializes this+8 object through a stack SaveGame::cSaveStream (chunk 0x15, 8254D558 = unmodeled EndChunk, no csv row) into this+0x200 (max 0x3E8 bytes); this-class has +0x200 buffer, overlaps XL_cPreference name list (+0x120..0x260) so a different class; owner unevidenced
8241A7B8: load counterpart of 8241A6E8 (cLoadStream chunk read), same unevidenced owner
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
8238ED78/8238FD70: cGameManager-derived handlers (this+0x2AC/0x2B0/0x2C0, calls Virtual_134) but not in cGameManager vtable; derived-class owner not evidenced
8241A338: clears 10x wstring@+0xA4(0x20) and 4x@+0x2C(0x1C); overlaps XL_cPreference recent-name array (+0x120), so different class; owner not evidenced (caller Linear_8241A400 migrate-only)
8241EFD8/8241F0F8: LiveUpdate stream/deque dtor + pair-iterator erase helpers; unmodeled STL family, no owner
82400AB0/82400D10: std::list/hash-table clear+erase template helpers (HUD message list); no owner
82480128/82480268: no strings/owner evidence (vslot 0x51C check; allocator-pool container dtor)
82484300: attribute parser (CSystemCommands/COL/strupr) on sub-object at +0x290 of cTransformingCar/Truck and +0xD0 elsewhere; sub-object class unnamed, 640B
82539268/8253E3D0: asset-registry RX2 lookup (list head 82DE4FA0, sibling 82539308 not written) and MediaAccessCtrl/thread-sync queue ctor; owner files not evidenced
8236C868: weapon hit effect (SFXWP047_Hit_UnderWater), sole caller 8236CD38 (5844B, unowned); 772B, deferred
8245F520/8245F998: replay-stream readers for HOSTING/CONNECTING session states (cReplayBinInReader); owning net-state class not evidenced (callers 8245F670/8245F7C8 unwritten)
82445440: generic FILETIME->wstring '%d/%m/%y' formatter; 82467AA0: replay reader for 'CNC' net state; no owner for either
8245E1E8: loads d:\exporterout3b.bin (magic 0C0DF00D, 0x130-byte records, globals 82C623B0..B5); standalone debug loader, owner file not evidenced
82504188: nearest local-player session to a position (GSM 82DE27E4 +0x418/+0x41C); free helper in the 8250xxxx region, owner file not evidenced, VMX dot
825068E8: sends one of two messages (830A3478/830A3480) by flag bits at +8; owner not evidenced (near .hrep replay-log functions)
- 8256EE28/8256BE60: owner ST_cFile.cpp (subtitle) but need unmodeled stream/std::wstring wrappers (sub_8261F090/826211C0/82382308; sub_8213C638 string ctor); deferred
- 82599A58: owner cTrainingRouteData.cpp but Fun_Runtime::cParser body decompiles with unmodeled helpers (82599610/8237CC00 family); deferred
- 826A8940 (startup.cpp): MSGS.bik loader via cFile::Open/ReadFile/AllocatePhysical, arg is index into path table 82BA6E60; helper arities (sub_8237A240/82743DF0/82742D18) unmodeled; deferred. 826A8B68 (1080 B) deferred
- 8270FD48 CEventId::Register (736 B): needs 82AB6918 string build, 82710708 table insert, 823816E0 alloc, global bucket table 832855C8; deferred (S171)
- 82130318 (static list/delegate teardown 82DE5228/522C), 82131698 (slot comparator, vslot 0xD4, no owner), 821314D0 (cActivityManager reset: needs 8213CB58/821352A8/82132DD0/82132248 + list at 0x304): deferred (S171)
- 82131758 / 821314D0 cActivityManager per-frame/reset (628/452 B): need 8213CB58, 821354C0, 82132248, 8213A900 sort, 82139178, 824578F8 list ops and the 0x250C slot array model; deferred (S171)
- 82605F08 cWorldManager::IsCollisionLoadedAt(Vec3, f1 extent) (96 B): needs functor thunks 82605EE0/82603518 + 82136C90 spatial query (504 B) unmodelled; header sig lacks the float (f1) arg (S171)
82209618/82209508 (cRooftopRaceMission distance-to-checkpoint + progress ratio): VMX vmsum3fp128 distance loop, sret Vec3 vcall on checkpoint (+0xC-0x20 slot 3), cAITriggerZone::IsInTriggerZone arg types, vtbl +0x490 on player; unmodeled Vec3/VMX style in raw-offset file.
8220B870 (612 B, %leavingplayer%/%remainingplayer%): deferred, RooftopRace_GetPlayerBase + many unknown helpers.
82200198/82200680/82201698/82201760 (8220xxxx small virtuals near cCheckPointMission/RooftopRace): no owner class evidenced (no strings, no vtable xref in src); left todo. MIGRATE_ONLY.txt checked: only shared/core/LinearFuncs*.cpp relevant, not touched.
8220A810 (652 B): Live::cSingleton, 64-bit stores, class-registry hash walk; deferred.
82258800 (VoiceSounds.apk loader; only caller is migrate-only Linear_82B0FCE8, no owner), 82295598 (BoxSpin_anim.anm lookup method; anim/camera class unmodeled): left todo.
82506610/82506700 (helicam record/playback file open, .hrep): helicam module has no evidenced owner file; only consumers are ConsoleCmd_recordhelicam/playbackhelicam.
825068E8 (sends msgs 830A3478/830A3480 by flag bits of *(this+8)): owner class not evidenced. 82503218 (axis-angle helper, callers cPlayer 82500E20 and 826A7AD0): ambiguous owner.
82507130 (268 B): console cmd 'give weapon by name' (cParser + LinearHelper_823925C0 + sub_822B7210); no owner file evidenced (not in cDebugConsoleCommands*); not registered.
825092B0 (208 B): callback walking a container from 8213BD68 comparing +0xA0 to player entity; owner/container type not evidenced.
82507240 (296 B): handler with this=r5-0xab8 builds unknown 0x90 stack struct via sub_82317E18 then vcall 0x114 on entity; struct/owner not evidenced.
82507688 (316 B): console cmd (swscanf + cGameBase::SetHealth, clamps to +-health); sibling of 82507130/82507240/825077C8/82507900 = unregistered local-player debug console cmd family (this=r5-0xab8); no owner file/registration evidenced.
821348D8 (160 B): Vec4 stack temp via lvx128 (VMX) + 821349D8; Vec modeling needed (cActivityManager caller).
822056B8 cRaceMission::SpawnMarkerEffect (304 B): VMX matrix scale (vmulfp128/vspltw) + SpawnParticleEffect; needs matrix/VMX modeling.
822066D0 (292 B, cRaceMission area): finds nearest checkpoint within radius via vsubfp/vmsum3fp128 distance-sq; VMX Vec modeling needed.
82204458 (244 B): vector<cDistributionEntry> erase/insert template instance; not modeled.
8231D9D8 (116 B): std::allocator<wchar_t>::allocate instance (overflow check + _Raise + operator new); STL template, no owner source file.
8242B600 (104 B): container range-erase helper (iterator pairs on stack, 824487A8); STL template instance, string hint belongs to caller; no owner.
824C47A8 (144 B): vslot 0x1EC then bone 'BODY' lookup (8247F3D8) + vcall 0xC on +0xB0; class with +0x1970 member not evidenced.
825031E8 (44 B), 8250D1C8 (72 B): tiny wrappers around unmodeled 82680648 / 8250CFB8 (6-entry GOM prototype resolve loop); no owner evidenced.
82516250 (104 B): builds a cSpawner (proto,pos?,arg) + GOM Spawn; callers 82514900/825162B8/82516390/825165A8 unmodeled, owner class not evidenced. 82519140 (128 B): no calls/strings, no owner.
82201B20 (412 B, cMission spawning): RNG LCG on g82DE2368 + cInfo::RetMatrix 4x Vec4 copy + 822037F0; needs cMission spawn-entry/Matrix types. 82201348 = cMission dtor body, 821FEFF0 = derived-mission dtor body: need dtor modeling.
8220DDD0 (cCheckPointMission dtor body), 8220D8F8/8220F050/8220FB08/8220FFA8/8220FD28 (pool/vector template helpers): dtor/STL template instances, no owner source.
82210770/822107F0/82211C78: STL string/Memory.h template helpers (std::string _Tidy/assign wrappers), no owner source.
82212878/82212A88: Lua C-function bindings (lua_touserdata/tonumber), no callers, no registered name string; owner unevidenced.
82335A98 (484 B), 82343ED8, 82332EC8, 82330038: crowd physics internals, many unmodeled globals/matrix helpers; deferred.
82334398: crowd physics hash-grid lookup, VMX compare/vmsum3fp128 modeling needed; deferred.
82469050/824694D8/824696A0/82469218 (CWNet sync-entry cluster), 8246A5C0 (616 B, many unmodeled callees), 8246AB78 (1236 B), 8246B890 (700 B ReceiveType27), 8246EA58 (std::_Tree insert): deferred, unmodeled vtable interfaces / size.
8237DAB8: generic tracked-pointer Set (old->slot1(holder), new->slot0(holder)), 27 callers, no owner.
82428EC0: XL_cStatistics async-task alloc (virtual-inheritance object vtables 820ACAC8.., unmodeled class); deferred.
82166368: cTraversalCallback init (cMemoryBlock alloc + VMX distance), unmodeled 82167F08; deferred.
8266DD30: XUIFE object unsubscribing two Live::cSignal slots (+0x3c/+0x84), class not evidenced.
826E1AC0/826E1828/826DD880 and other Xui* 8269xxxx-826Exxxx small fns: XDK xuirun library code (see learnings 2026-12-14, 2026-12-17); not written in our sources, marked only via work/libmark.py when name is unique.
8213AD40/8213AD90: virtual-slot 0xBC length-squared (VMX) getters, owner class not evidenced; left todo.
8213E4F8: 0x60-byte float-struct ctor (shared, 6 callers across classes), owner not evidenced; left todo.
8213CCC8: array-of-0x14 container dtor (vtable 82075170->82075178), shared by 5 classes, owner not evidenced; left todo.
82144810/821448E8/821449F8/82144BA0: debug 'Scripts' directory-listing menu (luafile %s%S, D:\Scripts\%s*.lua); owner class/file not evidenced; left todo.
8214C940 (cCharacterEntityIF, posts event 16 + calls 823CBA98 on +0xC68 + virtual 0x18C): report fields +0x68/+0x80/+0x84 and 0xC68 member unmodeled; 821471C0 (cAiManager message handler): event-id globals 831A4680/4698, 830BE940/948 and callees 82146428/821472F8 unwritten; left todo.
82154428: free-function-style Init helper (out RetVal, entity, proto) on cCharacterEntityIF/cAiPlayer chain, caller 8214B590 todo; owner/signature unconfirmed; left todo.
82169D28/82169F38/8216A460/8216A510 (traversal request helpers filling global 82DEE200 / calling Kynapse 82A2xxxx): owner within cTraversalService not proven, unmodeled request struct; left todo.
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
- 8229FD08/FDB0/FE28/FEA0: character-side forwarders into cActionManager at +0x1430 (+0xF4/+0xF8 attached objects, vtbl slot 0x44); owner class (8229F range) unevidenced.
- 822823D8: std::map<string,...> node insert helper (called from 82281F20), library STL instance.
- 82297F10: Havok-style array-owner dtor body (frees arrays at +0x1A0/+0x1AC with flag-bit capacity, then 82297B80); 11 callers; class unevidenced.
- 82167AE8/821625C0: AI-node helper (cPointLockQuery scan + AddEstimatedAiTimeForJob(6) + 82492A58) called from 82166C70 (cAiNodeFactories family); node class unevidenced.
- 82163078..821645E8 (16 fns): Kynapse KaimSkel big-file reader family (owner file ai/kaimskel/rsaibigfiledatareader.cpp per string at 821638E8; allocator wrapper via cMemoryBlock::Allocate(Physical), cAIFileIO::Read); needs Kynapse types, no src file yet.
- CORRECTION to the 82163078..821645E8 line: only 82163680 and 82164020 (+0x8000-range reader state, singleton 82DE2388) are evidenced as rsaibigfiledatareader.cpp; 82163078 is an agent hysteresis check (class 82DECFAC), others unevidenced; 82164318 is a deleting dtor (member at +0x10 via 8213EC88).
- 82164108: Kynapse callback-table filler (SDK interface struct of ~20 fn pointers into 82163xxx/82164xxx, cAiManager+0x1B8 sizes); needs those callbacks written first; called from 82162358 (game.kbf).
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
- 82529FE8: listener callback twin of 82522110 (SetMotionType 2 on prop=listener-0x840, vslot 0xC if flag +0xBB); same unmodeled listener base
- 8252AA20/8252AAA8: callback functor (this unused, r4=listener at door+0x840, calls 82525090, vslot 0 of obj +0x910); functor class unmodeled
- 8252CE70/8252D870/8252DB38: STL list/vector helpers (8252D768 insert, 'list<T> too long'); library code
- 82530290/825302F8: same +0x840 listener-callback functor family (82525090 + vslot 0x28C); skipped
- 82531690: sets 3 light-ref floats (+0x7C..0x88 of objs at +0x964/968/96C) after 82517FF0; likely traffic-light-like prop but class size/members not evidenced
- 82531D18: compiler-unrolled 2-iteration loop (825042B0/82130998 getters, vslot 0xC on +0x20 subobjs); owner not evidenced
- 82679E00 (L"Start %d" XUI screen helper): screen owner file not evidenced (neighbours 82676160 Music, 826731D0 Save); skipped
- 82640FB8/82641080/8263xxxx map-screen helpers: map screen owner file not evidenced; skipped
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
- 825172F0 (cProp::Init-like: cDynamicBody::Init + float clamp consts at 820722CC, MI vtable calls; needs cProp layout)
- 82523AA8/82523CF8 (hk constraint-data ctor/creator, vtable 820C0B24; Havok owner unevidenced)
- 82543460/825433A0 (5-byte savegame record read/write at +8; owner class unevidenced)
- 824E57D8 (shape-type lookup via vtable slot2 ==0x18/0x10; owner unevidenced, callers TtcRayCast)
- 8233B2A0 (crowd/object shader+constants init at 83058B00; vector const inits, 8233B520 helper)
- 82341620 (ambient ped spawn script runner; inlined tracked-ref dtor, owner file of 82340C58 unevidenced)
- 8238DD00/8238E4A8/8238E750/8238D4A0 (RollIt-area team/sphere logic using game-state global 82DE27E4 +0x2fe/+0x416; owner class unevidenced)
- 825B0218 (vfx shader-pair compile helper with macro stack buffers via 825B0028/825B0180, virtual +0x14/+0x18 entry names; vfx shader base class unevidenced)
- 8227ECC8-8227FEF8 (music_text.xml XML parser family; no owner file evidenced)
- 82258800 (VoiceSounds.apk header loader into audio globals 82BAE150; 4-arg cFile::Open, owner unevidenced)
- 8241C8F0, 8241CB10, 8241CDF8: XL_cSession async-op starters (virtual-base cUpdate subclasses 820ACF98/820ACFE8 ctor/vtable inline + stack param object); needs unmodeled Live op classes
- 8242B600: leaderboard-writes-canceled STL deque iterator range helper (calls 824487A8); STL internals unmodeled
- 8245F520, 8245F998: HOSTING/CONNECTING state replay reader (82DE3F90 globals, RWS 82537xxx); owner unevidenced
- 82506610, 82506700: .hrep helicam recorder file-name builders (callers ConsoleCmd_recordhelicam); owner class unevidenced
- 82959520/82959600/8295CF88/82960588/8299C878/829AE2F0/829AE538/829D46D0/829DD3B0/829DE178/829E65C0/829EF498 etc: Havok internal inline-profiler-scope functions (hk timer strings); owner Havok source files unmodeled
- 82200458, 82200680, 82131698: unowned helpers (secondary-base this-adjust / comparator), no caller names
- 82203428: flag-clear helper (+0x64 bits) near cCharacterInterface callers; owner class unevidenced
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
- 822ACF68/822AF8C8: cCharacterController internals using Havok/VMX stack args (829D3580, vmsum3)
- 822B3B30: VMX128 contact-normal accumulation with 0x1E0 stack struct
- 822B8628: std::string stack temp (8213BF98/82282AB0)
- 822B76A8: VMX vector normalize + viewcone check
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
8229CB18 cCharacter-derived ctor (vtables 8208B8A0..); deferred, ctor/dtor run 8229B0B8..8229EB40 needs vtable modeling
822A8ED8 VMX128 local vec + allocator 82D1AEE8 vslot 0x10 + 82956810 (owner unevidenced)
822B08C0 float getter via this+0x200 char (+0x15D4/+0x1534, vslot 0x16C); owner unevidenced
822A3640 cCharacter stream write via local 8213E760/EC88 helper (unmodeled); deferred
822A7810 cCharacterController dtor body (vtable 820E5958, 822A8BC8 base); deferred
822A46C0 cCharacter secondary-base (this=char+0x2D0) message handler, vslot 0x134 + cHud::PostMessage; deferred (large)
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
- 824DDB58: vehicle damage-impact helper filling a ~0x80-byte stack param block for 82375558; param struct unmodeled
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
- 82334C98 (crowdCacheRTW cache entry add): VMX vor128/vaddfp128 on this object.
- 8233B2A0 (crowd object shader init): VMX tail (lvlx/stvx constants), skip.
- 82332600 (crowd car texture load from crowdConcat.ccf): unmodelled stack structs/cMemoryBlock inlines, 664 B; deferred.
- 82201698: secondary-base adjustor thunk (this-0x1c vtbl+0x40), owner unevidenced.
- 82201760: small virt-0x40 + 82200520 forwarder, owner unevidenced.
- 82200458: float return/args dropped by decompile, owner unevidenced.
- 82202AC8: save-stream loop over 0x1a items, args dropped, owner unevidenced.
- 8220B870 (cRooftopRaceMission leaving-player; 612 B): std::string temp + localised string + vtbl 0x7c, deferred (needs string/NotifyCustomEvent modelling).
- 82258800 (VoiceSounds.apk header load): cFile/std::string inlines + unmodelled globals bae45c..bae47c, owner only address-adjacent; deferred.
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
- 8221BE08 (cCharacterAnimation track-set helper using 82215278 on 0xB0-stride tracks): track struct unmodeled.
- 822226E0/82221FF8/82221718..: owner unevidenced (DAT_82de23d4 globals block / unmodeled); 82248EC0,82249090,82249100,82249728,82249BD8: STL instantiations, no owner.
82530198 owner unproven (address-adjacent to cAgencyGaragePlatform only; +0x8D0 tick increment, calls 82524028)
82640FB8 and 82641080 (XUI MainMap SupplyPoint screen helpers): owner class not evidenced, whole 8263xxxx-8264xxxx frontend screen unmodelled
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
82567280: 8-byte save-array helper (base+0x2c+idx*8), owner cTODNotification/cTimeOfDay not evidenced
82593360: sets +0x2b0/+0x2e0 then calls cObjectPathPhantom 824E91E8; no caller/owner evidence beyond cVehicleTrainer address neighbour
8229B1E0: dtor body (vtbl 8208B280, member +0x24B8 particle refcount, +0x2360 sub-obj) called by DeletingDtor_8229B178; class owner not evidenced (not cCharacter 8208B1D0 / cCwTransCharacter 8208D218)
- 8265DC68/8265DD88: free (no this) helpers next to cGameOptionsStore (singleton accessors/lookups, 12 external callers); owner file not evidenced -> left todo (range 82620000-826A0000: all other candidates are std:: template instantiations or trivial-virtual stubs).
82436818 (336 B, Live singleton ctor: cUpdate base + two empty std::map members; owner class not evidenced) and 823A2D20 (VMX 0x70-byte copy ctor, GameRenderer, owner type unknown): left todo
- 8252AAA8/82525878/82522308: take r4=obj+0x840 subobject; owner class not evidenced (cTrafficLight/cMovingPlatform/cPrismaticTrigger unproven).
- 8252B130: calls 8252B450/vcall 0x400; owner not evidenced.
- 82516970, 8252DB38: generic container/for_each helpers; owner not evidenced.
- 8251DE60 (cTransVehicleDamageProp ctor), 825327E0, 82532D48, 8252E540, 82503218: VMX/float-heavy, skipped.
- 82503340 (cPlayer): callees 825482B0/82439DD8 unmodeled, AgentSkills.sav save logic; skipped.
- 8247F988 (224 B, pooled-object deleting dtor, base 82957EE8, type 0x24, lists at +0xA8/+0xC0): owner class not evidenced (not cWaterProfile, whose dtor is 82499680).
- 82480208/824803D0 (pooled-array dtors, vtable 820E5958): generic container dtors, no owner file evidenced.
- 82480750 (vcall 0x51c + byte 0x17C5) owner cLandVehicle vs cCar not evidenced; 82481028 (secondary-base thunk, this-0x3ABC, calls CheckWheelsClear) owner cTransformingTruck vs cTransformingCar not evidenced.
- 823D0350/823D3038/823D6920/823DAC88/823DB628/823DD5E0/823DDAE0 (HUD range 823D0000-82400000): small HUD-element dtors/ctors with no evidenced owner class/file (vtables 820A7B4C/7BEC/7DC4 are shared HUD bases; no source_paths evidence). 823DAC88 also has ForEachReverse loops (not templated).
- 822C5FD0 (124 B, dtor-like: vtable 82075144, clears global 82DE258C, optional cMemoryBlock free): owner class not evidenced; left todo.
- 824EC2E0 (264 B, search of global 82DE3F28 player list [+0x10..], returns bool + out float): owner class not evidenced; left todo.
- 82532D48 (272 B, spawns particle effect, this+0x98/+0x1B0/+0x1B8): owner not evidenced (82532xxx range holds both cLift and cSpawnPortal); left todo.
- 82168E50 (444 B, 0x30-element intrusive vector push at +0x3A0): owner class unevidenced (no callers/strings; not AddTargetPosition 8213F550); left todo.
- 8229E920 / 8229B0B8 / 8229CB18: 8229E920 is a no-arg base ctor (vtable 82089E20) not evidenced as cCwTransCharacter (that ctor is 8229C420); 8229B0B8 (vtbl 8208B280) and 8229CB18 are other derived ctors; owner files unevidenced; left todo.
- 82480750 (vcall 0x51C + byte +0x17C5) / 82481028 (this-0x3ABC thunk to CheckWheelsClear 824CCA98): owner class unevidenced; left todo.
- 82284170 (vec4 accumulate from camera slot +0x110/+0x120/+0x140 and floats +0x19B4/+0x19B8) / 82285058 (camera-slot copy + tan FOV projection terms, slot stride 0x60 indexed by 82BA9060): camera-area but owner class/file unevidenced (not cCameraManager.cpp-proven); left todo.
- 822B76A8 (cos, caller CheckAngle538) / 824818D0 (called by 82484E10) / 824C5580 (cGameBase-like tick: base 824D1238, vcall on +0x13A0, double accumulator +0x38, count +0x4A; only caller 824E0708 has cCheckSum/cWheelGroup strings): owner unevidenced; left todo.
- 821617F0, 821F1900, 824B6E98, 824CD388, 82564E10, 8239B3B0 (vector push_back template inst.): no evidenced owner file (no hints/strings/class callers); left todo. 82468310 (inlined deque copy, 64-bit math) and 825CDAA8 (VMX polygon clip, cWater) skipped as non-trivial.
- 82480A18 (base ctor of cTransformingCar/Truck, vtbl 820B4AB8, inits to +0x3030 > cCar size 0x1BA0): owner class unevidenced (not cCar).
- 82362278 (dtor body, vtbl 820991D8, base of cSmokeGrenade; ctor 82362010): class is not cGrenade (vtbl 8209A390); owner name unevidenced.
823583C0 (vtbl 8209B0D8 ctor over cCWWeapon base 8235FD90; not cCWFirearm's 8209B6A8): owner class not evidenced
8235E5E0 (vtbl 8209A3F8 no-attr ctor, 400 B raw matrix init): owner (cCWSatchelCharge?) only address-neighbour evidence
82185C30 sub_82185C30 ('ComputeWith', POI/anim cost helper; owner class not evidenced, callees 82A1C9F0/8290FF18/821796C8 unmodelled)
824F47D0, 824F7530 (Config\InterestingObjects\Types\AgencyVehicle/AgencyCharacter registration; owner class (cAgencyVehicle/cAgencyCharacter?) not modelled/evidenced)
- 822016E0: state-counter thunk in 5 slots of one vtable (0x83d5c); owner not evidenced
- 82202A80: save-stream read loop, vtable 0x83d5c slot 253; class of that vtable not modelled
- 82203428: flag-clear helper called from cCharacterInterface and cGameBase; no owner
- 82204458: vector erase by id at this+0xE4; owner not evidenced
- 8250A678: secondary-base thunk (this-0xAB8), no vtable owner
- 825031E8: 2-arg wrapper of sub_82680648, no owner evidence
- 8250EE50: std sort median-of-3 helper; library
- 8250FB00: VMX lerp helper
- 825116A8: dtor body of DeletingDtor_82511640 (vtbl 820BCF48); class unmodelled
- 82513DE8: ctor of cOctree subclass (vtbl 820BCEDC); class name unevidenced
- 82514B20: cPopulationManager vtable slots 99 and 111 (same function twice)
- 82516250: free wrapper of sub_82391F58, 4 callers
- 82517728: shared slot 64 in 4 vtables (base 82481B80)
- 82519078, 82519140: shared slots 71/72 across 4 vtables (base 82481B80)
- 82519FB0: secondary-base thunk (this-0x480); 8251A930: shared slot 279 in 3 vtables
- 8251ADE8, 8251E370: shared slots across vtables BE4D4/BEA34/BF014
- 8251C4A0 (vtbl BE4D4 slot 325), 8251CFA0 (vtbl BF014 slot 302): class unmodelled
- 82523CF8 (vtbl C0AF0 slot 19), 82522110 (shared), 82523AA8/82525090 (no vtable): class unmodelled
- 8252B220: cTrafficLight member (396 B, VMX matrix copies + SetColour); skipped as VMX-heavy
- 8252AA20, 8252AAA8: secondary-base thunks (this-0x840), vtbl C2B44
- 82531D18: helper only called by todo 82531880 (cLift?); no vtable/owner proof
- 82532D48: particle spawn w/ VMX matrix mults, vtbl C5114 slot 118; skipped
- 8256A590/8256A6B8/8256A730: save/load slots 13-15 of vtable at 820C7710 (adjacent to cRPGGlobalsInterface 820C770C; class not evidenced)
- 82581CA8: dtor body of Dtor_82581BF0 (only DeletingDestructors); 82581530: list helper; no owner
- 8247E350: cStarPickup-area update (float/matrix heavy, calls sin/cos); skipped
- 82297F10: 11 callers (pooled-object dtor helper), shared; 82284170: VMX
- 8252CD10: deleting-dtor wrapper of a manager class (vtbl 820C1960); 82526F38: shared slot 243 vtbl C1384
- 82525578/82525738/82525878: cPrismaticProp secondary-base thunks (this-0x840), shared vtbl C0B44; 82529A68 vtbl C1F9C slot 21 unmodelled
- 8238DF88/8238DE98: zone-base load slots 120/121 (vtbl A081C), shared by cJammerZone/cRollItGoalZone; no single owner
- 826034A0 deleting-dtor wrapper (cLOD4Environment); 82603708 MakeNew-style; 826063B0/82606800/82607720 cStaticEnvironment-tagged, no vtable, owner unevidenced
- 826063B0: free fn, walks world entity list + calls 82136C90; owner unevidenced (cStaticEnvironment tag unreliable)
- 8265DC68 (ctor w/ iostream-style virtual base, calls cGameOptionsStore::Reset - owner unclear), 8265DD88 (free fn on singleton +0x6C4, character-model select; owner unevidenced); nbr tags unreliable
- 8247F988 deleting-dtor wrapper (0x24-size pool free); 82466220/82467AA0/82468310 cNetCommManager-tagged, no vtable, unevidenced
- 8231AF68 float-heavy effect-fade, caller 8231A3B8, owner unevidenced; 82317F80/82325EC8/82325FB8 no vtable, unevidenced
- 82140D80 deleting-dtor wrapper; 82173EF8 container-clear helper (caller 8214ACE8) owner unevidenced; 82150F50 no vtable unevidenced
- 823CD268 dtor body (4 vtables, inline vector erases) only referenced by DeletingDtor_823CD200; owner class unevidenced
- 82400858/824009C0 std::map lower_bound/insert templates (HUD wstring map)
- 824058A8 std::wstring substr/assign helper (library)
- 82481028 secondary-base (this-0x3abc) cTransformingTruck thunk-like; 824BE218 secondary-base + std::wstring (this-0x18/-0x58)
- 824BC180 secondary-base (this-0x3630) cTransformingCar; 824BE370 slot 13 (this-adjusted)
- 824CBC20 (cLandVehicle slot304) and 824CD388 (cTruck slot339) VMX
- 824EB550 accesses this+0x2A0 (> cWaterZone size 0x1A0): adjusted/other-class this; unevidenced
- 824F2BD0 vtable 0xB84FC slot101, owner class unevidenced (cPlayer tag unreliable)
- 82202AC8 writes 26 floats stride 8 from this+0x14+idx*4 (>0x70, not cMissionSpawnInfo); owner unevidenced
- 822253A8 float-heavy anim fn, vtable 84AB4 slot181 (not 1DActions vtable 84C94), owner unevidenced; 8223BBD8 slot160 same shared vtable
- 82298198 virtual +0x330 wrapper returning a 16B vec (VMX copy); 822C5FD0 deleting-dtor wrapper
- 822C19F8 deleting-dtor wrapper
- 82691510 std::list insert-range template; 826A4198 cZoneManager-ish checksum accumulate on secondary base (this==0x40 null-adjust), owner unevidenced; 82680C20 slot 409 trivial-virtual group
- 823969E8 vtable 7F90C slot67, struct-by-value args to 82317E18; owner unevidenced
- 8239B3B0 std::vector push_back template; 8239BE78/82396D50/82391530/82392448 unevidenced
- 82201B20 matrix-copy spawn loop (float/VMX-heavy, rand); 82201698 secondary-base (this-0x1C) IF2 thunk
- 82202730 dtor body of mission manager (DeletingDtor_822026C8 only), 4 vtables
- 82509380/82509508/8250A060/8250A270/8250CC40: debug console command handlers (free fns, secondary-base this-0xAB8 checks); source file/class not evidenced (cSummoner.cpp only evidenced for 8250B518 by string)
82537280 (156 B): replay record writer helper {id@0, cReplayBinOut*@4}; class/file not evidenced (called by 18 WriteReplay fns); 82537398/825374F8/82537A68 same family, unmodelled
82537A68 (164 B): replay file/buffer close helper (handle@4, buf@0x10, mode@0xC=2); owner class (BinIn vs parser vs text writer) not evidenced
82535460 (spew-handler hook), 82535A28 (static, uses g_cReplay@82DE3F94): replay statics; owner member-ness not evidenced
82513DE8 (156 B): population octree ctor (cOctree subclass, vtbl 820BCEDC); class name not evidenced
8252AAA8: secondary-base thunk (this-0x840)
825434C0 (268 B): ctor of unnamed class (vtbl 820C76FC/820C7708, 4x sub-objects via 82542E38, called from 8229B0B8); class name not evidenced
821348D8 (160 B): virtual +0xB0 on this + gap_821349D8; owner (GOM-adjacent) not evidenced
82537398/825374F8/82537320: base64-style text encode of a {data*,size@4} blob (used by NETMSGS 8246C750); owner class not evidenced
82429748 (360 B), 8242B600: leaderboard manager (Removing/Refreshing Leaderboard Stat strings) class/file not modelled or evidenced
82391530: supply-point name lookup (VMX, std::string); owner not evidenced
825116A8 (196 B): dtor body of unnamed class (vtbl 820BCF48, DeletingDtor_82511640 in migrate-only file); class not evidenced
82173648 (212 B): not in any vtable; address-neighbour of cDangerousObjectManager only, owner not evidenced. 821716C8: VMX matrix transform (cTeamManager neighbour)
8229CB18 (200 B): ctor of unnamed character-derived class (vtbl 8208B8A0, DeletingDtor_8229CBE0 in migrate-only file, caller 822BFEE8); class name not evidenced. 822B76A8: VMX/float, no vtable

825068E8 (224 B): vtable 820BC64C slot 16 (not cGameMessagePayload's 820BC688); class not evidenced
82537A68: cFile close/reset (handle +4, buffer +0x10, CloseHandle via 82742480, cMemoryBlock dealloc); acts on cFile object, owner file not evidenced (callers 82535C70/825361D0).
825383E0: texture-dictionary fixup walk (called from cArenaResourceHandler), owner not evidenced
821F9810: static std::list teardown (global 82E03C98), owner not evidenced; 82691510/826A4198/8265DC68/8265DD88: owner not evidenced or float/virtual-base ctor
821C63A0: save-to-file helper (calls virtual +0x2C, no vtable slot, no callers), owner not evidenced; 821C21D0/82150F50: deleting dtors
823679F8: effect-matrix update (effect at +0x510), no callers/vtable slot, owner not evidenced
823581C8 (grenade cAIEvent ctor, vtable 8209B7B4): event class unnamed; no evidenced owner
82356258 (cEquipmentInventory dtor body): needs callees 8236B1C0 (no row, no symbol) and cPool<cQNode<sGangEnforcerEntry>;10>::Reset (823C7408, shared type); defer
82356968 (cEquipmentInventory add-to-list with inlined handle list nodes): inlined list-handle pattern unresolved; deferred
- 82139178: cActivityManager-accessing float/cos loop, no owner evidenced (caller 82131758 is todo); left todo.
- 82284170: (out*, cam*) vec = cam+0x140 + cam+0x110*cam[0x19b4] + cam+0x120*cam[0x19b8]; callers in 3 unrelated modules, owner class not evidenced.
- 82297F10: pooled-object dtor body (frees arrays +0x1a0/+0x1ac), class unnamed; left todo.
- 82325EC8 (atomic counter inc, no owner), 82325FB8 (deleting-dtor wrapper): not takeable.
- 82467AA0 (CNC replay read loop calling virtuals 0x64/0x68; +0x80 member; no vtable, sibling 82467370 todo): owner class not proven cNetCommManager; left todo. 82548C28/826034A0 deleting-dtor wrappers.
- 82480A18: ctor of unnamed shared sub-object (vtbl 820B4AB8, 16x0x10 array, +0x3030 member) used by cTransformingCar/Truck ctors; class unnamed.
- 82480A88: dtor counterpart of 82480A18, same unnamed class.
- 824EB550: virtual slot 102 shared by two vtables (slot0 82497ee8, 8259a478), tests +0x2a0/+0x15cc (vehicle-like); common base not identified.
- 824EBE20 deleting-dtor wrapper; 824EC2E0 multi-module callers, no owner.
- 824A8FB8: reset of unnamed container class (frees +0x14/+0x18/+0x1c, vector +0x20); owner unproven.
- 8247F988: deleting dtor of unnamed profile; skip. 82466220 replay writer, no owner.
- 82484658: shared trivial dtor-ish stub (many vtables).
- 82351B48 (cGlassWall physics build, 1044 B), 82351F60 (D3D draw, 1644 B), 82352AE8 (deleting dtor), 82350290 (unnamed dtor body): deferred/not takeable.
- 823571F0 (1336 B, owner unproven), 823592C0 (weapon slot 269, needs 82360EE0 unknown).
- 824ABD70: lerp of two pose arrays (+0xE8/+0xF4/+0x210 count); caller 824B3FE0 todo, owner unnamed.
- 824B07A8: ctor of embedded float struct at +0x100 of the land-vehicle profile base; struct unnamed.
- 824BC180: method on secondary base at +0x3630 (this-0x3630 adjust), not primary class method; skip.
- 82486A00: shared virtual slot 248 across weapon/prop vtables (slot0 82481b80 common stub); base class unevidenced. 824811F8/82489F50: physics-world helpers, owner unproven.
- 82286B78 camera dtor body; 8228B598 inlined list handle (see 82356968).
- 824C1EC8: impact-effect spawn (82317E18 request struct, vtable +0x114 on arg); caller 824C1CC8 todo, owner unproven
- 824B6E98: owner unproven (caller 824B7B00/824BE4C8 todo)
- 822852C8: tcam parser loader, not float work; owner camera unproven
- 824C20B0: ctor of cWheelGroup-derived class (vtable 820B6298), class name unproven (callers cTransformingCar ctor + 824CCEB0)
- 82483770: cBody setter; callee CallVirt48ThenSub (82989D10) is declared 1-arg in HandSmall11 but called here with 2 args (link-safety); revisit when arity settled
- 824835C0: cBody setter; same CallVirt50ThenSub (82989DA0) arity issue as 82483770
- 82483AA0: cBody matrix/scale transpose (488 B), skipped as too intricate
- 82489D70: cDynamicBody 476 B matrix builder with unknown callees 8213C980/824E8E60 and constants; skipped
- 8234E448: relative-velocity helper on two bodies (vpermwi cross product); owner unproven (called from cVehicleDamageManager 8234A4E0 and 8234DEF0).
- 82359398: AI ray-cast helper with lvlx splats and 8 args; owner unproven.
- 82343008: lvlx/lvrx vector update with 82495FE0/82343480 callees; owner unproven.
- 82488490: matrix builder taking a second object (+0x348 render slots); owner unproven.
- 8228F778, 8228EFF0, 82291528, 822844D0, 8228A248, 82290E40, 8228C9B0: camera functions with many-arg float calls / lvlx splats / unknown callees; deferred.
- 82504188: nearest-local-player-character-to-point helper (global 82DE27E4 +0x418/+0x41C, vmsum3); free function, owner unproven (not a proven cGameManager member).
- 821716C8 (and siblings 82171960 etc.): scalar-to-4-lane matrix combine (math lib, 4x4 * splat of computed vec); owner file unproven (82171xxx neighbours are cTeamManager/cTimerFinishedEvent).
- 824E98F8: clamped speed from virtual 0xBC length * +0x280 (+0x288/+0x28C limits) on the +0x2A0 sub-object; owner class unproven (824E9xxx neighbours are trigger-phantom ctors).
- 824E7470: builds a vec4 (w=1.0) + 8213C980 matrix init from a vec3; math helper, owner unproven.
- 0x82700000-0x82900000 fp candidates (work/fp11.txt, e.g. 8270B2C0, 8271ECB0, 8273D118): static-lib/unnamed region, no owner evidenced.
- 0x82296000-0x82340000 fp candidates (work/fp12.txt, e.g. 823174B0, 822AC640, 822CC5A8): shared-callee helpers with no evidenced owner class.
- 0x8248D000-0x824C4000 fp candidates (work/fp13.txt; e.g. 824ABD70 pose lerp of two 0x30-stride 3x3+vec arrays, 8249F020/8249F218/8249F750): owner classes unproven (824A-824B1 unmodeled).
- 824B3FE0 (976 B): cTransformingCar member, but 5-way switch over 5 wheel slots plus unmodeled callees 824ABED0/824AB558/824B43B0; deferred.
- 824B3638 (1164 B, non-float state advance, unmodeled 824B3D58/824AB558) and 824BD680 (1140 B, secondary-base this-0x3630 collision callback, lvlx/vmsum3 normalize): deferred. work/vm14.txt lists other VMX hits in 824B2-824C3.
- 824B4E48 (hkArray-style copy), 824C2C20 (non-float, in both Car/Truck tables), 824C2D28 (700 B VMX): deferred; remaining work/vm14.txt hits are false positives or unmodeled.
- 8248CD30 (708 B, support-point/vmsum3 min, only caller 8251E8D0), 82484E10 (940 B checksum float accumulation, owner between cBody/cDynamicBody unproven), 8228EFF0 (atan2 + many unmodeled callees): deferred.
- 0x82340000-0x82481000 fp candidates (work/fp17.txt): HUD layout builders (823F2E28 ~700 B, 823CFE10), cWater/vfx callers, activity helpers: owner or layout unproven; deferred.
- 0x82100000-0x82284000 fp candidates (work/fp18.txt, 63 hits, e.g. 8218EC88 heading offset, 8219E850, 82161260/82162D90): no owner class evidenced.
82397480 (456 B view-matrix builder, sole caller 823976C8; owner unproven)
82473410 (848 B net-message handler w/ slerp; owner unproven)
823F5A10 (492 B HUD smoothing, 5-sample min ring; owner unproven, calls 823F5C00)
8248B580 (220 B impulse scaler, sole caller 8248B148 unowned trajectory cluster 8248A708-8248B580; owner unproven)
82481F80 (1680 B matrix->quat in cBody range; callees 82317F80/829xxxxx unmodeled)
82493A00-82493CF8 (math-lib block, shared by camera; no owner)
824C1CC8 (512 B secondary-base collision callback, this-0x3630)
824C81A0 (556 B HUD/UI update, owner unproven, 824D8170 unmodeled)
8228DCF8 (744 B camera update; depends on blocked 8228B698)
0x82340000-0x82481000 threshold-3 rescan (work/fp3_e.txt): 8234BA80/8234BBC0/8234C5A0 progress-fraction cluster (owner unproven; IsActiveAndHasTarget 8234C548 sits in migrate-only HandSmall12), 8236AC78 (cVehicleDamageManager caller only), 82368218/823662C0; no owner-proven hit
0x82100000-0x82284000 threshold-3 rescan (work/fp3_f.txt, 136 hits): 821A0FC0/821A10B0/821B25B0/821CBC50 road-segment direction helpers shared by many AI agents (owner = unmodeled road-graph class, unproven); no owner-proven hit
82513EB8 (484 B road-graph visitor w/ vcall +4; this = unmodeled visitor class), 8250FB00 (180 B probe+lerp; 82494600 has >8 args, out-slot unclear), 82500228 etc.: 0x82500000-0x82700000 threshold-3 rescan work/fp3_g.txt; only 8250FBB8 taken (cPopulationManager.cpp, MakeNew 8250F2E8 evidences the span)
- 82529A68 (hinged-prop angle-sound toggle, vtable 820C1F9C slot 21): owner class unevidenced; 82523AA8 (cPrismaticProp constraint ctor-like, Havok base 8298C6C8): unmodeled base
- 0x82700000-0x82900000 rescan (work/fp3_h.txt): all SpeedTree/Xui/XACT/CRT middleware; no game-owned candidates
- 82522868 (oscillating prop tick, secondary-base this-0x18, owner unevidenced), 825193A0 (shared-prolog fragment, VMX tail)
- 82296748 (projection/frustum matrix, local vec args unknown), 822A5938 (health regen tick w/ savegprlr frame, float arg in f1; 704 B, unmodeled globals), 822969E8/822A2C90 (callee unmodeled): skipped 0x82296000 fp3d pass
- 822BAC90 (virt slot 264) / 822BB990 (virt slot 153, AABB from center±radius): shared base-class virtuals in 6 vtables, base class unevidenced
- 82374A50 (cExplosionManager helper, 624 B, 7 args via savegprlr frame; unclear arg mapping)
- 82395678 (fade/dissolve tick, callers in 4 classes incl. cProp::TickUpdate; base class unevidenced, 660 B)
- fp3_f triage: 821FC060 (stack list-node push + vcall, owner unclear), 82136E88 (664 B, caller-only owner evidence) skipped
- fp3a retry: 824894C8 (water splash VFX, particle callees unmodeled), 82484E10 (940 B), 8248CD30 (708 B, caller-only evidence), 8248DEA8 (2556 B)
- 822B9000-822BD000 block: base-class virtuals of a body/entity class (vtables slot0=82481B80), all sibling callees only 'declared'; no source file/name evidenced -> stays todo
- 82481028/824810A0 (+ other 82481xxx smalls): secondary-base adjusted this (-0x3abc/-0x3630) thunk-style methods, not takeable
- 824B7A28, 824B7958, 824BE1A8, 824BEC28 (secondary-base this-adjusted methods in cTransformingCar range), 824B97F8 (savegprlr array-clear loop, cMemoryBlock), 824BB088 (824C-range callees unmodeled)
- 82485308 (dtor body, vtable 820B3B90 class unnamed; DeletingDtor_82484D20 lives in DeletingDestructors.cpp), 82489F50 (Havok handle release), 824879E0/824880A8 (callees unmodeled)
- 824CB648 (516 B, Havok world add/remove + unmodeled vcalls)
- 824C2000-824CB000 region: CORRECTION - cLandVehicle.cpp already holds 824C5F48/824C6380/824C93B8, so this span is cLandVehicle (owner evidenced); skipped only for size/unmodeled callees (824C4470 wheel-by-index, 824C2C20, 824C6198...) - retry
- 824C5CE0 DONE (cLandVehicle.cpp, s189)
824C5FD0 / 824C60A0: cLandVehicle-range dtor bodies (write vtable 83098208 at end, unmodeled sub-objects 824D0C20/824D0710); skipped.
824C2978: loader using unmodeled 824C3828/824C3928/824D1570/824E42F8; skipped.
824C47A8: gap_8292D500 hash + 8247F3D8 lookup, unmodeled; skipped.
824C6FB8: secondary-base (this-0x18) event handler; skipped.
824C98A0: loop with inlined 3-level table lookups + VMX 16B copies, no named callees; deferred (424 B, unmodeled tables).
824C44E8: attach-point range check using 82494600 query-result struct (local_50 layout unknown); deferred.
824CC1D0: 2244 B Havok-heavy (wheel raycast setup); skipped.
824CCBA8: collision-event filter (param structs unmodeled, gotos); skipped. 824CB648 Havok-heavy.
824E96A0 / 824E9750 / 824E98F8: virtuals shared by vtables 820B7EEC/820B808C/820D385C (+0x2A0 target handle, floats +0x280..0x28C); owner class not evidenced (not the cVehicleTrainer +0x180 object, vtable 820B7F20); skipped. 824E7470: transform ctor helper (called from 5 modules), no owner. 824EF8E8: caller 82584050 only, unmodeled gap_824EFA08.
824F8FB8 / 824F90C0: 824F7B58 caller region has no owner file evidenced in src; skipped.
8248B580: 8248B148 sibling (1080 B) in the cStaticBody/trajectory span after 8248A8B8; owner class not evidenced; skipped.

- 8248A708 (428 B): copies static-body globals (83098740/830984Cx) and calls xnamath-style helpers 829A2230/829A24B0 (unmodeled); caller 8248B148 unowned. Left todo.
- 824882C0 (420 B): calls Lt phantom/broadphase middleware (829571F8/82984310). Left todo.
- 82485B38 (284 B): calls 8248AE10 (0x1B0-byte object ctor, unmodeled) and middleware 829848E8. Left todo.
- 82483770 (200 B): needs 8224AC40 (matrix-from-orientation helper), CtorFill4F800000AndMemset, CallVirt48ThenSub; unmodeled arg shapes. Left todo.
- 82484658: deleting-dtor wrapper (0x40 handle node); no evidenced owner class. Left todo.
- 82485990 (424 B): same unmodeled 8248AE10 / 829848E8 as 82485B38. Left todo.
- 82481100, 824811F8: contact/collision callbacks (this = contact record, caller in HK timer code 82492118); owner class not evidenced. Left todo.
- 8248B088 (deleting dtor, vtable 820B4EC0, unnamed), 8248BA70 (Havok collision filter): span 8248A708-8248F000 is Havok glue with no evidenced owner. Left todo.
- 823592C0 (216 B): slot-flag clear on object from 82360EE0; vtable 8209B0DC slot 0x434 has no evidenced owner class. Left todo.
- 82537280/82537398/825374F8 (replay record writer helpers, base64 NETMSGS dump): record-object class not evidenced. Left todo.
- 82500000-82600000 scan (S202 sub): remaining small todo there are +0x840-field callbacks with unevidenced owners/names (82522110, 8252AAA8, 82527720, 82522308, 82525878), float/VMX (82514900, 82531590, 82531708, 8252E540), deleting dtors (8252CD10, 825864B0, 82548C28; migrate-only family) or 82593360 (cObjectPathPhantom helper 824E91E8 args/owner unclear).
- S202: 82A16658/82A166C8/82A16768/82A167D8/82A16BE0/82A16C48 (Kynapse-style components with arrays at +0x74/+0x7C; ownmap says cCharacterEntityIF.cpp but class layout contradicts); 82150F50/82168028/821F6E40/822C5FD0 deleting dtors (vtable owner class unevidenced); 82173648 (between cProximityCheck.cpp and cDangerousObjectManager.cpp); 82A0D7B0/82A0DEB8 etc. Kynapse attribute CopyFrom virtuals (slot unverified). Left todo.
- 824F4420-824F78F0 block (S203 sub): ownmap shows no owner for 824F4420..824F6B78 todo funcs (28 left, none with Class::Method names). 824F47D0/824F4AF8 use cPlayer-like +0x124/+0x15cc/+0x166a/+0xad0 fields but are VMX (lvx128/stvx) and unnamed; 824F56B8 (global 82DE3EA8 flag getter), 824F6008 (cGameMessage_SendToOther caller) owner not evidenced. Left todo.
- Unblock sweep (2026-12-24): rescanned all BLOCKED todo <=450 B addresses (work/blk_cand.txt, same-class-neighbour gaps in work/blk_gap.txt); none had evidenced owner+name (82264340 owner is cAudioLogicRWSInterface by neighbour 822643B0 but no method name; 823969E8 needs the 0xB0 record + mixed-arg signature of 82317E18; 825031E8 is a bare thunk to 82680648). Nothing registered.
- 825289C0 (1104 B): console-command registrar spanning prismatic/hinged/spinning/vehicle commands; callbacks split across migrate-only cDebugConsoleCommands5/6; owner unevidenced. Also skipped as too tangled (inlined Lua/STL): 8254E1A0 cSaveGame, 8255ED68, 8255F200, 825684C8.
- 8216B518 cEnemyInfo::Update (788 B): needs cTeamEnemyAppearedEvent/DisappearedEvent/DiedEvent (types 82/83/85, vtbls 8207B680/8207B6A4/8207B6EC) not modelled yet; asm in place of weak-ref node at event+0x40.
- 823F0E70 (440 B): object has +0x2548 so not HUD_cEnforcerRating despite address range; owner unevidenced.
- 8214C380 (1192 B, cCrowdTransitionManager.cpp hint; not cAiPlayer): VMX distance/player-visibility logic over the two player slots (82DE27E4+0x418/0x41C) plus a construct tail; class layout of the manager unmodelled and VMX transcription not attempted; deferred.
- 825431D8 (cSkillSet, AgentSkills.sav save path): needs unmodelled Live string/ref-list helpers (82435A58, 8213C1C0, 82382308, 8244D1B0, 82439F90) and a 0x10 callback object (vtable 820C743C); deferred.
- 82543E70 (cSkillSet, 780 B), 82544468 (964 B), 82544180 (548 B, per-frame update over 0x40 sub-objects, float consts 82C633B0/B4/B8, 825443A8/82140D30): skipped, over research cap this session.
- 82353248 (dtor body, vtable 82099E10 + Linear_823531B8 ctor): owner class not evidenced (cWeaponProjectile MakeNew uses cEquipment vtable 8209A338, size 0x240 vs class size 0x4E0); left todo.
- 82B00188..82B3xxxx tiny `sub_82B...` (24 B) static initialisers between the `CHARACTER::gRandGen` dynamic initialisers (e.g. 82B006A8: `g = k*k` float square into 82DF2020): owning translation unit (CHARACTER consts TU) has no evidenced source file; ~260 functions, left todo.
- 82480A18 (cTransforming-vehicle base ctor, vtbl 820B4AB8, +0x50 x16 entries, sub-object +0x3030 via 824AA9D0) and 82481028 (this-0x3ABC vslot 0x34 then cLandVehicle_CheckWheelsClear_824CCA98): `this` is the unmodelled transforming-vehicle base, not cTransforming (which sits at +0x2A4); left todo.
- 8222BC18 / 8222FB50 / 82228B58 family (cProfileData-derived vslot: `r4->byte(+0x2A)-1` jump table of 4 values from r7..r10 stored to *r6): slot name/signature unevidenced (vtable not located); left todo.
- Safe-pointer setter family (208 B, temp node vtbl 8207B734 relinked into node at this+N from arg+0x20): done for 82165F20 (cTraversalParams +0x2C), 8213FBB0 (cCharacterEntityIF +0xB50), 8235D238/8235D308 (cHWProjectile +0x500/+0x4F0, ctor evidence). Owner unevidenced for 82150E70(+0x110), 8218D668(+0x7C), 8218F890(+0xD0), 82375C08(+0xA0), 8247DC68(+4), 82487418(+0x40C), 8248B790(+0xC0), 8248C0B0(+0xA8), 824A0DC0(+0xDC), 824DFB30(+0xB0), 824E9118(+0x294), 82576118(+0x3C0), 821BEC70, 8257ACE0. Find the ctor storing Vtbl_8207B734 at that offset to resolve.
- S203 shape scans (small getters/state setters, owner unevidenced, left todo): 8258AD40/AD58/AD70 (state word +4/+0x14, after cHUDPromptProfile::HandleAttributes), 82171698/82172AC0 (checksum-term adders on the +0x38 double/+0x4A count object), 82480A18 (vtable 820B4AB8 ctor, 16 safe pointers at +0x50), 82541660 (writes global 830B8B9C to *r3, cExplosivesSkillProfile slot), vtable-slot getters 82297840/82298920/823534C0/82352D08/824804B8/82480990/824F2DE8/82593548 (class of the vtable not identified), 823996C0/82398298 (RetVal constants shared by many vtables).
- S203 static-init pools (owner TU has no src file, left todo): ~760 `lis/addi; b atexit` initializers and ~600 dtor thunks (`b Dtor_82561A68`, `CRegistrar::~CRegistrar`, `Cmd::cCommandProcessor::RemoveCommand`) in 82AF0000-82B80000, 303 empty `blr` thunks, 64 x2 characterconsts.h float-square initializers (fWALK_VELOCITY_THRESHOLD_HALF_SQ/DOUBLED_SQ per TU, names from CD2 header) and 79 gRandGen dtor thunks outside RandGenStatics.cpp (their gRandGen inits live in TUs that already have src files). Done: 50 StaticDtorThunk_ADDR in RandGenStatics.cpp.
S203: 8269EE48/8269EEF0/826A0648/826A2200/826A2A50 (cZoneEvent/zone-class RetName-style vtable stubs, e.g. 826A2A50 returns "ePopTOD" via vtable 820E80B8) - class names for those vtables not evidenced; left todo.
- S204 sweep (82000000-82B80000, small/None-edge/same-class gaps): remaining todo are thunks, data-address slots, STL/VMX/float, static-init pools or unowned (e.g. 82159FE0 base-vtable 8208E040 deleting dtor, 82202AC8 save-float writer, 82215278 matrix copy +0x60, 8252E540 VMX particle spawn, 82480958 vslot0 thunk). No owner evidenced; left todo.
- Sweep 82000000-82140000: only 31 todo remain, all in 82130258-8213FB38 (c2DActivityVolume/cActivityVolume vslots e.g. 82130258 = c2DActivityVolume vtable slot, 2D radius test, name not evidenced; cNonGameBase/cNetRoleObject/cCharacterEntityIF trivial vslots 8213ADD0/8213AE10/8213AE20, adjustor thunk 8213ABB0, VMX 8213AD40/8213ADD0). Owner is adjacency-only or method name unevidenced; left todo.
- 82202AC8: writes 26 floats (stride 8) to a cSaveStream; adjacent to cMissionSpawnInfo but owner class not evidenced.
- 821CB420 (dtor body, vtables 8207F808/8207F7F8): owner is the cGenericRoute-area list class; name not evidenced (only DtorBodies/LinearFuncs grab-bag refs).
- 82133448 (dtor body, vtable 82074D20): erases entries from std::_Tree of cActivityManager; tree instantiation unmodelled, owner unknown.
- 82189BE8/82189BF8/82189C08, 8218A3A0/8218A500/8218A510/8218A5A8/8218A5B8/8218A5C8: 12-byte RetScriptTypeRegistration-like getters returning 82BACD34.. tables; owner classes not evidenced.
- 0x82261E48-0x822623E0 small audio-profile property accessors (get +0x15C, +0x54 ...): owner class not evidenced; 8225F2F0/8 are cAudioSurfaceProfile secondary-base adjustors (skipped).
- 82164A50 'UsePOI' attribute handler (AI node class, calls unnamed 8290FF18/82185C30): owner class not evidenced.
- exp_todo 8254-82B0 sweep: 82564D58 (cScriptHost RetName name collides with existing virtual), 825650A8-825652A0/82573E98-82573EE8 (folded getters/setters, gang ones belong to cGangInfo-excluded), 8255FF20/8260BD78/8260F208/826A59E8/825B9B30/82A03D00: owner class unevidenced (tables unnamed) - left todo.
- exp_todo 8214-8226 sweep: vcall thunks (82184xxx cGameBase-table slots, 821F4D38-821F4E08 cAiTargetInfo slots, 82213348 AddCheckPoint) are compiler-generated, not writable; event accessors 821E36F8-821E8A88 (vtables 82080CD0..82080DB4 in ExposeTables.cpp) have no class names evidenced; 821443D8/821443F0/82144408 (traversal query result class, +0xF8/+0xFC) owner not evidenced; 821FE6D0 RetMissionManager (cMissionManager has no class model, raw free functions); 82209178/8220BEF0 (cRooftopRaceMission +0xD4/+0xD8/+0x150 unmodelled); 82213798 ResetData (float loads, cAnimationParams).
- 821407B0 (RetTarget/RetDamageLocationEnum/RetDamageType, `return *(this+0x50)`): folded body across several AI event classes (tables 821E6CF8 etc.); owner event class not evidenced, left todo.
- 82510C50 (DeleteAllPopulation): tail-calls cPopulationManager_ClearEntities with (r3=82DE3F50 manager, r4=0) but our ClearEntities is declared 1-arg (nFilter in r3); signature must be fixed first.
- 82140D58 (GetScriptManager) lives in the cAiManager address range (cAiManager.* off-limits this session); 821FB180-style secondary-base offsets unverified. 82317F48 (RetHealthFraction) skipped: float.
- exp_todo sweep: 8252DD00/8252DE08 (cProp vs equipment fold, this-adjust differs), 8252DEA8 (cHingedSpawnDoor vs cPrismaticProp fold), 825650A8-825650C0 (tables 82565500/82204A88 etc.; folded across classes, TOD owner unproven), 82564D58 (cScriptHost RetName slot forwarder; name clashes with virtual), 82A03D00 (cGangInfo, off-limits file this pass), 826A59E8 (generic r4 vslot forwarder, owner 826A1170 unproven), 82510C50 (cPopulationManager, off-limits); no 8269xxxx candidates in exp_todo.
0x82593240/825933F8/82593400: +0x2E0 forwarders belong to sub-object at cVehicleTrainer+0x180 (vtbl 820D39B0), class unmodelled; 825BDDA8 etc cTSMShader 12B shader-data stubs: no owner evidence; 8213AE10/AE20: virtual owner (cNonGameBase vs cNetRoleObject) not evidenced
- 82140268/82140278/82140288/82140378/82140708/82140798/821407B8/82140890/82140950 (12 B each, cAIEvent subclasses): return a static sExposeTables (e.g. 82BAD2E8) from an unnamed vslot (+0x08?); no evidenced virtual name/type, left todo.
- 82541660 (cExplosivesSkillProfile, 16 B): stores global word 830B8B9C into *r3; semantics/name unevidenced, left todo.
- 82582BC0 cVoAManager dtor body (owner evidenced by ctor vtables 820D32C4/32F0): needs std::list<cTeam*,38>::clear (unnamed address at +0x54B8) + 0x10E-pointer array cMemoryBlock loop; skipped.
- 8256B4E0 (ST_cInterface vtables 820CA444/44C): dtor of a sub-object whose owner class (820CA414 base) is unmodelled; skipped.
- 82627238/82699C70/82725BA8: virtual-base dtors (XUIFE_U_cObserverSet / IdvSpline) not modelled; skipped.
- 82362010 (grenade prototype ctor, vtbl 820991D8): owner class not evidenced (cGrenade ctor uses 8209A390); skipped.
- 827133F8/827134A0 (global std::list registry accessor + member-dtor unregister, vtbl 820EC59C): header-level singleton shared by 20+ callers across unrelated modules (cNavigationManager, iMsgStopSystem, CResourceManager); no owner file evidenced; skipped.
- 82650428 (called from cBossInfo::OnGuardAlerted with this, but also from 8258C5A8/82652DE0 in XUIFE range, reads +0x20 as an XUIFE object): owner not evidenced; skipped.
- 82609990/82400D10 (std::list erase-by-value / erase instantiations, 22 and 2 callers): template instances, owner not evidenced; skipped.
- 82168C68/82168D18/82168DA8/821691C8 (cTraversalParams AddViewPosition/AddViewRooftopPosition/AddInvalidPosition/SetDirection) and 82169D28 (EvaluatePosition): VMX (lvx128/stvx/vmsum3fp128) or float-arg bodies; skipped in the 100-400 B script pass.
- 82209488 (RetStartingLinePosition, RooftopRace) lives in cRooftopRaceMission.cpp (off-limits this pass); 82504358/825048B8 (cPlayer SetAITargeting/RetGatheredNearestObject) in cPlayer (off-limits, float arg); 82264340 (PlayVocal, float const + 8227C3F0 call) and 825B90F8 (SetMode, float cmp + tail calls to 825BA090/825BA280, owner unevidenced): skipped.
- 823C7F38 (cGangInfo IsIntroVideoPlayed, byte +0xC4) left todo: name clashes with cGangInfo::IsIntroVideoPlayed (823C7D20, +0x91, which is probably another class's body); 823C7F48 RetEnforcerLevel reads +0x144+n but cGangInfo::SetEnforcerLevel uses +0x58+n (offset mismatch, folded body of another class).
- 823CC0E8/823CC878/823CC8A0 (RetOutroVideo/SetPosition/SetGang) are in table 823CAE70, not cGangInfo's 823C8050; owner not evidenced. 823C7E50/823C7F60/823C7F98/823CA378/823CA538 float/VMX or unnamed.
- 825048B8 RetGatheredNearestObject(float): float arg, skipped. 82504AA8, 82480118 (cVehicle +0x8A0 getter), 82394A90/82396D50/82398298/823996C0 and 8239D6xx vslot/dtor thunks: no evidenced name.
- 82130958 script "RetVehicle": name already used by inline cCharacterInterface::RetVehicle (+0x15CC, different semantics); 82130958 reads via +0x124 weak link. Owner/name clash unresolved.
- 82209178 "ReserveCheckPoints": table 822080A8 owner (cRooftopRaceMission) conflicts with +0xD4 racer list; tail-calls vector<int>::reserve 8220F5C0. Owner unevidenced.
- 821E38B8 IsDeleted / 821E36F8 HasID / 821E3718 RetID / 821E8A78 RetDebugString: event classes (tables 821FD308, 821E4A30) unnamed.
- 821FE6D0 "RetMissionManager": owner cMission vs cMissionManager ambiguous.
- 823C7F38 IsIntroVideoPlayed / 823C7F48 RetEnforcerLevel / 823C7C40 RetNameScript: gang tables 823C8050/823CAE70 ambiguous; offsets (+0xC4, +0x144) do not match cGangInfo (+0x91, +0x58).
- Script-exposed vcall thunks (821847F8..821848D8, 82564D58, 8239D6A0..8239DAE0, 82213348, 8236B6F8 etc.) are compiler-generated pointer-to-virtual thunks; not writable source.
- 825289C0 / 822943E0 (1104/812 B): console-command registration initialisers (props/hinged, camera fly); owner source file not evidenced, left todo.
- 8254E1A0 (1412 B, cSaveGame range): save/load pass with std::map walks, cCurrentSave, error dialogs; too many unmodelled types, left todo.
- 821C3B78 (1168 B, cNavigationManager nav-file loader): heavy inlined std::string ops, no member name evidenced; left todo.
- 82414F30 (1064 B): event-sink if-ladder over message ids (called by 824F7648), owner class not evidenced; 82389620 (cGameManager, 928 B): many unmodelled globals/vslots, name unevidenced; 823B7930 (652 B): render-list walker, owner unevidenced; 824D7E38 (736 B): Havok filter update with ~10 raw vslots, method name unevidenced; 824120C8: replay reader (cReplayBinIn*) family, see 825361D0 note.
- 8250526C, 8260C570 (byte-toggle callbacks with member-string names): owner class not evidenced; left todo.
- 8229B0B8: ctor sets vtable 8208B280 (+0x2360 cSkillSet, size<=0x24C0), NOT cCwTransCharacter's own 8208D218; sibling class of cCwTransCharacter unevidenced; left todo.
- 8221AEA8: cCharacterAnimation float rate query; only owner is migrate-only cAnimActions.cpp (no cCharacterAnimation.cpp); left todo.
- 8218A6E8 / 821F9810: deleting dtor with intrusive-list member unlink (vtable 8207B734 node) / global std::list teardown at 82E03C98; STL-inlined, left todo.
- 821FC060: float LCG + vslots 0x1A8/0x1AC, cInterestingObject params unmodelled; left todo.
- 821FEEF0: hash lookup on this+0x68 (inside cMission base, not cCheckPointMission); owner unevidenced.
- 824EB550: this+0x2A0 beyond cWaterZone size 0x1A0, so not cWaterZone (neighbour guess wrong).
- Owner not evidenced (left todo): 82A1AEC8 (Brain base step), 82485308 (prop-family dtor body), 8260F790/8260F9D8/8260FAD0/8261E7B8/82680178 (vbase ctors of unmodelled XUIFE classes), 82690E78 (RefPtr copy-ctor), 8265CD78 (method of 8268D5D0 singleton), 8243AB38/8243A028/82439F90 (cGamerTile-region, 'this' class unknown), 822BAF90 (cCharacterMotion hint only, VMX code).
- 0x8213F378/0x824F2DC8/0x821FAD00 + Kynapse 12B pre-Create returners (0x82A0D540 etc): 12-byte lis/addi static-address returners with no evidenced owner (not RetScriptTypeRegistration: cPlayer's is 824F2EA8); left todo.
- Checksum-shaped virtuals with no evidenced owner (left todo): 82316328 (vtbl 8208B838 slot 22; cGameDamageProfile layout conflicts: +0x70/+0x71 bytes vs floats), 823358F8 (vtbl 82096B68), 82522820 (vtbl 820C0774), 823CD950, 8240B648/8240B7B8/8240B8D0/8240BAC8/8240BC48/8240C038 (vtbl 820AACD4 is the 0x18-byte binding-entry base; these read +0x58 so belong to unmodelled subclasses).
- 82140268/82140278/82140288 (12 B getters returning &82BACCC8/82BACD7C/82BACDA0, ExposeTables data): no evidenced owner class (no callers/strings); left todo.
- 821304E8 (byte-toggle console callback, registered at 82130450 with snwprintf-built name) and 8256F640 (string-unquote helper, 332 B std::string/EH): owner/name not evidenced; left todo. 82534740 `playback` console cmd is 2280 B: deferred.
- cPoSProfile gap (825864B0..825875C8) and cHUDPromptProfile gap (82587E78..82589188): functions use this+0x14/+0x24/+0x40 members, but the classes are member-less CAttributeHandlers; the real owner (a sibling data class) is unevidenced. Left todo.
- XUIFE_S_ROH_cConfig 'gap' (work/gaps.txt, 8262EB70..~8263E7xx, 176 rows): false gap. The class's only functional rows are 8262A2F0..8262A460; the gap rows span unrelated XUIFE screens (cPause, CharacterProfile, ControllerSetup, DossierSet/TabSet, Island, Map, Dossier) with no per-function owner evidence (no strings/vtables/callers tying them to ROH_cConfig or any one file; e.g. 8262EB70, 82637E20, 8263B850, 8263BC60 use unmodelled this+offsets). Left todo; none registered.
- 826370B0/826371B0/826373E8 (+ 82637B10 tab-set dtor): gang-info screen (ctor 826371B0, vtable 820E586C/820E68D0, strings 'vfs://gang_info/%S.html'); owning source file not evidenced (not DossierSet, whose ctor is 82637528); left todo. 8263B928 (VMX copy) skipped.
- 8263C288 (volk/losMuertos/shaiGen/agencyIsland child finder): owner Island vs IslandSet controller not evidenced (callers 8263C6F8/8263CE88/8263E0D8, element at +0x18); left todo.
- 82630B78, 8262EB70: owner not evidenced (no ctor/alloc bound in block); left todo. 82632190 (layout-row deleting dtor) is a DeletingDtor (forbidden file); left todo. 82633480/82633890/826317F8 (CS tab/screen ctors) skipped: virtual-base stores + string loops too long for cap.
- 82463380 (340 B, vtable 820AE120, 0x178-byte object ctor called by 8245E998 and cNetSatchelCharge_Ctor): class name not evidenced (not cNetBase, size 0x120); left todo.
- 8245E958 (64 B, 2-arg init storing vtable via global 8308DEBC into r3 and fields into r4): owner/semantics not evidenced (near cCWNetBaseManager.cpp, which has no source file yet); left todo.
- 82468310 (380 B, calls GetTickCount/cNetCommManager_GetTime): owner not evidenced (cSubscriptionManager?); left todo.
- 8247DE78/8247FB98/8247E680 (tiny field-init/forwarders between cStarPickup and cWaterProfile ranges): owner not evidenced; left todo.
- 824058A8 (116 B): std::wstring assign-from-range helper (std instantiation, not HUD_cConfigFile member); left todo.
- 822253A8 (268 B, vtable 820F4888 slot 0, no users of the vtable found): owner class unevidenced, left todo.
- 824E46E0 (SCOL/COL extension check virtual): vtowner hint cStaticEnvironment but address is outside its file range; owner base class not evidenced.
- 824F6008 (builds cGameMessagePayload on stack, sends to other): free sender, owner file not evidenced (neighbours 824F4918..824F6768 all todo).
- 82180010/8234EC58/8234ED20 (std::list insert / small pool pops): template instances, vtowner hints (cAiPlayer/cDistributionMission) not owner evidence.
- 8216A460, 823581C8: vtowner hints (cCharacterBrain/cPainVocalEvent) wrong or unevidenced (823581C8 is a cSoundEvent subclass with vtable 8209B7B4, not cPainVocalEvent).
- 8249B1D8 (368 B): vtowner hint cPopulationZone is wrong (not a vtable fn; 0x60-byte pair-list insert, caller 8249AB58 todo); owner not evidenced.
- 824F5F30 (216 B): vtowner hint cGameMessagePayload wrong; it is a cPlayer-state fn (this+0x1710 side) called by cGameManager::Virtual_114; owner class/name not evidenced.
- 8251FBD8 (280 B): vtowner hint cSpew wrong; it is a cBillboard label-text setter (sub_8251FBD8 extern'd in cBillboard.cpp) but name not evidenced, left todo.
- 8253B860 (392 B), 824B9198 (332 B): vtowner hints (cResourceCacheManager / cTransforming) not vtable members (vtusers empty); free/float-heavy fns, owner not evidenced.
- 8238F260 (52 B thunk, this-0x18, in vtable 820A0A58 used by cJammerGame): owner class vs cRollItGoalZone unevidenced, left todo.
- 823C7C40 (32 B std::string c_str at +0x24), 823C7F68/823C7F98 (return static table addrs 82BACCEC/82BACF2C): owner cBossInfo vs cGangInfo unevidenced, left todo.
- 82581CF8 (160 B ctor, vtbl 82AB6388) / 82581E18 (160 B sum of 6 fields): nbr2 label cTriggerManager is wrong; only caller cVoAProfile_CreateProfile, but VoA sub-profile class name unevidenced, left todo.
- 82593240 (36 B vector count, 16 B elements), 82593360 (96 B), 825937B8 (84 B), 82598E80 (104 B): nbr2 labels cVehicleTrainer/cVehicleController/cRouteData unevidenced (no vtable/caller owner), left todo.
- 8259F130/8259F190 (RT-size max helpers), 825A7638, 825BA280, 825D9A80, 8258C098, 826A4198, 826A0B70: nbr2 neighbour labels (cOutlines/cGlobalLightManager/cVFXSurfaceProfile/cInitialExperienceManager/cZoneManager/cVOATriggerZone) unevidenced; free/shared helpers or sub-chunks, left todo.
- Kynapse 82A04F10 (CHidingTraversal vtable slot 1 neighbour), 82A0BE98 (CFleeAgent), 82A2E8F0 (CGraphWrapper getter), 82A38130 (CSeedPathObject), 82A24A70 (CConstraintShortestPath slot4 float): vtable slot/owner not evidenced by the Create-16 pattern; left todo.
- 82A48340/82A483F0 (kynapse EntityInfos): 82A48340 is a deleting dtor sitting at slot 0/slot 14 of several CNearest*EntityInfo vtables (stores only generic base vtable 8207CAEC, calls 82A46B70), 82A483F0 is slot 1 of CNearestEntityEntityInfo with unknown arity (tail of 82A1CD08); base layout (+0x08 pointer, +0x78) not evidenced enough, left todo.
- 82A3F120 (slot-0 deleting dtor of the generic root base, vtable 8207CAEC): no owner file evidenced (root of Kynapse/Linear objects); left todo.
- 82A1FD10/82A1FD98 (vtable 82054258), 82A0DDA8/82A0E218 (slot 1 of unplaced attribute classes), 82A24CE8 (float-heavy CSphereConstraint method), 82A0E8E8 (CPathWayManager, calls unknown helpers 82A0E700/82184928): classes unmodeled; left todo.
- Dtor bodies with no evidenced owner (vtables only shared by other todo/Linear_ stubs or generic bases 8207B734/820E5958/82096E80/8209EE4C): 821CB420, 82382F38 (8209EE4C list base shared by cMemberInfo/cEnemyInfo), 824CCFD0 (cProp-family generic base 82096E80), 8253A018 (820C7098, ctor 82539E38 todo), 8231A2B0 (8208DED0, ctor 823182B0 todo), 82627FB8 (820E6E04, only user XUIFE_SingletonInstance_823508F8), and the rest of the <=400 B DeletingDestructors todo set whose primary vtable's only other user is a todo ctor (8229EB40, 822EE018, 8234C1B8, 8236BF88, 82392448, 823DAC88..823FE5C0 HUD set, 8243BB88, 8243F3E8, 8250CAF8, 8253C780, 8258B998, 8258CD88, 825DB918, 82612DF8/82612F48, 8261D288, 82621420, 826CE918, 8271D558, 8271ED48, 82950408, 829DDC48); revisit once the ctors are owned.
- 8247DE78 / 82541660 / 8247FB98 / 82462F28 (4-insn "store global 830xxxxx through *r3" accessors in the RWS class-registration vtable tail, shared by 3+ vtables): the global is a registrar-adjacent object (830B8B9C etc., CRegistrar has no vtable), so the owner is not the class whose RetClass/dtor sits next to them; left todo.
- 82140268/82140278/82140288 (RetScriptTypeRegistration-style table getters of event classes constructed inline by cCharacterEntityIF::OnKilled / cAiPlayer / cAiManager): class names of those inline-constructed events not evidenced; left todo.
- 821617D0, 82518A50, 82538358, 8239D718, 826A0648, 82573EF0, 821F6E20 (secondary-base this-adjust thunks): not expressible as C++ members; left todo.
- S209 dtor bodies, owner class unevidenced (vtable only stored by grab-bag files / no ctor name): 82545E40 (vtables 820A1B44/820C775C; near cPlayerStatManager 82543050 but no vtable link), 824ED928 (cAmbientVFX +0x1A0 sub-object, vtable 820B4E8C, own class unnamed), 82612388 (820E62BC), 8257B618 (820CA8E8), 8260CBE8, 82640A50, 82649870, 822C1468, 82319DA0, 8231FA68, 824F69A0; HUD 823D99B8/823F3A60/823E6658 store only HUD base vtable 820A7B4C.
- S210 82641168/826412E8/82641510/82641648/82641770 (XUI main-map icon/supply-point helpers, called from 82640D20/826400D8, strings XUI_MainMap_*, not Garage): map-screen owner file not evidenced.
- S210 82679EE0 8267A8D0 8265C648 82652820 82695940 82696408: only XUIFE_U_cObserverSet.h hits, no owner .cpp evidenced.
- S210 cWater 825CD658/825CD420/825CE500/825CECA8/825D44D0, 8234D000 cHingedComponent (VMX), 825B4448 cSkybox, 825AEE30, 8271BA98/82723E50/82724120 SpeedTree, 829F1EF8/829F2698 hkVisualDebugger, 82AB3400 hkObjectCopier: all >500 B with inlined cMemoryBlock/XGraphics/VMX/EH temporaries; deferred.
- S212 823FE220 (Monospace/box.png HUD element ctor) and 82407A50 (ReplaceBuffer caller): only the HUD_cTimer.h inline-alloc path evidenced, owner class/.cpp not named.
- S213 82345A30 (VMX matrix-palette fixup, testbedRTW.cpp hint not an evidenced owner), 8252D198 (cPropManager, VMX distance/dot body).
- S213 8271CFC0 SpeedWind: SpeedWind class unmodelled, body has VMX init loop (vupkd3d).
824F86F8 (S213): XUIFE garage-screen update (Screen/Garage/XUIFE_S_G_cGarage.h new-site only); whole 824F8xxx-8250xxxx garage cluster unmodelled, owner file not evidenced
826714E0 (S213): gamer-tile builder called from cAbsorbtion::Rebuild; only hint is Live/XL_cGamerTile.h (header new-site), owner class/file not evidenced
- 826314D0/82631610/82631648/82631700/82633AD8 (XUIFE region 8263xxxx: video player Loading.bik, controller button names, table 0x82107588): owner class/file not evidenced by this/vtable/callers; left todo.
- 8264F060/8264F160/8264F1C8/8264F6C8, 82648D78/8264D2A8/8264D448 (ROH-region base ctor of vtable 820E6360, "Name"/"Value" and dtor bodies via DeletingDtor_82648810/8264CB90): owner class not determined; left todo.
- 82641510/82641648/82641770 (map icon) and 82642428/82642498/82642650/82642760 (supply point) sit next to Garage code but are called from non-Garage code; owner unevidenced.
- 82460C48/82460C78 (cCWNetManager neighbours), 8241FAA0/8241FE88 (cSessionRestart +0x16..0x18 flags inside XSESSION_INFO region), 8259FDC0/8259FE18/8259FD50 (light pool 830D3D20 alloc/free; cAfterlight only by address): owner unevidenced; left todo.
- S211 triage: 823EEA78/823EEC88 (SaveGame stream read/write, only caller Linear_8258C970 area, no owner class), 823F0640 (HUD enforcer-rating float timer callback, forwards to 823F0668), 824B2818 (car state reset on object +0x3600, callers 824B7720/824BDFA0, not cCarDamageProfile), 822C1680 (16 B global->this[0] store, owner unknown), 8273BA88 (Memory.h free helper, class unevidenced), 8273BFF0 (leaf-info parse helper with stack cookie, owner unevidenced): no owner evidence; left todo. cWater 825CD658/825CDAA8/825CDC28/825D44D0 not attempted (inlined cMemoryBlock/VMX).
- 825DD118/825DD2B0/825DD398/825DD490 (particle blend-state packing helpers between cParticleEffectResource 825DD108 and cParticleEffectManager 825DD628; callers are particle nodes): owner file unevidenced; left todo.
- 829E6500 (184 B, destructor body shared by all Havok viewers incl. Convex/Shape/Swept Destroy) and 829E65C0 (288 B, "Physics"): owner = shared viewer base class (hkWorldViewerBase-like) not evidenced by a name string/source path; left todo, called as extern from the viewer files.
- 829F1B00 (float->ARGB colour pack), 829F1B88 (string-ptr deleting dtor), 829F2E28-829F31D0 (critical-section name registry, 12-byte entries): Havok class owner not evidenced (no hkColor/hkStringPtr/hkProcessFactory string or source path).
- 829A4D30 (hkWorldCinfo-like ctor, vtbl 8204DC10): owner not evidenced (hkWorld.cpp xref hit was a false positive from adjacent float constants).
- 829C0498-829C49B0 (3-axis-sweep broadphase family, timer strings only): no source path / class name evidenced.
- 829E3C80-829E47xx (viewer after CentreOfMass, probably hkPhantomDisplayViewer), hkConstraintViewer (829E5B08), hkBroadphaseViewer (829E6140) helper regions: timer strings evidenced but small helpers/vtables not yet confirmed; left todo.
- S211 829E45F0-829E4C70 (listener thunks + sin/cos geometry helpers 829E4630/829E47A8 + 828 B draw 829E4930), 829E4D48-829E4F38/829E4FB0/829E52F0 ("ForcedContactPoints" viewer, registry 8204FC50) and 829E53C8-829E5458 ("ContactPoints" viewer, registry 8204FCC8): viewer class/file names not evidenced (registry strings only, no timer/assert string); left todo.
- S211 829DFC70 (0x70-byte display element copy-ctor, vtbl 8204F868) and 829DFDD8 (hkRigidBodyInertiaViewer post-sim, 2000 B with VMX math): element class not evidenced / >600 B deferred.
- S211 829E6A20 (5348 B) / 829E85B8 (3552 B) / 829E6748-829E8150 / 829E83E8 / 829E9398 shape->display-geometry builder, 829E94A8-829EBxxx per-constraint-type draw helpers, 829ED828 (6428 B, vehicle update: "updateBodiesInfo"/"hardpointWs"/"raycast"/"wheels angle"), 829A8C30 (1672 B hkMoppSphereVirtualMachine jump-table interpreter): owner class/file not modelled or too large for the functional pass; deferred.
- Havok sweep 0x82900000-0x829DF000 (hk_owner scan): no `.\hk*.cpp` path strings remain on any todo function; only timer names (TthkBvAgent 82960588/82960680, TtListAgent, TtCapsTriangle, ... ) which name the class but not the method, so left todo (no owner/method evidence).
- Havok BvAgent/ListAgent/CapsTriangle/MultiSphereTriangle timer-string functions (82960588/82960680 etc.): class evidenced by timer string but original hk path not derivable (no source_paths hit, no sibling files in src/havok/collide).
- cAiViewPoint::IsVisible 82160698 / IsPositionInViewCone 821607A0: provisional stand-in class, no owner file.
- 82140268/82140278/82140288/82140890/82140950: 12-byte data-pointer returns in event vtables; owning class/slot unevidenced.
- cMoveToAndActivateAgent::SetTargetObject 821936D0, cFollowPatrolAgent::SetTargetObject 8218F890, cEquipAgent::SetItem 8218D668: header-only provisional classes, no owner .cpp evidenced.
- 8239D6xx cGameBase forwarders/thunks: script/exposure name unknown.
- Neighbour triage (S209): 821304E8/821305A0, 82139178, 82173648, 821716C8, 82186DF8, 823969E8, 82140890, 82522BF0, 8213F1A8 and the 24-byte sub_82B* header initializers have no evidenced owner file; left todo.
- S210: 82A16FE8 (this+4 manager list at +0x70, this+8 sub-object; layout does not match the modelled cSpatialQuery), 825EA540 (VFX particle-node Update override, no vtable/class evidenced), 82565278 (RetScriptTypeRegistration of an unnamed AIE event class: vtable 820C9904 slot 1, reg 82C639A0; not cTodDawnEvent): owner not evidenced; left todo.
- S209: RetScriptTypeRegistration slot-1 overrides of cAIEvent subclasses (24+ events, e.g. 821EBDD0/E0, 82140268, 82148E60) and cAIEventManager::DestroyBody_821E5DA0 are now functional; entries above mentioning them are stale for those addresses.
- Slot-1 RetScriptTypeRegistration-like todo fns with unverified owner (vtable class not evidenced): 8219C7E0 (table 8207E598 slot 4), 82169DD0 (8207B5B4), 821F7020 (820828D4), 821FE6B0 (820840FC), 82163498 (8207B4E4), 8213AB80 (8207508C); shared 821E0438 (base of cGraphSeedPoint/cTargetMarker/pickups, owner base unproven); untyped event tables 82140708, 82140890, 82140950, 82144420, 82148F70, 82189BE8, 82189BF8, 8218A3A0, 8213F378 (AIE type not recoverable).
- 824A4380/824A4388/824A43D8/824A4428: vtable 820B5100 is not cLandVehicleProfile's (its ctor 824ABFE8 stores 820B5Axx); owner unevidenced, left todo
- 8213AE20/8213AE10 (cNonGameBase slots 0C/10 defaults): inherited CAttributeHandler::Virtual_0C/10 declared void() and overridden in ~7 classes; signature conflict, left todo
- 82374EE8 (cExplosionManager secondary-base adjustor thunk) and cRoute 821C6330/821C63A0 (stream-helper bodies, unmodelled): left todo
- 8250E4F0/8250E508 generic 24-byte this-adjusting member thunks (cPlayer table slots 2/3, shared with vtable 820E6C40): foreign, not cPlayer; left todo.
- 824F4918 (cPlayer slot 121) builds stack event-helper objects (vtables 820C9F38/820C9F30, VMX stvx): unmodelled; left todo.
- 824F2E88/824F2E98 RetScriptTypeRegistration-style getters in sibling table of vtable 820BC690: owner class unevidenced; left todo.
- 8214BA58 cAiPlayer tick override (vt 8207BB20 slot 110): not written this pass (VMX script-position copy + 5 Forget loops); next session.
- cPlayer large bodies deferred (size/complexity, owner cPlayer): 824F3F98 (1156 B), 825034C8 (612 B), 824F5010 (960 B), 824F6B78 (2116 B), 824F59B8 (356 B, camera/HUD 0x30 routine)
- 821FB610: not cStaticInterestingObject; iterates dynamic interesting-object list at mgr+0x234 (dead cleanup/update), called from AI manager update 821472F8 -> real owner is cAIInterestingObjectManager (not written; file has others' uncommitted edits).
- 82499C10: not cWaterProfile; surface-pair contact fn using surface profile table 8309C8B0, caller 82499FC0 (2684 B). Owner not evidenced.
- 8251C1F0: collision-pair callback, prop ptr at this+4; not evidenced as cVehicleDamageProp member.
- 82573F08: cGangInfo not evidenced (only address adjacency); virtual-dense class, this+0x28 = character.
- 82350290: pool destructor body (0x800 x 0x1C entries), called from DeletingDtor_8234F210/StaticDtor_Derived_82B5A4F8 (cPoolBase); not cDemoSettings (size 0x18).
- 8240E518 (cGameControlManager update, 868 B): owner OK but replay reader/parser stack cursor structs (825379E0/82537280/82536EF0/825382B8) not modelled; not written. 82204638 (cRegion) not examined.
- 82204638 (726 B): owner is cDistributionMission (sole caller TryAddEntry_82204550; not cRegion); body builds a temp multimap<float,cRegion*> (region +0x24/+0x20 ratio < 82BADDDC) over equal-range groups of m_Regions (822109E0/82210870/8220F3A0 todo helpers) and picks a random lowest-ratio entry with the 82DE2368 LCG; helper tree types unmodelled, left todo. (8240E518 written S209 as ControlManager_Update_8240E518.)
- 82202AC8 (save-stream float writer), 822032D0 (arity unclear), 8220A190 (empty blr), 82140708/82148F70/82148F90 (RetScriptTypeRegistration-style, owner class unknown), 82130318 (static list teardown on 82DE5228): owner not evidenced; left todo (S209 window scan).
- 8252DBD0..8252E048, 8252FD30..8252FD68: ~139 compiler-generated adjustor/vcall/deleting-dtor thunks; no source form (left todo).
- 825344D0 / 825344F8: widely called time helpers (DNC/NETMSGS/Frame callers); no single owner evidenced.
- 8254A190: dtor body, vtable 820C7438 slot 0, ctor cQList_Ctor_82549EB0; class unnamed.
- 82580360: dtor body, vtable 820CA8E8, ctor 8257B2C0 (todo); class unnamed.
- 8254D0B0: returns &g_ExposeTables_82C635E0 (SaveGame::cSaveStream script table, vtbl 820C7D18); cSaveStream.h has no RetScriptTypeRegistration slot modelled, owner weak.
- S211: 82569370 (SpeedTree physics-container init: 32x20 slot table, zeroes +0x1408, 0xFF fill) / 82569440 (frees the slots, calls 82569370): SpeedTree\Physics.cpp is evidenced by sibling 82569B28's string but its class name is not; no Physics.cpp file exists, left todo.
- S211: 825456E0 (344 B ctor, vtbl 820C7748, 4 sub-records at +0x30/+0x50/+0x90/+0x94 with vtbl 820C7740), 825488D8 (VMX random-vector helper, caller 82547B40), 82599540 (cross-product z clamped to +-82C63D60, callers 82594938/82594BE8/82598BE0): no owner class evidenced, left todo.
- S211: 8258B040 (save twin of 8258AFC8, calls base-profile save 82581AC8) and 8258AD40..8258AFC8 belong to an unnamed profile class (vtbl 820D33BC..); NOT cHUDPromptProfile (vtbl 820D31C8), so Linear/cHUDPromptProfile_SetStateFrom* names are suspect; left todo.
- S209 SpeedTree Physics.cpp (src/shared/SpeedTree/Physics.cpp, new): 82569370 Reset / 82569440 ReleaseAll written as PROVISIONAL cSpeedTreeBodySlots (slot table in the forest object: 32x20 body pointers +0x08, indices +0xA08, row counts +0x1408, 0x1000 flag bytes stride 0x20 at +0x1491). Deferred: 825694F0 (1236 B, per-tick VMX distance streaming of those slots), 825699C8 (348 B, nearest-slot steal; VMX), 82569B28 (2616 B, Physics.cpp assert path; builds per-collision-object hk shapes with vectors/matrix math, calls 82723178 collision-object getter). 825683A0 (124 B) is the forest-side caller (forest +0x24602 flag, +0x214B0 tree vector) - belongs in the cSpeedTreeForest file, not Physics.cpp. Thunks 82569220 (this-0x18 -> cSpeedTreeForest deleting dtor), 8256A560, 8256A568/8256A570 (this-0x16C -> cStaticTree::RetClass/IsA) need the multiple-inheritance layout of cStaticTree/cSpeedTreeForest first.
- S209 8256A590..8256AE10 (8256A5E8 min/max/avg accumulator with count at +0x14, flags +0x08 bit1 avg/bit2 min/bit3 max; 8256A818 path-length accumulator; 8256A6B8 forwards a vcall to an element vector): a unnamed save-stream-serialised statistic family; no assert path or string; owner unknown, left todo.
- S209 8258AD40..8258CF00 (820D33BC is cTriggerComponentA in cTriggerComponent.cpp, NOT a profile class): 8258B108/B290/B3D0/B528/B680/B7D8/B998 set a state value at +4 (0..3) and push 6 attribute values from the +0x1C config (0x14,0x18,0x1C,0x20,0x24) into the object at DAT_82DE40A8->+0x6C->+4 through vtable +0x20/+0x24; called from 825831D0 (1096 B state tick) and 82584BF0. No string/path ties them to a file (InitialExperience is off-limits); owner unknown, left todo.
- S209 821F3450 (cAIEvent MatchesSubscription-style override shared by vtables 82081E28/E4C/E70, between cNotFacingTargetEvent 82081E04 and cObjectTargetFoundEvent 82081E94): the three owning event classes have no header/evidence yet; 82140890/82140950/82148F70/82189BE8/8218A3A0 (3-insn returns of 82BAD2E8/D30C/D498/ACD34/ACFF4 registration objects) sit in a secondary vtable slot whose owner class is ambiguous; 821E5D28 (cAIEventSubscription dtor body) needs a declared dtor in the shared header (changes other TUs); 821E6888/82186DF8/82139178/821F39E8/821C21D0 owners unevidenced or class not modelled.
- 8240B0A0/8240B110/8240B190/8240CD00/8240D188/8240D1A0/8240D6C0: owner classes of vtables 820AACD4,820AACF8,820AAEC0,820AAF68,820AAFC0,820AB018 not evidenced (cGameControlManager.cpp is migrate-only); left todo.
- S212 (subagent): resolved/now functional: 82161F78/82161F98 (cPathObjectOwner callbacks), 821750B8 (cTraversalParams array dtor), HUD timer callbacks 823DA560/823DBAB0/823E3548/823E3680/823E4338/823E4380/823E8DC0/823E9B58/823E9B60/823F2E20/823F7CD0/823FD980/82408FD8, 82400D10 (HUD msg list erase), 8265F7E8/8265F810, 82440028, 82438080, hk*Class destroy callbacks (82958C08/829DAF50/8298B748/82958A08/829DCB58/8295E288). Stale entries above for these addresses can be ignored.
- 823E6A50 (HUD_cVehicle): calls HUDTimerInit_824065A8 with THREE float args (f1,f2,f3; f3=820722DC) but the shared declaration/definition (HUD_cTimer.cpp:347, HUD_cEnforcerRating.cpp) models only two floats; fix the arity everywhere first. Also needs 823E6AB8 (VMX, 536 B).
- 823D18C8 (vtable 820A7C1C slot 24, constants upload via D3DDevice_SetVertexShaderConstantFN/SetPixelShaderConstantB): owner class of 820A7C1C unevidenced and XDK D3D signatures not declared.
- 823D3038 (ctor chain over 823D2B58, vtable 820A7DC4): owner class (health bar?) not modeled.
- 821615B0..82161660, 82160EA8, 8213EC88, 821425C8 (small AiNode/static-getter slots): owner class not evidenced; left todo (subagent sweep S211).
- Secondary-vtable thunks left todo (no owner source file): Live::cSessionRestart/cInviteSender/cFriendBanList/cLocalPlayer/cInvite/cMonitorPlayer/cPreferenceManager/cFriendList dtor thunks 8245D698..8245D928, XUIFE_cGameStaticEntity 8269ABD8/AD10/AD48, cTraversalFinishedEvent/cPainVocalEvent/cObjectApproachingEvent 82184808/20/38, cScheduler 8232EF38, cNetPlayerSession 824712F8/82471300, cSpeedTreeForest 82569220, cTransformingCar::Unknown thunks 824F1CD8.. (owner class of -13872 adjust unproven), bare-b HandleAttributes forwarders (owner class unproven).
- Sweep S211b (DeletingDtor/ctor/vtable-setter boilerplate 16-96 B): 140 todo rows store a vtable at +0; only ~21 vtables are shared with a named row and all of those resolve to grab-bag/migrate-only files (PlainVirtualClasses, SingleBaseCtors, HandSmall*) or unevidenced classes. Left todo: 8295B040/8295B7E0 (hk null-checked "refcount=1; set vtable" ctors, vtables 82047A24/82047B34: class name not evidenced), 829F3650 (dtor, vtable 8204F7AC, calls DtorThunk24E5940), 8294E6F8/8294E348 (vtable 82046804), 821804A8 (cAIMemoryRecord copy ctor, vtable 8207C0C8; header-only cAIMemory.h, no .cpp owner), 829FDF94 (EH funclet).
823148F8/82314BA8 (AI_cStateMachine2_*, in src/shared/character/cBaseActionIF.cpp): cStateMachine2 is header-only (fundamental/cstatemachine2.h, no .cpp in source_paths.txt); both sit between cBaseActionIF members 82314870 and 82314A98 and are only called from them, so likely cBaseActionIF.cpp statics/state handlers; owner not proven, left in place pending prefix rename (name must equal csv).

- 826DA7A0/DAA10/DAB30/DB040/DB1A0 (XuiButton/Checkbox/RadioButton/ScrollEnd/List Register, inlined static propdef) + 826DBAB0..826DCFC0 (their CreateInstance/ObjectProc bodies, 826DBB28/DC600/DCBC0 ObjectProc thunks): plain-state classes (no vtable, 0xC-byte Button state) not modeled in src/xui/XuiClassRegister.cpp; ObjectProc bodies call unmodeled XUI helpers (826F0AB8, 826E18B8, 826EAB20, gap_826D94F8). Left todo.
- 82A48640/82A48770 (CNearest*EntityInfo family): vtable 82055620 slots 0-2 point at 82A48340/82A483F0/82A48450 (VisibleEnemy region) and GetClassKey is slot 3, contradicting EntityInfos.cpp slot labels; owner/slot unresolved, plus callees 82A473B0/82A471A0 unmodelled.
- 82A16CE8, 82A16FE8 (near cSpatialQuery): not cSpatialQuery members (different layout: +0x10 table / +0x70 listener array); owner unevidenced.
- 82A04F10 (returns data 82D26F50), 82A38130 (CSeedPathObject +0x184 deref), 82A24A00/82A24CE8 (constraint, unknown float const 82000A94): owner/type unevidenced; left todo.
- S212: 8220D8F8 (pool-table dtor, vtbl 8208418C, called by Dtor_82202730 on mission-table sub-tables +0x25F0/+0xC0) and the 8220ECE8..8220FFA8 group belong to the unnamed 0x4C10-byte mission table (vtbl 82084188); no class name evidenced; left todo. 82209178 ReserveCheckPoints (ExposeMethods_822080A8 owner unresolved: cRaceMission.h has list at +0xD4, not vector<int>).
S212: 82506AD0 (string-holder equality: char* at +0, flag byte +4; not the 0x1c cGameMessagePayload, no vtable/owner evidenced); left todo.
- 82598E80 (Vec3 from vslot 0xBC of *arg, w const): no owner evidenced. 8260BD00 (scalar deleting dtor, vtable 820E5958 shared base, string at +4): owner unknown. 825E4A58 (SetStreamSource wrapper, VFX): owner unknown. 825BDDA8/825BE020.. (12B cTSMShader-adjacent address-returning stubs): meaning unknown. 825D4D80 (this-0x108 thunk): owner unknown. XDK-lib ranges (D3D/Xui/D3DX/XACT, 826AF000+) are library-matched, no source owners.
- S213 subagent batch (left todo): 82201B20 (this has +0x90 float/+0xA0 vector: conflicts with cMission.h layout (cStringc at +0x80, vector at +0xB8), owner/type unresolved; VMX matrix copy). 82356968 cEquipmentInventory (intrusive RWS list relink via 8236AF60/8236B058, unmodelled). 82369730 cWeapon (VMX normalize/cross). 82395678 cGameBase (float fade + unmodelled 82DE2708 table/vslots). 823CB500 cBossInfo (stream checksum accumulator, unmodelled 823C9300 + globals). 824F53D0 cPlayer (VMX). 824F69A0 cPlayer dtor body (~15 vtable writes, unmodelled members). 821E61C0 cAIEventManager (replay read, unmodelled 82A1xxxx/82537xxx). 82146A98 cAiManager (profiler-zone fn, not researched). 826A0658/826A2220 zone dispatch (3 subclass events with unmodelled vtables 820E8010/34/80 + type globals).
- S214 mid87 subagent (left todo): VMX/float-heavy: 821306C0 82136C90 8215D1A0 821F22C0 82227F80 822844D0 8235A700 8235EA00 823662C0 8238F298 82397480. Unmodelled types: 821540B0 821BF5B0 821C3668 82203A20 82207490 82207768 82356FC8 8229E920 82404E18 (std::string/handle lists/ctors). Owner file migrate-only (cAnimActions): 82228CB8 82245620 822460E8; 82224DE8 (cCommonAnimProfile dtor, needs virtual dtor + ~33 vtable resets). Parser: 822852C8 82414BC8. 82373A20 (cProp caller, iterates global object array; owner not evidenced). 82497AB8 (cSurfaceProfile-neighbour; scans entries 0x30 stride with IsA-chain walk on +0xA0/+0xA4, caller 822B3140, owner not confirmed).
- S214 mid87b subagent (left todo): inlined cAIEvent/intrusive-list event posting (owner method unconfirmed): 8235F1C8 82518CD0; matrix/VMX: 8251AAA8; inline D3D state: 8259EE00; embedded Havok-style ctor with unknown class (vtable 820B4B44): 8247F7A8; GOM console-registry ctor, class unnamed: 823921D8; unnamed std::map-holder ctor (vtable 820D332C, not cHUDPromptProfile size 0x18): 82587AC8; stream printer called from 82539308, not a cExplosivesSkillProfile member: 825411A8; cNetCommManager-ish many cross-module externs: 8246A5C0; secondary-base this-0x18 + unmodelled lists: 825B9B40; rest of mid87 lines 43-87 not examined (research cap: owners unevidenced via vtable slot-0 data tables only).
- S215 near3 subagent (left todo): VMX/float-heavy: 8215B070 8235F398 82397328 82397B10. No owner evidenced (vtable/this unidentified): 82150FB8 (returns 82DEDA68, vtable 8207B3E0 slot 6) 822B6D08 (weak-ref detach at +0x11C/+0x124, 4 vtables slot 2) 8239D720 (this-0x40 thunk to DeletingDtor_82395100, class of vtable 820A1618 unknown) 8239D728 (virtual 0xC0 forwarder) 82480C70 (b 824C2C20) 824F2058 (this-0x18 -> DeletingDtor_8248DD50) 824F2088 (this-0x314 -> DeletingDtor_82484D20) 8251EE38 (b 825191C0) 82524400 (virtual 0x4C4 forwarder) 8247D0C8/8247E238 (vtable 820B00D8 slots 3/5, phantom pickup base unmodelled) 8269FA40 (counter at +0x90) 8260F0F0 (deleting dtor, vtable 820E6E14) 826A0EA0 (array dtor of 0x22 zone members) 823B05C0 (XDK D3D format map, not cScreenCapture) 821E8BA0 (std::wstring ops, not cString) 825BE2D0/825BE478/825BE5F0/825BE768 (address-returning stubs, see 825BE020). No cRaceMission.cpp owner file: 82206588.
- S216 near4 subagent lines 1-120 (left todo): no owner evidenced (anonymous vtable-slot returns of 82DE... data/strings, Slot thunks to unmodelled vtables, small bodies w/o owner): 8213AE50 8213BAB0 8213C5F0 821426D8 82142718 82144410 821447B0 82144CF0 82144D00 82150F40 82159F48 8215B7F0 8215B860 8215CF50 821617E8 821621C8 82165DE0 821680B0 82184910 821865F0 82186EA0 821873F8 8219AD98-8219B070 821A0BE0-821A1978 821ABDE0 821CA6B8 821E0558 821E0570 821E30F8 and 821E3728-82278828 range (audio/anim profile bodies, event ctor/dtors).
- near4 rows 121-332 (S212 sweep): ~47 this-adjusting DeletingDtor thunks (824F1DD0..82534490, 82376840..8260F2A0 etc.) have targets only in migrate-only DeletingDestructors files and ~25 slot stubs share vtables across several classes or an unidentified base (e.g. 8238C3E8, 8238D7B0, 82518418, 825CCC30, 825BD848, 823A0FC8 'CEntity'); left todo, owner not evidenced.
- near5 (work/near5.txt, 95 rows; 5 done): remaining rows left todo: neighbour class was wrong or owner unevidenced (script-table slot-0 entries 82368330 82575788 8269F090 8227A6D0 8258xxxx etc.), need unmodelled std::list/deque/string inlines (82592A18 825FA970 8221AB10 825262B0 82582720-family siblings 8247F448 825D5EB0 8253A3D8 8239DD08 821E9F30), vtable-fill ctors/dtors with unmodelled base chain (822488B8), duplicate TickUpdate of an unidentified cManagerBase subclass (824EEB30), or VMX/float-heavy bodies (82363A60 824ECF00 82586538 8229D0A8 82519DA8).
S212: 823263D8 (cScheduler vtbl 82095D5C slot 11, 328 B) reverted to todo: owner src/shared/core/cScheduler.cpp is migrate-only; no real owner file evidenced.
- near6.txt lines 151-446 (partial pass, 12 done): remaining todo rows left unresolved - neighbour-class hint unproven (e.g. 82546070/82546088 cPlayerStatManager stat-table accessors, 8252A9F8 cTrafficLight, 82519F50 cProp, 82573D10 cGangInfo, 82487380 cDynamicBody inlined list-unlink), no vtable/caller evidence (8239D6D8, 82581A50, 8260CF18), migrate-only owner (cGameControlManager 8240D6A8/8240D658), do-not-touch owners (cTransformingCar, cVehicleController, cLexer...), or >~100 B/slot-0 dtors/VMX not attempted.
- near6.txt lines 151-446 (S213 pass, 3 more done: 824635B0, 825BFA18, 825E60C0): rest left todo - vtable 820D32B0 callback-entry slots (82581ED0/8258AEA8/8258BCB0) belong to do-not-touch cCallBackManager.cpp; cGameControlManager/cTrivialVirtual_82412D80 (82412FE0, 8240D6xx) migrate-only; "cGangInfo/cHUDSettings/cBody" gap_ rows (823F7800, 823F78A8, 82573BD0/C80, 8247FA68/FB08, 82488158) have no vtable slot/owner evidence (rows are plain-call helpers, labels are guesses); 8260F2B0 XL_cSession thunk, 8269E3E0 vbase-adjust dtor thunk, 824EB3F0/825B78D0 float-heavy, 824EE9F0 owner class of vtable 820B3958 unproven; all cPlainVirtual_*/cTrivialVirtual_* rows are placeholder classes (no owner file).
- near7.txt (S214 pass, 1 done: 82368CE0): rest left todo - VMX/float-heavy (8252A158, 82394808, 8221DA68, 821C4F98, 82514FF8, 8231AAE8, 82365FA8, 82367F00, 825668D8), STL ostream helper 821E2E98, owner not evidenced (82415358 slot-0 vtables 820FCCB0/8, 823E22D0 HUD sniper component ctor, 822C8C30 ragdoll-side ctor, 82185168 listener-update loop), big ctors on unmodelled bases (82484A48 cDynamicBody, 82516EB0 cProp), template-string time formatter 823CC520, 8235DA40 sound-event post.
- 8239D6D8 (vtable-thunk slot +0xCC) / 82546070,82546088 (indexed ptr-table getters) / 8240D658,8240D6A8 (vt 820AAF68 key-list class, not cGameControlManager) / 824EE9F0 (DeleteGameObject override of an unnamed derived manager, vt 820B3958) / 82519F50 (slot lookup, vt 820BE828 owner unclear) / 8252A9F8 (small secondary vtable 820C2690, not cTrafficLight) / 823CC2D0,823CC3F8 (enum->localised string switch, owner unevidenced): owner class not evidenced (near6 label is address-neighbour only), left todo.
- S213: 823D2920 (returns this+0x120, type 6 flags 2) is the last slot of an unnamed vtable in the 8222B920+ block (siblings 823D2598/823D28D0 share the slot shape, 823D12B0/823D30A8 before it); class name unevidenced, left todo. 8220A190 (blr) is called directly, not in any vtable; owner unevidenced.
- S213: 8220B430 (cRooftopRaceMission racer-advance handler, 804 B; asm in work/d_8220B430.txt): r26 = racer progress (+0x24 index, +0x28 value), checkpoint vector at +0xD8/+0xDC, calls 8220C070/82257E20/8220C4F8/RooftopRace_UpdateCheckPointIcon/CreateLocalCheckPointIcon; arg types of the helpers unmodelled.
- S213: 8220A810 (652 B, mission registry 82DE23CC +0xC0 hash + Live singleton), 82207490 (580 B, inlined weak-ref stack temp), 82A24D78/82A24DC0 (8-byte factories, vtbl 8207CB08 = helper object stored at cPedestrianWanderAgent+0x134, class unnamed), 8245D5xx/82459AA0 (vbase/member-pointer thunks, compiler-generated): left todo.
- S213: 825065A0 (64 B, returns Matrix at this+0x160) sits in unnamed cNonGameBase-derived vtable 0x822403F8; owner class unevidenced.
- S213: 825065E0 (12 insns, copies Vec4 at arg+0x190, sret) in vtable 0x82240434 beside cGameBase::Virtual_184; derived-class owner unevidenced.
- S213: 82506AD0 (124 B) string-key less/equal comparator (flag byte +4, char* at +0); no vtable, owner unevidenced.
- S213: 825092A0 (sets g_bUnknown82DE262F=1), 825092B0/82509380/82509508/825097E0/82509C78/8250A060/8250A270 (console cmds: Stun/Apocalypse/summon/possess/combust) — neighbours live only in migrate-only cDebugConsoleCommands3.cpp; real owner (cSummoner.cpp?) unevidenced for the handlers.
- S213: 82531708/82531880/82531D18/82531DA0/82531F50 are handlers in console/message table at 0x82286570 (flags 0x400xxxxx); table owner unevidenced. 82530A70..82532xxx 8-byte functions are this-adjust thunks to DeletingDtors.
- S213: 8220D8F8 (84 B, dtor body of 256-entry 0x14-stride array pool, vtable 8208418C) only called from cMissionManager Dtor_82202730 on a sub-table at +0x164; class of that table unevidenced.
- S213: 82222DA8 (36 B, returns *p or default g_f82BADF5C float) helper of animation code (82222AC8); no neighbours in src, owner unevidenced.
- S213: 82315FF8/82316328 accumulate fields into double at +0x38 with u16 count at +0x4A (not cGameDamageProfile; class unevidenced).
- S213: 82325EC8 (72 B) interlocked increment of 82DE25BC wrapped by 82743890/98 (lwarx/stwcx + mtmsrd); compiler/lib intrinsic, no owner.
- S213: 8216A460/8216A510/8216A640 Kynapse path-query glue (sub-objects 8207B5B4/8207CAF4/8207CB08, 82A22DC8); owner unevidenced.
- S213: 8213E4D8 (12 B) returns Havok allocator global 82D1AEE8 (hkMemory-style getter); called only from 829F6EE0; owner file unevidenced.
- S213: 82480208/82480268 pooled-array element dtor bodies (vtable 820E5958 shared by ~170 users, pool free 8294E7F0 nSize cap&0x3FFFFFFF); generic container, owner unevidenced.
- S213: 82481028 (120 B) cTransformingTruck-vtable secondary-base slot (this-0x3ABC, calls vslot 0x34 then 824CCA98 CheckWheelsClear); secondary base class unmodelled.
- S213: 82140708 (returns ExposeTables 82BACF50, vtable after cFriendlyFireEvent) / 82140950 (returns 82BAD30C, vtable after cPainVocalEvent): RetScriptTypeRegistration of event classes that have no header yet; class names unevidenced.
- S213: 82140D30 (40 B) returns linked object (g82DE3F3C+0x124 - 0x20) or 0; same helper as CBaseActionIF_OwnerIsLinked inline, owner unevidenced.
- S213: 82140EA8 (signed mod helper), 82140E00/821865F0/821F39E8 (VMX), 82186EA0 (std::basic_string<wchar_t> _Myptr instantiation): no owner file.
- S213: 82189BE8 (ret 82BACD34) and 8218A3A0 (ret 82BACFF4) are RetScriptTypeRegistration of event classes not in cActionFinishedEvents.h; class unevidenced.
- S213: 8224E010 (audio curve evaluator, caller 8226DED0 unowned), 8224BA40 (abs helper): owner unevidenced.
- S213: 82442700 (enum->category switch, caller 823F93A0 HUD, unowned), 82400858 (std::map lower_bound of sHUDNamedEntry): no owner file.
- S213: 8245E7D8 (fills net-manager settings block at g_pUnknown82D98EE4, caller 82616C20): cCWLive vs cCWNetManager owner unevidenced.
- S213: 825652A0 (lwz +0x40 accessor folded across RetCustomEventID/RetTodID/RetGang), 824F2E88 (RetScriptTypeRegistration ret 82BACC5C, class unknown), 824F1FB0 etc. (this-adjust thunks): no single owner.
- S213: 8236B8D8 (script RetWeaponPriority tail-call vslot 0x430 under cEquipment expose table; sits among cGrenade statics): owner ambiguous.
- S213: 8238D7C0/8238D7B0 (cJammer* vtable slots, vtable class unresolved), 8238F9F8 (4 B between cMainGame/cTimeTrialGame vtables) : class unevidenced.
- S213: 82130318 (shutdown of global list 82DE5228/522C, no source owner for the global), 8238A690 (cFile line reader, caller 8238A3C8 unowned): owner unevidenced.
- S213: 82481B80/8248A5F0/8248A338 (cStaticBody 4-byte vslot stubs; vtable class/slot index unresolved), 82519140 (cVehicleDamageProp slot, VMX), 826A0EA0 (cVOATriggerZone array dtor).
- S213: 82519078 (cVehicleDamageProp slot, VMX).
- S213: 82700000-82800000 todos are XDK Xui library code (no owner file).
- S213: 82800000-82A00000 todos are XDK/Havok library code (XGRAPHICS, cPlainVirtual_*, Device): no owner file.
- S213: 82166368 (cTraversalCallback.cpp, VMX, no file yet).
- S213: 82188E40 (std::ios_base init, CRT).
- S213: 8217B2F0/B300/B310, 8217E4xx-8217Fxxx 12-byte script glue thunks (ScriptGlue family, migrate-only; owner class unevidenced).
- S213: 82140950 returns reg 82BAD30C; sits after cPainVocalEvent's folded deleting dtor in a sibling sound-event vtable (class unnamed).
- S213: 822BAF90 (cCharacterMotion VMX).
- S213: 8220FD28 (std::vector<0x1C-byte elem>::reserve instantiation), 82297210 (std::list too long).
- S213: 82530AA8/82532298 etc. (cLift/cLiftPrototype this-adjust deleting-dtor thunks): no source form.
- S213: 825633C0 (vector<0x1C>::push_back), 82593240 (vector<16B>::size), 82562050 (script glue vcall): STL/glue, no owner.
- 8248A5F0/8248A338/82481B80 (S213): cStaticBody 4-byte vslot stubs; vt.py neighbours mix cStaticBody/cBody tables (slot index ambiguous), left todo.
- 82480830/82480C70 (S213): 4-byte vehicle vslot stubs (cCar/cVehicle-region, shared by cTransformingCar table); owner class of the shared base slot not evidenced, left todo.
- 8239D6C0/8239D718 (S213): this-adjust (subi 0x18) thunks into DeletingDtor_82398888 (migrate-only DeletingDestructors.cpp); owner class of the secondary base not evidenced.
- 8248A338/8248A5F0 (S213): cStaticBody; 8248A338 has a prologue (not a stub); 8248A5F0 estimated vslot +0x30 but cGameBase has no Virtual_30 and the slot arithmetic is unverified; left todo.
- S213 dtor-thunk sweep (work/dtthunks.txt, 544 subi/addi->DeletingDtor thunks): only those whose next fn is a file-owning class member with a matching dtor were written (cSupplyEntryPoint, cTeleporterDoor, cWeaponCabinetDoor, cLift, cNetBase); the rest need a dtor->class map (DeletingDtor_X names carry no class). 824F1FB0/824F2098/824F2180/824F21C8 (cVehicle script-thunk run) left todo.
- dtor-thunk sweep 2: remaining ~160 thunk targets (e.g. 824C21E8, 824C5C78, 82520A48, 825291D8, 8252A7B0, 8251CE98, 82523EF0 [2 cPrismaticProp files]) have unmodelled dtor bodies/no Vtbl_ evidence; left todo.
8227D1D8 (min/max tracker, owner cAudioEmitterGroupProfile vs cAudioPositionProfile unclear); 8247F3D8 (vector lookup by +0x40 key on this+8 object; callers 824B2F48/824C47A8, no owner evidenced)
82480368/824803D0 (pooled-array member dtors called by cLandVehicleProfile Linear_824AAC28 and other PoolDeletingDtors; element owner unclear); 8251C4A0 (sets +0x19C/+0x94 via vcall on this+4; base-class field, cVehicleDamageProp base unmodelled); 8238F9F8 (4 B b cGamePrototype::HandleAttributes, owner unclear: not cTimeTrialGame-evidenced)
82140708/82189BE8/8218A3A0/82189BF8 (12 B RetScriptTypeRegistration-shaped accessors returning ExposeTables 82BACF50/82BACD34/82BACFF4; sit between two event classes, class not evidenced)
821E36F8/821E3718/821E3728/821E3740/821E3770/821E3778/821E3780/821E6A80 (script getters between event-enum RetNames; owning cAIEvent subclass not evidenced)
82353638/82353688 (lazy-static singleton getters after cEquipment code; vtable 82098C94 unowned)
82325EC8 (atomic increment of 82DE25BC between 82743890/82743898 calls; neighbour cScheduler not evidenced)
82573B78 (-4 thunk to DeletingDtor_8256B480; owner vtable 820CA444 unowned); 82516A78 (vcall slot6 thunk before cProp::RetClass, no callers); 82A6F2A0 (b 82A1A3A0 Kynapse thunk, cAiKynapseHandle not evidenced)
824F21E0/82159FE0/82186DF8/8222FB50/82215278/82284F58 (member-array dtors / VMX / generic helpers; element type or owner not evidenced)
- 82374630 (cExplosionManager, 10 args), 823442B0/82343730 (cCrowdTransitionManager, globals-heavy), 82978F08/82978D38 (hkShapeCollection, no timer stream infra), 82166368 (cTraversalCallback, no owner file): skipped as too expensive/unevidenced.
82374630 (1052 B, cExplosionManager VMX trace loop, stack args): deferred, too large for the research cap
82376740 (ScriptMethod): owner only the migrate-only ScriptGlue.cpp
823761D0 (generic pointer-vector fill-insert, called by 821E94C0 and cExplosionManager ctor): no evidenced owner file
8236BC38 (744 B, cQList payload ctor via cNetRoleObject), 8236F698/8236F4B8/8236F540/8236F710 (global 82DE2640 request queue, qlist at +8, 200 cap): owner class not evidenced
- 824709B0/82470C20 (peer object: +0x94 id, +0x98 player, 0x9C-byte object allocated by cNetPlayerSession 82470F18): peer class file unevidenced; same class as sub_82470A70 in cSyncManager.cpp (itself a grab-bag placement). 82470180/82470370/82470548: STL vector insert template (memmove_s), no owner.
- 8247D0C8: owner class unevidenced (no callers/strings; this has +0x1C0..0x1C2 flags, vslot 0x1DC) - left todo.
- 8247E680/8247E810: tiny thunks (to ScriptGlue_8247E690 / ClearBuffer8294E030) in script-glue range; owner class unevidenced - left todo.
- 8247E9A8 (Report/Warning/Assert/Error message formatter) and 8247EBA0 (pool dtor helper): owner unevidenced - left todo.
- 8247EC80 (reverse-iterate listener array, vslot1 callback; 4 callers incl. cWaterProfile) and 8247EDC0 (calls 8298DA30): generic template helpers, owner unevidenced - left todo.
- 8247EE90..8247FB98 (8247EE90/EFC8/F038/F118/F208/F3D8/F448/F7A8/F988/FA68/FB08/FB80/FB98): generic string-table/pool helper range (callers: cVehicle part-name lookup, pool dtors); no owner file evidenced
- 82480208/82480268/82480368/824803D0: generic pooled-array container dtor/helpers (vtbl 820E5958, elem 0x14); template instances, no owner file evidenced (callers are only PoolDeletingDestructors/LinearFuncs grab-bags)
- 82481D78: tail thunk to cGameBase::RefreshClumpGraphics (823962F0); only address-adjacent to cBody::EnterPhysicalState, owner not evidenced
- 82482D00/82482D10/82482D20: vcall thunks (+0x26C) and a 2036 B call-free VMX math routine; no caller/owner evidence in src (proto final07=824D6BB8 only)
- 82484300: attribute-packet ctor of an embedded member at +0xD0 (strings CSystemCommands/COL) shared by cVehicle/cProp/cWeapon/cCharacter/cTransformingCar; class name not evidenced
- 824840F0/82484300/82484068: members of the unnamed component class with vtable 820B4B04 (slot HandleAttributes thunk 824840F0, attribute ctor 82484300, ctor Linear_82484068); class name not evidenced
82487088 (760 B): vehicle/body collision-event poster (vcalls 2F4/24C/250/240/244, +0x350 float, posts cAIEvent 0x67); owner class (vtable holding it) not evidenced
82487A78/824880A8/82488158/824882C0 (+82488490,824888F0): shared virtual slots in six character-family vtables (82089E20 cCwCharacter, 8208ABE0, 8208B1D0, 8208B8A0, 8208CB20, 8208D7F8); common base class file not evidenced
82480D50/82481028/824810A0 (+824810F8,82481100,824811F8): slots of secondary vtables 820B69C0 (cTransformingCar) and 820B7838 (cTransformingTruck) at +0x3630 sharing a common vehicle base; base class file not evidenced
8248A5F0/8248A6F8: slots shared by four vtables (82097170, 820974D8, 820C9BA0, 820DB620); common base not evidenced
8248B088 (deleting dtor, vtable 820B4EC0 slot 0, +0x1C safe-pointer node, base dtor 8298C730), 82489D70/8248A338/8248A708/8248A8B8/8248AB18/8248AE10/8248B148: classes behind vtable 820B4EC0 and the 820FF710..820FF768 function table not evidenced
82493900/82493A00/82493B00/82493C00/82493F00 (0xA0-byte physics shape-record builders/copy, only in 820FF8xx table), 82494FA8 (FillInResults 952 B, deferred - big inlined branches; owner cRayCast.cpp evidenced)
8220D8F8 (+8220F050, 8220FB08 family): 256-element pool container member (vtable 8208418C) of cMissionManager at +0xC0/+0x25F0; class name/file not evidenced (cDerivedObject is an invented placeholder in migrate-only DerivedDeletingDtors.cpp)
- 82492A58/82492B18 (shape-cast wrappers building (pos,1.0) vec4 pairs for ShapeCast_8248C3E0/8248C488): owner not evidenced (addresses sit in the 82492xxx region before cRayCast.cpp), left todo.
- 82493670 (504 B, world ctor: vtbl 820B4A14 shared with cBody.cpp L556, members 0x2B0/0x390, Havok version check via 82982A88; calls blocked 82493900): class name of vtbl 820B4A14 not evidenced; left todo.
- 82493CF8 (520 B, hit-target position helper using universe bounds 82DE3EEC+0x390): owner not evidenced; left todo.
82499B00/82499EE8/8249AA40/82499FC0/8249AB58 - slots of a separate vtable at 820B4B84 (not cBody 820B4628; sits after cBody table); class (2-ptr pair object, secondary at +0x10/+0x3020) not evidenced; owner unknown
824A0140/824A05D0/824A0670 - profile-side init (this+0x20 wheel count, +0x88 0x24-byte table; 0x6C-byte float-zero struct; 0xE40 ctor); owner class (wheel-group profile?) not evidenced
824A3940/824A39C0/824A3BC8 - array-free helpers listed in the 820FFCDC address table; owner class not evidenced
824A3A70/824A3BC8: float-zeroing of a 0x1B0-byte struct (profile-side, same address table as 824A3940); owner not evidenced
824A3C48: profile-struct copy/serialize helpers (0x80 struct copy w/ VMX), same cluster as 824A3940; owner not evidenced
- 82492A58 / 82492B18 / 82492B90 / 82492ED8: owner unevidenced (physics-world query helpers between cPhysicsUniverse::HandleAttributes and cWaterProfile; only caller is cDynamicBody 824865E0).
- 82492118 (HK_TIMER dump, per-frame physics step helper): owner unevidenced; only caller is cDynamicBody_StepTimer_8248F210 (provisional name), uses globals 82DE3EB4/82DE3EEC.
824BCD90/824BCDB0/824BE210: vtable slots in 820B6C24 and 820B7A9C (base 82482970 family); owner class not evidenced (copy 32B from this+0x1970 / b 82482B50 / b 824CD210).
- 8248D060 (contact-pair callback, vcall 0x22C on this+4), 8248D2D8 (HK_REPORT/HK_WARNING swprintf message hook, Havok error handler): Havok lib, owner class unevidenced; left todo.
- 8248D700 (Havok memory-pool size table setup), 8248D940, 8248DAD8, 8248DEA8: Havok lib init, owner unevidenced; left todo.
- 82492ED8 (iterates array at this+0x90, hkpEntity property lookups via 8213BD00, calls vslot 0 of arg): Havok world iterator, owner unevidenced; left todo. 82492118 (HK_TIMER log), 82492B90, 8248F2C8 (11852 B, Havok layer/collision-filter setup) deferred.
- 82499B00 family: dtor of 0x6030-byte object (vtable 820B4B84, base 82096E80; two 128x0x60 element arrays at +0x10/+0x3020, element dtor 82499B88) allocated in cPhysicsUniverse.cpp:0x5E4 but sits in address order after cWaterProfile; class name/file still unevidenced.
824E5770, 824E57D8 (tiny accessors: type 2/3 item vec count at +8->0x108/0x10c; vcall slot2 ==0x18 check) - owner class unevidenced; left todo.
824E5860 (vslot 0x1ec/0x1f4 texel-ptr getter, calls 824E57D8) / 824E5918 / 824E5940 - owner class unevidenced; left todo.
82506610/82506700 (.hrep replay log file open via cFile::OpenForWrite, globals 82DE3F49/82DE25B3) - owner class unevidenced; left todo.
82136278 (falloff over array of 0xA0-stride entries, count at +0x148) - owner class unevidenced (not cActivityManager); 82509380/825092B0 console cmds - command names unevidenced.
82261A50..82262F00 family: vtable 82085720 = XAUDIO::CRouterEffect (XDK static lib; only slot 10 GetInfo named) - sibling slot names unevidenced; left todo. 8213A7D0 (cMemoryBlock alloc helper, ptr+0x18) / 82222DA8 / 82213348 - owner unevidenced.
824E5918/824E5940: ctor/dtor of a two-vector struct (16B elems at +0, 12B elems at +0xC, static-cap flag 0x80000000) - between cObjColLoader1 and later loaders; owner unevidenced.
- 8241A110/8241A9E0/8241ACA8/8241B4B0/8241B608 (XL_cPreference.cpp range, 200-1050 B): big preference ctor/serializer/update state machines with std::set tree erase and per-setting tables; deferred, owner file evidenced.
- 82419FF8 ("left"/"right" handedness text via 82D94DD8 UI slot) and 82419098 (completion-record virtual-base thunk): owner class not evidenced.
- 8241C078 (cUpdate-derived ctor, vtable 820AD148, base init 8241BDB8) and 8242B600 (deque/list erase iterator): owner not evidenced.
- 82445440 (FILETIME -> wcsftime "%d/%m/%y" wstring): owner not evidenced.
- 8241BDB8/8241BE48/8241BF68/8241BFE8/8241C078/8241C150: cUpdate-derived class family (vtables 820AD008.., secondary this -0x9C); owner file not evidenced
- S215 8241D2D8/8241D908/8241E8A0: deque + ref-counted map-insert + stack temporaries (XL_cSession/XL_cSessionInfo); needs modeled RefPtr/cUpdate types.
- S215 82424098/824240A0/82426528: 8-byte vslot constants (8 / this+0x10 / 4), no vtable owner evidenced.
- S215 8242B600: deque end-iterator build (sub_824487A8), owner unevidenced (only caller strings). 82424FF8: std::string ctor from 4 ptrs, owner unevidenced. 824212A8: float-compare predicate on obj+0x58/+0x114 (likely session-search sort), owner unevidenced.
- S215 82428EC0 (XL_cStatistics.cpp): virtual-base stream-like object ctor (new 0x28), needs class model.
- S215 8245F520/8245F670/8245F998: replay-parser HOSTING/CONNECTING state serializers (caller 8245FC20 "CWNTMANSTATE"); owner file unevidenced, stack-temp heavy.
- S215 824803D0 (108 B pool-vector dtor body), 8248A6F8 (clear +0x2d0 then sub_82481E28), 8250E170/8250E180 (Lua wrappers into ScriptGlue_8250E6B0/8250E720, migrate-only; script method name unknown): owner unevidenced.
- S215 82422AE0 (396 B dtor, 13+5 RefPtr members, vtbl 820ACE24; DeletingDtor_82422A78): class name/owner unevidenced. 8241F1D0 (deque scan; 8244B178 arity clash) and 8241E8A0 deferred.
- S215 82509380 ("Stun claims %d victims"): this-adjusted (r5-0xab8) handler building a stack action message (vtbl 82089DC0/8208B0FC); owner unevidenced. 8243B138/8243B280: list at +8 owner class unevidenced. 82506610: helicam .hrep recorder start (caller recordhelicam), owner unevidenced. 82439DD8 XL_cStorage save-stream writer: >research cap.
8241B4B0 (344B) XL_cPreference save/load of statistics page: needs cLoadStream chunk iteration + tree erase of unmodelled types; deferred S215
8241BDB8/8241BE48/8241BF68/8241BFE8/8241C078/8241C150 iostream-style virtual-base ctor/dtor family (vtables 820AD008..), no owner file evidenced; S215
82429090 (556B) XL_cStatistics map-lookup+refcount list splice with stack iterator temps; deferred S215
8242FA40/8242FAC0/8242FCE8/8242FD68 (statistics stat-write handler class near 8242FF00): class name not evidenced (vtables 820ACB88/820ACE50), needs 8242FF00 modelled first; S215
82433A90 deleting dtor (vtable 820ACB98, cScriptHost-derived) owner class unevidenced; S215
82433B78 (400B): session-invite/arbitration submit; this-class unevidenced (callee of SubmitPending), vector push 82448DB0 stack temps; S215
82440940 (860B) cAchievementReadQueue completion: inline cAchievementSet construct + refcounted callback temps; deferred S215
82441410/824412B8 (statistics-like save/load loops over global table at 82DE2E00): owner unevidenced; S215
82442158 (380B) achievement-unlock HUD handler: owner unevidenced; S215
82434B60/82434CB0/82434CC0/82434DC0/82434DD0/82434F90/82438240 tiny vslot accessors, no owner evidence; S215
82421760 (888B) specific-session search begin: gotos with inlined session-list/ref-list lookups; deferred S215
82462D98/82462E60 matrix 4x4<->3x4 pack helpers used by net senders: math owner unevidenced; S215
82466AC0/82466BC8 net message senders (SendMsgTo) owner unevidenced; S215
82612130 'Idle %s' name builder: owner unevidenced; S215
82420F20 (904B) search-results end: nested virtual-dispatch loops + weak refs; deferred S215
82446AB0 vector<u64>::push_back template; 82445008/82445548 stat-table setter/id mapper (owner unevidenced); S215
82445968 vector<int>::push_back template; S215
82445AA8 std::map<XL_cPeerAddress>::operator[] template; S215
82446108/82446240/824468E8 deque/vector/map template instantiations; S215
82438410/824389E0: billboard-area time-fraction helpers; XL_cBillboard owner file not evidenced/not modelled (S215)
82438090: marketplace-counts poll state machine, frame-relative this garbled; owner XL_cBillboard unmodelled (S215)
82438250: random-distribution float math (log/sin/pow) on virtual-slot object, owner class not evidenced (S215)
82434358: cUpdate-derived singleton ctor (set sentinel, vtable 820ACBBC), only caller XL_SingletonInstance_82459340; owner class name not evidenced (S215)
82435620: iostream-style (stringstream) ctor, same family as 8241BDB8; no owner (S215)
8243A028: list-node release helper on singleton 82458DF8, 8 callers from unrelated modules; owner not evidenced (S215)
8243AB38: map-erase-expired-entries loop (15s timeout) with iterator-erase; owner not evidenced (S215)
8243B138: finds list entry by 0x24-byte key, sets state=2 and notifies listeners; this-class (list at +8) unmodelled, callers in XL_cSession (S215)
8243B280: sibling of 8243B138 (session-listener map notify, slot 0); same unmodelled class (S215)
824015A0 et al (0x8240xxxx-0x8245xxxx): vector/deque/map STL template instantiations (_Buy, insert, erase); no owner file, template-only (S215)
82460F98: CWNet log-dir cleanup (FindFirstFile + stringstream + wstring parsing, 708B); heavy stream/wstring inlines, defer (S215)
82461F78: gathers unique ids (cap 0x40) from global 82DE3E98 +0x78/+0x7C into 3 fixed arrays; only caller 824617A8 unnamed, owner not evidenced (S215)
82463160: 0x108-byte pooled-node reset (many field zero/1 writes), called only from PooledList_Push_8246E098; node class not evidenced (S215)
82463380: net-object base ctor (vtable 820AE120, 0xF8 bytes of flags), used by cNetSatchelCharge/cCWNetBaseManager; base class name not evidenced (S215)
82465098: net link state machine (states 1-7 at +0x28, HRESULT out-param), sret-style signature unclear; caller 82467370 [DNC] unnamed, owner not evidenced (S215)
82468B70: sets globals 82DE3EA4/82D98EF4/82DE3EA0 to one ptr; no callers/owner evidenced (S215)
82468490: NetComms debug page draw (SaveGameSpew formatting, state-name switch), this/args garbled by savegprlr_14; owner (cNetComms*) unmodelled, defer (S215)
8246A5C0: net sync/loading tick on global 82DE3EA8 (many unmodelled globals), caller 82325850 unnamed; owner not evidenced (S215)
82415AA0/82414948: rumble effect step/update called from ControlPads_Update_82412AC0; likely cTactileFeedBackManager but only address adjacency, layout of effect obj unmodelled (S215)
82414BC8: cTactileFeedBackManager load TactileEffects.tff (string+path evidenced) but needs cParser/cLexer tokenizer modelling + vector layout; heavy (S215)
82415C30/82415D68: map<string,T>::operator[] template instantiations (VK_XENON key map); STL, no owner (S215)
82412788/824127B8: bytes +0x58/+0x59 of entry ptr at [+8 + n*0x18 + 0xC]; holder class not evidenced as cGameControlManager (layout differs: its entries are 20B at +0x1EC) (S215)
82480208: generic pooled-buffer dtor (flags +0x18, free via 8294E7F0), callers cWheelGroup/PoolDeletingDtor; no owner (S215)
82481100: two-link (+0x30/+0x40, container-0x20) event fire via 82257E20, caller 82492118 HK_TIMER; owner unmodelled (S215)
82422C70: session-match scoring (virtual slot 7 + 82459798 enum compare, float weights 0.7/0.5/0.3/6/10, map find, u64tod); XL_cSessionSearch owner but ~100 lines of float ambiguity, deferred (S215)
82440940: cAchievementReadQueue completion (deque pop at +8..+0x14, 0x48 result obj ctor inline, sub_8243FE70 add, sub_82380BC0 free); owner evidenced but deque/result-set layout unmodelled, deferred (S215)
82445008/824456C0/82445968/82445AA8: no owner evidence (callers in XUI/leaderboard/unknown), S215
824460xx-82447D28 range: STL vector/map template instantiations (82446670 Memory.h vector reserve, 82447090/82447D28 map insert) with no owner file, S215
82448000-8244C000 range: std::map/vector template instantiations (82448158 = map<uint,T>::find), no owner file, S215
8244C000-82452000 range: STL deque/list/map template instantiations, no owner file, S215
82452000-82458000 range: STL template instantiations (Memory.h/map/set), no owner file, S215
8225C538-82262000 range: std::sort helpers (8225F128 sort3, 8225EA40) and AudioPlatform internals with unmodelled voice/wavebank structs; no per-function owner evidence beyond 8225C808 (3324 B, deferred), S215
82262000-82263138: tiny vtable getter thunks (82262308/18/28, 82262E10/20 etc) with no owner evidence (no vtable in src), S215
822852C8: cVirtualCamera tcam loader (cParser stack object + float tokens, 3x4x8 loop); owner evidenced but cParser/cLexer stack layout unmodelled, deferred (S215)
8228A248: cVirtualCamera cam-reset (VMX128 aligned vec copies, Mtx::RotateSet); owner evidenced but vector-register copy idiom not reproducible without intrinsics model, deferred (S215)
82320000-82326000: STL wstring array fill (82321DA8), lock-increment (82325EC8) no owner; Core.cpp/cMemoryManager.cpp/cCrowdPhysicsManager.cpp functions >1 KB with unmodelled globals, deferred (S215)
82391530: Supply Point name formatter (cLocalisedString + cString::Format); owner module (8239xxxx) not evidenced, S215
82390090-82392448: global-manager accessors (82390090 reads g_82DE27E4+0x4DC+400) with no owner file evidenced, S215
823C45D8: Massive ad client init (CMassiveClientCore params, local player gamertag); Massive module unmodelled, no owner file, S215
823D5660: ctor of HUD text-style object (vtbl 820A7EE4, 22 callers, wstring members +0x48/+0x90); class name not evidenced, S215
82404190/824042E8: HUD enforcer-rating timer init wrappers (speed/deadline config + callbacks 823F0640/823EF950); arg shape vs HUDTimerInit_824087F8 (7 args) unresolved and owner (HUD_cEnforcerRating vs HUD_cTimer) not evidenced, S215
82404E18: HUD_cConfig::GetFile-style map<wstring,cConfigValue*> find-or-insert with function-static default (DAT_835d3dbc); map node internals 82296D88/823FFFC0/82402C88/82406B30 unmodelled, S215
82413178: cGameControlManager pad-state refresh (1816 B, gotos, float sqrt/abs clamps, 20-byte button records); deferred (S215)
824123E0: ControlManager replay slot reader (cReplayParser_ReadInt into overlapping stack locals, byte-extract cStack_39, 0x18-byte slot loop); stack-overlap layout ambiguous, deferred (S215)
8241BDB8/8241BE48/8241BF68/8241BFE8: virtual-base (vbtable 820AD068/70) stream-like class ctors/dtors, class not evidenced, S215
82433A90-82433F78: script-host dtor (82433A90) and XL session-idle check (82433F78, caller XUI 82669378) with no owner evidence, S215
8243C080/8243F3E8: Live class dtor body (cUpdateManager::Remove + LiveReadQueue_Dtor, deleting dtor 8243F380 in DeletingDestructors.cpp) and 8243BF48 child; Live class name not evidenced, S215
82419098/82419FF8: virtual-base stream class methods (vbase offset via +0xC table), class not evidenced, S215
824253A8/82426100/82424FF8: shared XL property-block ctor (callers XL_cSessionSearch + XL_cSituation) and wstring copy wrapper; owner class file not evidenced, S215
82371090: free-list pool teardown (200 x 0x1B0 elements, pool class of DeletingDtor_82370D80) class not evidenced, S215
823761D0/82376740: container insert helpers (memmove_s) shared by cExplosionManager ctor and 821E94C0; template code, no owner, S215
823414C0: bounded push of 0x40-byte entry onto buffer at +0x70 (cap 0x1F3 entries); callers span 82338220/82338A68/82340C58/82341740 (several classes), owner not evidenced, S215
82347380: jump thunk to 8234BDC0 (vehicle glass smash, still todo; owner VehicleDamage class not evidenced), S215
82348540/82348B90: free-list pool return (globals 82BAF1C4-82BAF1D4, callers across cProp/vehicle) and vbase thunk; no single owner, S215
82350000-82353000 8-byte this-adjust thunks (823507F0.. -> DeletingDtor_8234B410 etc.): targets live in DeletingDestructors.cpp (migrate-only), classes not evidenced, S215
82353638/82353688/823536D8/82353728: function-static vtable-object getters (globals 835CBAB4..), owner not evidenced, S215
82516000-8251C000: cProp family (no src/shared/props/cProp.cpp; Spawn wrappers 82516250 etc. use DAT_82de267c GOM spawn), per-function owner not evidenced, S215
82640000-82648000 XUI map/supply-point/leaderboard screens: class files not evidenced for tiny helpers (82640FB8 Button show helper, 826439A8.. thunks); large ones need unmodelled XUI element types, S215
82593EA0: LogFiles .vtd writer (cFile::OpenForWrite + WriteUInt32), owner not evidenced, S215
82422C70: RESOLVED (XL_cSessionSearch_ScoreMatch_82422C70 written, S215)
- 82424098/824240A0: 8-byte constant-return slots, no owner evidence (S215)
- 82427910/82427BB8/82427F88/82426810/82427190: XL_cSessionSearch requery helpers, game-state globals (DAT_82de27e4/82de3f3c) unmodelled; deferred (S215)
- 82428EC0: vbase stream-class ctor (cStatistics op class), unmodelled; 82428C70-82429A00 same family (S215)
- 8242B600: stripped trace call (824487A8 with uninitialised stack args), no sane C form; 8242B320 unmodelled (S215)
- 82435620/82434xxx: vbase iostream-class ctor/dtors (XL_cUserData stream), unmodelled (S215)
- 82385540/82386898 (Memory.h): std::vector<0x1c elem>::insert instantiations, STL template (S215)
- 8238DD00/8238E4A8: GameManager (DAT_82de27e4) character-interface mode switch, owner class not evidenced (header-only string) (S215)
- 8236F4B8/8236F540 event-handler cluster (DAT_8307100c/831a4688 event ids), owner not evidenced (S215)
- 8236F698: pool alloc on global manager DAT_82de2640 (cap 200, entry 0x174), owner class not evidenced (S215)
- 8234D440: constraint-instance clone (8234B350 family, vtable 82096EF0), owner class not evidenced (S215)
- 8234DDC8..8234FD48 (S215 probe): vehicle-damage component helpers (8234Dxxx-8234Fxxx), owner classes not evidenced; 8234DDC8 caller 8251C5D0 in cProp range
- 8233AD70..8233FD90 crowd renderer (ObjectShader_NGD.fx range): D3D device global DAT_83058bb0 unmodelled, owner file for crowd render not mapped to functions (S215)
- 8230F600: cBaseActionIF item-use dispatcher with DAT_8306bc78 type id, deferred (S215)
- 82310458 (1064 B, AI_cBaseActionIF 82E52A.. throw/pickup: persistence-set offers, HUD posts, 823174B0 spawn): deferred, too large/unmodelled callees (S215)
- 82311B20 (cBaseActionIF-family ctor, vtable 8208BF88): vtable/class not modelled in raw-offset file (S215)
- 82314500 (deleting dtor, vtable 820E5958): class unevidenced (S215)
- 82315678 / 823152C8 (82E52AAF enter + FX): 822A5190/82257E20 call args pass through unset r5 (extra caller arg unknown); 82315700 itself fine (S215)
- 82316000-82318000 (action-message checksum/init family, 82316328..): owner file not evidenced (no cBaseActionIF member adjacency beyond 82315FF8); not started (S215)
- 8230A3E8 (396 B): VMX128 vector math + stack sActionMsg/vec locals; skipped (cBaseActionIF)
- 8230ACF0 (412 B): this arrives in r4 with an unknown r3 param passed through to 8230BE78; stack vec buffers; skipped
- 8230C2C8 (48 B): calls 823571F0 with unmodelled float consts 820722DC and 8 args; skipped
- 8230D490 (604 B): multi-slot equip with 82257E20/82357890 and goto-merged flow; deferred (cBaseActionIF)
- 8230CEB0 (316 B): inlined intrusive-list pop at owner+0x314, unclear float/double params to 82257E20; owner not fully modelled
- 8230DB88 (540 B): VMX128 vector math (drop-item position/normalize); needs intrinsics model
- 8230B780 (264 B): cHud::PostMessage call with stack message struct (auStack_20) not decoded; globals 82DE3F3C/82DE40A8 unmodelled
- 8230BE78 (384 B): builds stack msg local_20 for 822D68A8 (layout not decoded); tied to blocked 8230ACF0
- 8230BBF8 (476 B): stack vec buffers for virtual 0x494 and (this,bool,bool) arg order unclear; deferred
- 8230B318 (856 B): HUD PostMessage stack struct, globals 82DE3F3C/82DE40A8, 82257E20 float arg; deferred
- 82318000-82320000: CRT/STL (std::numpunct/locale, Memory.cpp) and unevidenced owners; 8231BC58 is std::numpunct facet init - needs STL module file, not cBaseActionIF
- 82324DC0 (684 B), 82324938 (260 B): Core/Rendering game-flow with many unmodelled globals; owner not evidenced
- 82334C98 (452 B, crowdCacheRTW.cpp): VMX128 + unmodelled crowd cache struct and 82340268 float args; 82335110/823358F8 owners unevidenced
- 822DCBB0 (156 B): +0x7C target slot list (12 entries at +0x1170), callers 822E3BC0/822E5050/822E53E8 unnamed; owner not evidenced
- 82248EC0/82249728: std::bitset<64> reference test/set (calls _Xlen 8224A340); no STL owner file
- 82249090/82249100/82248F98 etc: std::bitset<N>::reference ops; no STL module file exists to own them
- 8224F0B0 (96 B): sibling SetPair38 sits in migrate-only HandSmall33; curve-point container owner (audio profile) not evidenced
- 82257E20 (640 B): audio-event queue with large unmodelled static tables (82D57968 etc.) and float in f1; AudioCore owner not modelled
- 822151D8/82215278: identity matrix at +0x60 and +0xAD bit7 flag - different layout from cCharacterAnimSet (+0x60 is zero row there); owner is another cCharacterAni* class, not evidenced
- 824212A8 (148 B): sort comparator (this+0x58/+0x114 weights) called only from 8245Cxxx template sort; owner file not evidenced
- 82441410/824412B8: SaveGame load/reset of 0x9B-entry achievement table (+0x15D8..0x15F1); owner class (cAchievementSet?) not modelled/evidenced
- 82441F58 (508 B): achievement-progress evaluator, double/float tables DAT_82de3204/35f4 unmodelled; owner not modelled
- 82442700 (252 B, achievement-id->category switch), 82445008: owner not evidenced (caller 823F93A0 unnamed)
- 82503B28 (432 B): matrix fetch from linked body (+0x124-0x20), VMX copies; owner not evidenced
- 822032D0 (344 B): takes an entity (+0x34 class-check iface, virtual 0xC4, passenger list at +0xC30), only caller is cCheckPointMission compress; entity class not modelled so owner not proven
- 82201B20 (412 B): mission spawn slot picker (LCG random, VMX matrix copies, double loop); deferred, likely cMissionSpawn/cDistributionMission family
- 82203A20 (488 B): cDistributionMission spawn-entry ctor with inlined intrusive-list link/unlink and 82141C08 float+vec args; deferred
- 82204F88 (760 B, owner unproven; path-point accessor on mission entity), 82205DE8 (1952 B cRaceMission state machine: VMX128 + ~8 unmodelled subs 82206588/82207768/822057E8/822056B8), 822067F8 (2976 B): deferred, too heavy for raw-offset pass
- 82207490 (580 B cRaceMission-area): stack intrusive-list nodes + VMX128 vmulfp128, unmatchable in raw pass; deferred
- 82209780 (1012 B cRooftopRaceMission racer-add): inlined std::list node pool allocator (82bacf78, gap_823802D0/82380A78) + event-subscription node; needs pool model first
- 8220CDF0 (720 B RooftopRace checkpoint-icon spawn): VMX128 matrix scale/vmsum3 + spawn call, needs vector intrinsics; deferred
- 8220BAD8 (1048 B RooftopRace racer-finish): inline wstring temp locals + ~12 unmodelled subs (8258D0F0/82547B40/8243D650/82672DD8); deferred
- 8220D210 (1764 B, 0x4C10 mission-table init, regular 24x GetString/821FEDF8/SetHashEntry pattern): hash key arg (sp+0x50) is never written in the function and 821FEDF8 (record ctor) is unmodelled; key semantics unresolved
- 8220ECE8/8220EEC8/8220EDC0/8220F050.. (0x8220E000-82212000): cPoolBase/hash-bucket template instances (vtbl 8208418C pool, 256x20B buckets), no single owner class evidenced; template pool needs modelling first
- 82212878/82212A88/82212D48/82212FB0/82213138/82213220 (Lua member-function glue closures, ptr-to-member upvalue): script-binding template, owner class per instance unevidenced
- 82227D78/82227C60/82227F80/82228CB8 (0x82227C60 family): call cCharacterAnimation::Play/FindScale but owner class not evidenced (no strings/vtable); left todo.
- 82224DE8 (cCommonAnimProfile dtor body, ~40 sub-object vtable resets): needs the sub-object vtable symbols modelled; left todo.
- 822324E0 (3260 B jump-table switch, no direct callers): owning HandleRequest class not evidenced; left todo.
- 82258800 (VoiceSounds.apk loader): owner file not evidenced (string only); needs cString/std::string locals + unmodelled file API; left todo.
- 822562B0 (AudioCore impulse loader): cString/cFile/std::string locals + 5 unmodelled callees; left todo.
- 822731A8, 82284F58 (identity 3x4 init): no owner evidence; left todo.
- 822BAF90 (cCharacterMotion heading update): VMX128 rsqrt/dot3 sequence; left todo.
- 8231D9D8/8231CDB8/8231BC58/8231F308 (Memory.cpp hint): std::allocator/string template instantiations, no shared owner file; left todo.
- 82341620 (AmbientPedSpawnScript runner): caller class 82340C58 unmodelled, inlined list-node unlink; left todo.
- 82334C98 (crowdCacheRTW node insert): VMX128 vor/vaddfp with vector-register args; left todo.
- 82332600 (crowdConcat.ccf texture loader): 8+ unmodelled file/D3DX calls and inlined strcat loops; left todo.
- 822A4B18/822A4920 (water-splash SFX spawners): VMX128 matrix scaling + unknown owner class; left todo.
- 82299808 (eCharacterStateProfile Lua table builder): inlined Lua stack push/settable macros; left todo.
- 8245F520/8245F670 (replay HOSTING/CWNTMANSTATE parser family): owner class/file not evidenced; left todo.
- 8248D2D8 (HK_REPORT/WARNING/ASSERT/ERROR handler): Havok error-handler class, source file not evidenced; left todo.
- 823FB248 (+0x2D8 sign-in watcher, XL_cGamerTile.h inline new): this-class unknown (not cGamerTile); left todo.
- 0x82261A50-0x82263138 note: vtable 82085734 neighbours XAUDIO::CRouterEffect::GetInfo, so these are xaudio.lib code (linked as shipped), not game source.
- 824707B0/B8/C0/C8/D0, 824712F8/82471300 (cNetComm* dtor-adjust thunks beside cNetBase_DtorThunk_824707D8): thunk's class (primary of DeletingDtor_824647F8/82468A40) not mapped to a source file; left todo. work/vtref.py ADDR... lists vtables containing a function (neighbours named).
- 0x82600000+ todo list is dominated by XDK lib code (D3DX, XAUDIO, Xui, D3DXShader vcalls) linked as shipped; not decompiled from game source.
- 821A09C0..821A0A00 (16B vcall thunks slot 0x58 etc.): no vtable hit, callers in unmodelled AI classes (82190090, 82196910, 821958B8); owner unevidenced.
- 821F4D38..821F4E08 (16B thunks): referenced only from ExposeMethods_* Lua glue, no vtable; owner unevidenced.
- 821D6FF0/82188E40 (Memory.h/.cpp hints): std::vector<T>::reserve-style template instantiations; no game-source owner file.
- 82166368 (cTraversalCallback.cpp assert hint): class not modelled in src, vtable+0x14 call, VMX3 length, calls 823802D0/82380A78 stack-local helpers; needs cTraversalCallback type first.
- 821E8058 (' Toucher: ' RetDebugString override): appears in two vtables (8207C9B8 cAIEvent-family, 820F3420 other); owner class ambiguous, string-building helpers unmodelled.
- 82164A50 ('UsePOI' parse override): in 3+ vtables (8207B3BC/8207C7B4/8207C7EC) of a shared script-def base; base class not modelled, owner unevidenced.
- 821448E8 ('luafile %s%S' Debug Spawn exec): debug-spawn menu class unmodelled; no owner file evidence (strings only in table PTR_u_Debug_Spawn_82baab1c).
- 8242B600 (XL_cStatistics-area vtable 820FD4C0 slot): builds std container iterator range (+0xc list, +8 flag, +0x1c count) and tail-calls std helper 824487A8; std template, owner class of vtable unmodelled.
- 823B8810 (parses 'level<N>' from a lowercased path copy): free helper, sole caller 823BB630 in unmodelled asset-loader; owner file unevidenced.
- 82539268 ('RX2' resource lookup by vtbl+0x28 id over list 82DE4FA0): resource list is rwstudio cResourceManager-related but this RX2-specific lookup's owner file unevidenced (callers 8239F858, 82539308 asset loader).
- 824C47A8 ('BODY' effect trigger via vcall +0x1ec): shared by 3 vtables (820B687C/820B6FA4/820B76EC, vehicle family base); base class unmodelled, owner unevidenced.
- 823DF300/823DF3E8/823E1600 (box.png/boxglows.png/PercentageBox.png ctors, vtable 820A8098...): constructed from HUD_cPrompt/HUD_cObserver/others; box widget class name unevidenced (no file/Class:: string).
- 8245F998 ('CONNECTING' replay-state reader): same family as 8245F520/8245F670 (cReplay*, session-state replay); owner unevidenced.
- 82428EC0 (XL_cStatistics.cpp new 0x40): virtual-inheritance stream-like object construction (vbase table vtables 820ACAC8/820ACECC); needs vbase class model, deferred.
- 8241E8A0 (XL_cSessionInfo.cpp): std::map find-or-insert of session info (0xA8 node, MapFind/8244A740 helpers) with refptr handling; class XL_cSessionInfo unmodelled.
- 82404E18 (HUD_cConfig.cpp, config-by-name lookup w/ lazy default singleton): map<string,..> find/insert via 82296D88/823FFFC0/82402C88/82406B30 std helpers; HUD_cConfig map types unmodelled.
- 825684C8 (cSpeedTree.cpp, load SpeedTree.bnd + .stfb scan, _splitpath): needs cBundleReader file-iteration API (8271FAB0/8271F5F8/8271F850) and body-slot structs unmodelled.
- 82414BC8 (cTactileFeedBackManager.cpp TactileEffects.tff loader): parses effect records (0x150 B struct with embedded vectors @+0/+0x90, string @+0x120) through cParser + 824157E0 helper; effect record/vector types unmodelled.
- 82439DD8 (XL_cStorage.cpp save of AgentSkills.sav): cSaveStream + std::list node alloc + BuyFileNode + exception paths; heavy std glue, deferred.
824E91E8 (cObjectPathPhantom.cpp): no modelled class; intrusive-list relink + vcalls +0x50/+0x60, helpers 8213C980/824EA158 unmodelled
8225B5A0 (AudioPlatform.cpp): XWB loader, 3 inlined cMemoryBlock allocs + CreateFile/ReadFile + cFile::Open + std::string tidy; inlined temps not modelled
825CDD08 (cWater.cpp, 2036 B) / 825CF8F0 (2836 B): heavy VMX matrix/box transforms + inlined vector math; defer
823FC580 (HUD_cTimer.h ctor, 400-elem array of 0x480 B subobjects via 823FB7E0): owner class/cpp unevidenced (header only), defer
8238DD00 (cCharacterInterface.h hint): called from cJammerZone handlers 8238E4A8/8238E750; 'this' type (vcall +0x124, game-manager global 82DE27E4 team lists) unevidenced
823DB6C0 (HUD_cSkill.cpp UpdateImage): needs unmodelled 82407650 (10-arg timer init), 82382308 (format), 82282B00 (concat), 82405058 (GetInt) + inlined string temps; defer
82391530 (supply-point name lookup, VMX nearest-point search over 82BA9AD0 table): owner unevidenced (XUIFE_S_M_cIslandController callers); defer
821C0530 (XML/iostream parser, NumChildNodes): std::string/iostream temps; defer
823BBB10/823BBA10 (CrowdShader_DL.fx loaders): owner file unevidenced (only .fx path); defer
823C45D8 (Massive ad client init, 82A99D58 SDK): owner unevidenced, SDK glue; defer
822032D0 (cCheckPointMission.cpp helper on list element e, IsA checks): element class unmodelled; defer
82700000+ SpeedTreeRT/SpeedWind/SpeedTreeWrapper (IDV middleware, third-party static lib) and Xui: not game source; skipped
825CF8F0 (cWater HTilda0 spectrum build): 2836 B random Gaussian spectrum + bit-reversal + 128-pt FFT passes + half-float conversion; needs a dedicated session
8263C288/8263C578/8263CF08/8263CFF0 (map-screen island icon/label string pickers, callers 8263D308): owner class of caller unevidenced (not IslandController range)
8261D9D8 (Xui 'Text' child width query, caller 8261D948 unmodelled): owner unevidenced
82616FF0 (%gametype% string replace in XUIFE object, this adjusted -0x20 + std::wstring replace via 8245BA38): owner unevidenced; defer
82605D90 (env-block fade update, pEnvBlock->RetFadeState assert): callee helpers 82608270/82608368/823BE978 unmodelled, no owner cpp in src; defer
826524F0 (Mission Complete image cross-fade, XUIFE screen secondary-base this): owner unevidenced; defer
82261E68/82260598/822608A8/82261A68 etc (0x8225F000-0x82263000): XAUDIO XDK library effect factories (vtables 820F5348/820F5360 beside XAudioCreate*Effect); third-party, not game source
8227B350/8227C3F0 (cAudioVocalManager loader/trigger, 3768B/1792B): heavy, depends on unmodelled cFileASync/XWB loader 8225B5A0, 82742B28 file API, VMX distance; deferred
82281730/822817C0/82281160-82282468 (0x82281000-0x82283000): std::map<K,V> red-black tree iterator/insert/erase instantiations (node flag +0xDD): template instances, no owner file
822873D0 (cVirtualCamera target-follow update, 1040 B): heavy VMX plus unmodelled target-entity layout (+0x124/+0x1480/+0x15CC); needs the entity classes modelled first
8228A3D0 (cVirtualCamera mode dispatcher, 1108 B): 25-entry jump table (8228A4BC) plus ~15 unmodelled mode handlers and VMX tail; needs the table decoded
82289C18 (cVirtualCamera SetActive/observer relink, 1584 B): inline intrusive list-node (vtbl 8207B734 handle) relink x4, needs the handle type modelled
8228B698 (cVirtualCamera aim-error/angle calc, 1052 B): inline VMX normalise (vrsqrtefp Newton) plus tan/atan calls, semantics unclear
82286D80 (cVirtualCamera target-interp by mode, 944 B): jump table (82286DF8) + VMX lerp of target positions via entity vcall slot 3; needs table decode
8228C640 (cVirtualCamera ground-probe/raycast adjust, 876 B): raycast plus inline VMX normalise/project; semantics unclear
8228C9B0 (cVirtualCamera orbit offset calc, 424 B) / 8254C3F8 (angle-delta wrap helper fmod 2pi, 128 B): no evidenced owner for the angle helper (CRT fmod blank-named calls); logged
82290E40 (cVirtualCamera follow-cam mode handler, 464 B): depends on 8228D6B8 (1408 B, 11-arg heavy VMX) and entity vcalls +0x154/+0x20
- 8229AF78 (148 B): finds node in list head 82DE4448 (+0x144 next) whose +0xA4 == arg->+4, then under critical section 82D9D8F0+0x32C sets low nibble of node+0x90 to 4. Owner class not evidenced (callers 8229F188, Dtor_824B75B0, Dtor_824BDE98; same list as cTransformingCar TcOrphanKill).
- DeletingDtor_822C1390 / DeletingDtor_822B7D78 thunks (82317 2A0/2B0/2C0/2F0/2F8/310.. -0x18..-0x314): dtor bodies 822C1468 (vtable 8208CBE8) and 822B8B58 (vtable 8208ABE0) have no named owner class yet; 8229AF78 (record-class method shared with cDynamicBody::Term) and 8229F188 likewise unowned.
- 82316450 (244 B) + 8229D7C0 (16 B): pool-backed intrusive list "AddNew" for cCwCharacterStateProfile (ctor 8229D878) called on g_p82DE2584+0x3D00; list/pool template class not modelled, owner not evidenced.
- 822A3E90: see below (weak-ref list)
822BB838: cCharacter slot (820f6628) forwards vec4 to todo sub_822B3530(p+0x540,&v,r5-r8 passthrough,r9=0); arity unknown
823087C0/82309D30: Slot27 overrides (vtables 8208C05C/8208C0BC, cCwTransCharacterWrapper subclasses) bump a stat counter at (this+0x10)->+0x104+0x40; subclass names not evidenced
- 822A3E90: cCharacter-slot (vtbl 820f61d0) inlined intrusive weak-ref list + 10-entry vector at +0x1250 via 82316628; unmodeled container types; next: model cWeakRefList
- 822A7190: calls todo 822A6C00 (1420B, owner unevidenced) + 8213BD00; caller 822B4100 owner unevidenced
- 822AC9D8: cCharacterController leaf, red-zone vpermwi cross-product (aliased stack temps); next: scalar translation
- 822ACC08: cCharacterController leaf, red-zone aliased vmsum3fp/vrsqrtefp pair; next: scalar translation
822A8FA0 (3280B), 822A9E78 (6284B): physics-body builders, >12 unmodeled helpers (8294EAC8/8294EB50/82987B70/829D43D0...); deferred
822A38D0 (1472B, vtbl 820f61c8 cCharacter slot): damage/hit handler; deps without signatures/owners: cDynamicBody_InitFromSpawn_82488B30, 8234E1D0, 824EDF38, 825461A8, 822A3E90 (blocked), cAiPlayer::Shout needs this=822A31B8 result typed; virtual name unevidenced
822A41E0 (1244B, cCharacter damage scaling, jump table 822A4230): deps without signatures/owners: 8234E1D0, 82549100, 822B7570 result typing, per-weapon stat counters at 82DE3F3C+0xB20, trait ids 830A771C/830A33AC; virtual name unevidenced; skipped
822AF9C0 (352B, controller +0x1C0 weak-ref dispatcher): inlined weak-ref relink (vtbl 8207B734, unmodeled); callees now written (822AFB20, 822AFC20 blocked); deferred
822AFC20 (1256B): controller vehicle-impulse helper; calls 82317E18 (10-arg query/impulse builder with ~12 stack params, unmodeled) and uses 8206F394 table consts; deferred
822B0988 (208B, controller +0x294 body swap): calls 829D3550/3578/3560/3580 (unmodeled body accessors), 822A8BC8, 822A8FA0 (deferred); VMX v127 save; skipped
822B32E0 (592B, controller sweep-hit record fill): inlined chain scan (ChainHasObject-like) + 8213BD00 ref-id fetch + vspltw/stvewx lane-select VMX normalization whose lane routing is unclear; skipped
822B3840 (748B, controller overlap check with ignore list): stack small-vector container (vtbl 8208A7E0/82075170, free via 8294E7F0 with TLS heap r13) + weak-ref ignore-chain walk (+0xA0/+0xA4 lists) + 8213BD00 id fetch; container types unmodeled; deferred
822B5700 (132B): zero-init of a 0x5D-byte record (+0x30/+0x40 vec = 8306F480, +0x5C nibble = 7); owner class unevidenced (beyond controller range); skipped
822B6D08 (344B): clears the target character's +0x1410 weak link via the +0x118 link (inlined weak-ref relink, vtbl 8207B734/820E5958); owner class unevidenced; skipped
822B7210 (504B): character-owned item spawn (static cRandGen 835D88FC, GOM::Spawn, cActionManager_AddItem via +0x124 link); owner class unevidenced (character-side helper beyond controller range); skipped
822B76A8 (332B): normalized-direction cone test over the 82DE27F4 list calling 823CA538 (cos, 82D1FF20 counter); owner class unevidenced; VMX v127 save; skipped
822B0C28 (1068B, controller height/step solver): 825D44D0/829D3560/82ABE544 saverestore, 7+ unmodeled scalar consts, VMX-free but >600B; deferred
822B8628 (220B): string-compare then 0x91C-object refresh calling 822CEBC0/822CA5B8/822CAF48/822CB238/822CA0F0/822CB370; owner class unevidenced, std::string; skipped
- 822B02B0 (1548 B, cCharacterController range): deferred >600 B; analyze after small functions.
- 822B3D58 (932 B): this-class unevidenced (vtbl 0x154/0x270/0x274/0x27C, cVehicle trait check at +0x34), unmodeled 824E7470/824E76B0 + VMX clamp; deferred.
- 822B7E70 (~560 B): same unevidenced class as 822B7A50 (cDynamicBody base + controller at +0x500, AccumulateState); owner unknown, VMX/large.
- 822B02B0 (1548 B): read first 260 of 399 insns; needs 8213BD00 weak-ref/array lookup, trait 83098240 cast, TtcRayCast_CastSegment_82494600 arg model, stvewx lane stores; deferred as too large for research cap.
- 822C13F8 (108 B), 822C1468 (528 B): dtor bodies of the class whose deleting dtor is DeletingDtor_822C1390 (DeletingDestructors.cpp, migrate-only); class name unevidenced (cCwCharacterWrapper.cpp only holds the this-0x18 thunk). Not written.
- 822C5DA8 (136 B): free fn, clamp(dist(a,b)/K) lerp using consts 82D7AF50..58; owner unevidenced (neighbour cGlobalControlsProfile not proven). Not written.
- 822C8BC8 (104 B): range random (min u16 +0x374, max u16 +0x376, LCG 41C64E6D/3039 on global 82E508A4); this-class unevidenced. Not written.
- 822C8F20 (108 B): releases refcounted global 82DE2590 (refcnt u16 +6, deleting dtor vtbl[0]); owner/class unevidenced. Not written.
- 822B7E70 / 822BB180..822BBEB0: owner now evidenced = cCharacterMotion (cCharacterMotion.cpp); written one by one, remaining ones listed here as they fail.
- 822BBC30 (160 B): zero-inits a 0x40-byte struct (+0x20 splat 82071F54, +0x30 = (0,1,0,0)); this is a small value struct, not cCharacterMotion; owner unevidenced.
- 822BBE10 (160 B): deleting dtor of a container class with vtbl 8208A754 (2 arrays of 0x30-byte elems at +0x260/+0x26C); not cCharacterMotion; owner unevidenced. 822BBCD0 (320 B) and 822BBEB0 (604 B) not yet examined.
- 822BBCD0 (320 B): ctor of a class with vtbl 8208A7C0 (cos() init, 82E508C0 vec, two 82317AA0 member inits); not cCharacterMotion; owner unevidenced. 822BBEB0 (604 B) follows it, same unevidenced class likely.
- 822BBCD0..822BCE60 (822BBEB0, 822BC110, 822BC258, 822BCA60, 822BCBB8, 822BCDB0, 822BCE60): all the unevidenced 8208A7C0 class (822BC110 resets it: +0x210 dir vec normalised, +0x220/+0x230 vecs, 82E508C0 default); no vtable/ctor name hits in src. Not written.
- 822BE060 (deleting dtor, vtbls 8208A774/A798/A7AC, frees via 82D1AEE8 vtbl+0x14): unevidenced class near the 8208A7C0 group. Not written.
- 822D1458 (132 B): record-position getter (rec->+0x18 list -> +8 arr[0] -> +0x50 -> +0x40 vec; default g_Vec8306F480 w=1.0). Record class unevidenced.
- 822D0180 (248 B, VMX axis-abs/lvlx scale), 822D0278, 822D1250, 822D1378, 822D14E0: free/unknown-class geometry helpers; owner unevidenced, left todo.
- 822D03A0 (912 B), 822D0730 (1032 B), 822D0E20 (928 B): >600 B, caller 822CAF48 class unevidenced; deferred.
- 822D34B8..822D5EB0 (822D34B8, 3538, 36F0, 3828, 39C0, 3B50, 4178, 5C38, 5EB0): skeleton/pose matrix helpers (caller 822CECB8); owner class unevidenced, left todo.
- 8248C180/1D8/230/290 (64x64 uint64 mask at +0xD0, vtable 820B4AB8 slots 40-43): class behind the table not evidenced (vt_owned's cTransforming guess is doubtful for a mask matrix).
- 829785E0 (TtRayCstCached), 82962630 (DebugTable calcStatistics): owner class not named by any string/vtable yet.
- 82981298 (TtPendingOps), 82980AE0, 829BE628 (TtSimulate): timer strings only; owning class (hkWorld/hkSimulation variant) not evidenced.
- 82488158, 824880A8 (vtable 8209C090 slots 9/10), 82187930 (STL streambuf body), 823FC6B8: owner class not evidenced.
- 822E5270, 82390110 (vector<64B>::push_back), 821CDD80: single caller is in an owned file but `this` is an unmodelled type; owner not evidenced.
- 825ECB98, 825F7FD8, 825F83A8 (ParticleSystem node vtable slots): node classes unmodeled, only home is the invented-name ParticleNodeReaders.cpp (migrate-only); owner unevidenced, left todo.
- 8250CDA8 (debug "Summoner" listing, table 820BC384): owner class unevidenced.
- 824CDCB8 (instance-slot matrix from two points; table 820B7090/820B7838 walk-back): owner class unevidenced.
- 8218FD80 (move-agent slot 7 override, table 8207DAA0): agent class unevidenced.
- 8257C8A0 (table 820CA7F8, ctor 8257A4F8 1844 B todo; slot 17 cGangInfo::SetRecruitment): table class unconfirmed.
- 0x82466220 (message serializer: writer class of 'this' unknown; callers only in cCWNetServerManager), 0x829EC198/0x829EC088 (Havok-style constraint ctor near cWheelGroup, owner not evidenced)
