# HANDOFF (2026-12-18)
Status: build green, 14345 match / 2736 diff, 13025 matched rows, 0 LNK. All work uncommitted (commit only when told to stop; `trail check` first).
Done: net session/cSyncManager records, cNavigationManager::LoadGraphFile, crowd physics (crowd/physics/cCrowdPhysicsManager.cpp, crowd/crowdThreatRTW.cpp), vehicle damage (damage/cVehicleDamageManager.cpp, cHingedComponent.cpp), cEquipmentInventory members (equipment/Inventory/cCharacterInventory.cpp), cGrenade/cSmokeGrenade/cWeapon small `Unknown<ADDR>` members (equipment/Weapon/*.cpp, PROVISIONAL).
Next family: remaining small cWeapon-range todos 82366000..82369A80 (823674F8, 823676E8, 823678A0, 823679F8, 82368218, 82368330, 82368B20). Recipe: fn.py ADDR -> dis.py (arg regs) -> add member in cWeapon.cpp -> compile_one.py -> work/reg.py ADDR=Name -> runbuild.py --all --update > work/build_out.txt.
Deferred (docs/BLOCKED.md): vtable ctors/dtors, VMX functions, sync-hash accumulators (+0x38 double/+0x4A short, owners unproven), DAT_82de2644 slot-dispatch family (8235DD30, 82363BF0, 823684E8), 8237DAB8-return functions (82369578, 823691A0), vehicle-damage component base handlers.
Watch out: one arity/return type per sub_ADDR extern (MSVC mangles return types); one dump per Bash call (hook).
Update: 82368B20 (cWeapon ctor) + ScriptGlue_8236B610/8236B558 done. Build 14346 match / 13026 matched rows / 0 LNK. Probed 8236B000-82390000 smalls: nearly all deferred (VMX, inline STL, unmodeled owners; see BLOCKED.md). Next: mid-size (200-600 B) todos in modeled classes (cExplosionManager 82373DD8 range, cGameManager 8238xxxx).
Update 2: game-mode InitGameTimer overrides done (cDeathMatch 8238BD80, cSphereGame 8238D220, cDemoGame 8238C1C8, cJammerGame 8238DA90, cRollIt 8238E9F0; provisional *Timer subclasses in each header). Build 14346 match / 0 LNK. Deferred: 8238BF88 (cDeathMatchTimer Virtual_04 override). Next: remaining 8238xxxx todos (8238CB78 iMsgPlayerDied handler, 8238D338, 8238DE98, 8238DF88, 8238EB08 Slammer props).
Update 3: remaining small 8238xxxx todos probed (8238D338, 8238DE98/DF88, 8238EB08, 82383AF0, 82385168): all blocked (see BLOCKED.md). Next: scan 82390000+ and 8230xxxx-8237xxxx mid-size todos in modeled classes via tools/todo.py.
Update 4: cGameBasePrototype ctor 82397BB0 done (cGameBase.cpp). Build still green 14346 match / 0 LNK. 82391530 VMX deferred.
Update 5: 823C3620 cCWSystemLink::Create (new src/shared/networkcarwars/, PROVISIONAL). 823A04xx damage-morph helpers blocked. Next: 823C36E0 cCWLive, 823C68B8 cGangEnforcerManager.
Update 6: cCWLive::Create 823C36E0 done. Build 14346 match / 13026 matched / 0 LNK. 823C6FD0/823C7158 (cQList ctors with pool) deferred. Next: scan 823D0000-82400000 mid-size todos (tools/todo.py).
Update 7: probed 823D0000-82400000 (HUD): all blocked on unmodeled HUD config map/image classes (BLOCKED.md). Suggest: model HUD_cConfig map + HUD image struct first, or move to 8240xxxx+/other families.
Update 8: done 82410A98 (cGameControlManager_Create), 82412078 (ResetDeviceSlots); build green (14347 match, 0 LNK). tools/tsearch.py now has `skeleton <file>`. Blocked (BLOCKED.md): cGameControlManager slot objects, 8242xxxx XL session dtors, 8245xxxx XL inline list/wstring. Next: model cGameControlManager device slot class (0x18 stride) or the XL list node/wstring helper; remaining todos are mostly gated on unmodeled owner classes.
Update 9: probed 8248xxxx, 8250xxxx: blocked (BLOCKED.md). Best next unlock: model cPlayer (secondary base at +0xAB8, virtuals 0xC4/0xE4/0x4C4) -> ~20 debug console handlers at 82507A48-8250A998.
Update 10: 11 player debug console handlers functional (82507368 pos, 82507A48-825084B0 skill up/down) in cDebugConsoleCommands6.cpp using raw vtable helpers (PlayerLinkObject, owner=pChannel-0xAB8, link +0x124). Template for 825085D8/825086C0 (all skills +/-), 8250A440-8250A998 (delete/kill/tyre). Build green 14347 match.
Update 11: +ConsoleCmd_allskillsup/down, deletetarget, killtarget (PlayerTarget helper in cDebugConsoleCommands6.cpp). Build green 14347 match. Next: other 8250xxxx handlers (825096D0, 8250F798 population boss, 825113B8 cPopulationManager, 82516690 cVehicleSlotManager) using same raw-vtable helpers.
Update 12: +825113B8 cPopulationManager_ResolveSlotObject. Blocked: 8250F798, 82516690 (BLOCKED.md). Build green 14347 match.
Update 13: +ConsoleCmd_makeexplosive (825284B8). Green 14347 match. Next: 8252B3B0 cTrafficLight, 8251A0D0 _PROPLIGHT, 825171E0/82518F10 cProp, then 8253xxxx+.
Update 14: +8252B3B0 cTrafficLight_FindLight. Green 14347 match, 2765 diff. Next: 8251A0D0 _PROPLIGHT_%d, 825171E0/82518F10 cProp, 8253xxxx+.
Update 15: +82518F10 cProp::SetMotionType (motion table 82BA8440 PROVISIONAL, raw image words; count unknown). Green 14347 match, 2766 diff.
Update 16: +cReplayBinIn.cpp (Peek 82536AB0, Read 82536B40). Green 14347 match, 2768 diff. Next: 82536EF0 (client mismatch assert), 825370E0 cReplayBinOut, 82536D60/82536C18 helpers.
Update 17: +cReplayBinInReader::SkipMarker/ReadForClient (82536DE8/82536EF0) both MATCH (14349 match, 13029 matched rows). Next: cReplayBinOut 825370E0.
Update 18: +cReplayBinOut::Write (825370E0, new cReplayBinOut.cpp). Green 14349 match.
Update 19: +cReplayParser_SkipToChangeClient (82537CE0, new cReplayParser.cpp, raw layout). Green 14349 match.
Update 20: +cSkillPickupManager_ResizeEntry (825478C0, new cSkillPickupManager.cpp); 8253A808 blocked (BLOCKED.md).
Update 21: +cSkillPickupManager::cSkillPickupManager (82547610, provisional layout, vtable 820C7770 not pinned). Green 14349 match. Next: 82547768, 825479A8 (same file).
Update 22: +cSkillPickupManager::ResetEntries (82548A20). Blocked: 82547768 dtor, 825479A8 (VMX), 82548C28, 8253A808.
Update 23: +bastream.cpp: RwStreamReadChunkHeader (8254A410), RwStreamReadInt16 (8254A688), RwStreamReadChunkHeaderInfo (8254A778, MATCH). Next: 8254AC48, 8254B038, 8254AAF8 RwStreamRead in bastream.cpp.
Update 24: +TxtResource_ReadBuffer (8254C478, new rwstudio/txtresource.cpp); bastream.cpp ReadChunkHeaderInfo MATCH. Green 14351 match. Many 8250xxxx-8255xxxx todos blocked (see BLOCKED.md).
Update 25: +XUIFE_SingletonInstance_8250E018 (XUIFE_SingletonInstances3.cpp), ScriptGlue_8250E6B0. Green 14351 match.
Update 26: +ScriptGlue_8250E190/E278/E320/E420 (provisional glue shapes). Green 14352 match. Next: more 8250E7B0+ / 8250D9A0 / 8250C908.
Update 27: +ST_cInterface_Create (8256F128, new subtitle/ST_cInterface.cpp). Green 14352 match. Several 82300xxx/8250D9A0/8250EE50 logged BLOCKED. Next: 8256xxxx small fns (8256A590.., 8256B420..).
Update 28: +ConsoleCmd_8257AE38/AF00/AFC8/B090 (subtarget select cmds, cDebugConsoleCommands6.cpp). Green 14352 match. Next: cParticleEffectNode.h fns 825F6270+ (modeled? check), 8259FC00.
Update 29: +12 ParticleNodeRead_825F6270..7910 (nodes/ParticleNodeReaders.cpp, stream-reader node factories). Green 14352 match. Left: 825F7280/7618/7A38 (other shapes). Next: 825F8xxx+ small fns, 8259FC00.
Update 30: +825F8060, 825F7618, 825F7C30 particle node factories. Green 14352.
Update 31: +825F7A38, 825F7AC0 (VFX node factory/in-place ctor). Next: 825F7BC8, 7CC0, 7D38, 7E70, 8168 (check shapes).
Update 32: +825F7BC8 fixup, 825F7CC0 ctor. Deferred 825F7D38 (float calc), 825F7E70.
Update 33: +825F8168, 825F82E8 fixups. Next: 825F8DB0, 825F99A8, 825FD510+.
Update 34: +82264830 (audio event enum Expose, MATCH). Blocked: 825F8DB0/99A8/FD510, 8241C1F8/C2A8, 8243F5C0. Next: 82295598, 822B6B30, 822DEF40, cBaseActionIF fns.
Update 35: +821324A8 cActivityManager creator (ActivityManagerMissing; retail returns ms_pActivityManager, header says void). Blocked: 82295598, 822DEF40. Next: 82187158 cAIFileIO, 821C07E0.. (821Cxxxx small).
Update 36: +cAIFileIO::Read (82187158, MATCH). Green 14360. Next: 821C07E0, 821C70A8, 821C9888 (821Cxxxx small), 821E5840, 821FE830.
Update 37: scanned 82100000-82700000 for hinted small todos; most blocked (see BLOCKED.md). Next: 826xxxxx XUI small fns (82624198 cRadioGroup, 8268EB28 cOverlay.h), 8265DE50.
Update 38: +cGameOptionsStore::SetConnection (8265DE50, MATCH; new Screen/MM/XUIFE_S_MM_cGameOptionsStore.cpp). Green 14361.
Update 39: +cGameOptionsStore::Reset (8265DD20), SetUnknownF4 (8265DF20, MATCH). Green 14363. Next: 8265E038, 8265E130, 8265DD.. neighbors of cGameOptionsStore.
Update 40: +cGameOptionsStore::SetPreference88C/894 (8265E038/E130, MATCH). Green 14365. Next: more 8265xxxx/8266xxxx accessors of same style (82655F70.., 8265BD40).
Update 41: +cUniqueStuntManager_Create (824ED380), cPickupManager_Create (824EEE80), both MATCH. Green 14367. Next: 82488BF8 cTrajectory, other singleton Create fns in 824xxxxx.
Update 42: +ParticleNodeFactoryCreate_825F7280 (MATCH). Green 14368. Tip: for new-or-null factories write if(p){...return p;} return 0;. Next: 8268EB28/8268F888 (XUIFE_S_cOverlay.h), 82624198.
Update 43: +XUIFE_S_Overlay_Create_8268EB28/F888 (MATCH, new XUIFE_S_cOverlay.cpp). Green 14370. Next: 82624198 cRadioGroup, other 'new+ctor' wrappers in 826xxxxx.
Update 44: +cOctree::AddItem (82136608, MATCH, new WorldMap/cOctree.cpp). Next: 82136A48 (cOctree sibling), then 8225B4F0, 821E5840.
Update 45: +cOctree::AddNode (82136A48, MATCH). Green 14371.
Update 46: +cRagdollManager::Create/Init (822D0B38/0CC8, functional, DIFF: init loop unrolling/ctr). Green 14371. Next: Memory.cpp/XUIFE_U_cSingleton.h Create wrappers (82282C38, 8232EAB8, 8232EE68).
Update 47: +XUIFE_SingletonInstance_82282C38/8232EAB8 (functional, near-miss: guard bit/branch layout). Next: 8232EE68 (XL_U_cSingleton.h), Memory.cpp wrappers 8231BC58/CDB8/D9D8.
Update 48: +XL_SingletonInstance_8232EE68 (functional). Next: Memory.cpp wrappers 8231BC58/CDB8/D9D8.
Update 49: +XL_SingletonInstance_82457E00/82458CB8/82459848 (functional). Next: 82459AD0, 82459BD8, 82458CB8 siblings.
Update 50: +XL_SingletonInstance_82459AD0/82459BD8 (functional, near-miss guard layout). Next: 8244D9E0 (XL_cStatistics.h), 8243B6D0/B900 (XL_U_cStream), 8245FB70.
Update 51: +RTWUberShader_CompileVariants_82556B10 (functional, new vfx/Shader/RTWUberShader.cpp; holder{pair*,...} passed to 82555490/82554F80). Family 82556C90..825588D0 next (psMain*/vsMain* loops).
Update 52: +RTWUberShader_CompileVariants_82556C90 (functional; define-list {name,value}.. terminator model, slots base 830BCB10+0x28). Next 82557060..
Update 53: +RTWUberShader_CompileVariants_ 82557060/7550/7950/7A48/7B40/7238 via UBER_*_LOOP macros (functional, near-miss ~+4B). Remaining family: 82557340,7448,7648,7750,7848,7D18,88D0,... (get defs/slots from 'dis.py ADDR 52 | grep "; 8"').
Update 54: +RTWUberShader_CompileVariants_ 82557340/7448/7648/7848/7D18 (functional). Remaining: 82557750 (vsWindowInteriorNormalDepth), 825588D0, 8255xxxx others.
Update 55: +RTWUberShader_CompileVariants_82557750/825588D0 (functional). Uber family done except 82558230 (592B, defer). Green 14371.
Update 56: +cTSMShader::CreateSkinned (825BF430, functional 224/228). Next: siblings 825BF7A0, 825BDDB8, 825BE030, 825BE2E0.. (cTSMShader::Create*, already declared in cTSMShadows.cpp).
Update 57: +cTSMShader::CreateSkinnedFourMaps (825BF7A0), CreateReceive (825BDDB8). Build green (14371 match). Next: 825BE030, 825BE2E0, 825BE488, 825BE600, 825BE778 (same file).
Update 58: +cTSMShader CreateReceiveFourMaps/FarClip/Reversed/Falloff/TwoMaps (825BE030/E2E0/E488/E600/E778). Build green. Next: unnamed skinned variants 825BF1E0, 825BF518, then cTSMShadows::CreateShaders (825CB6F0).
Update 59: +17 XUIFE_SingletonInstance_826x vtable-only (macro XUIFE_VTABLE_ONLY_SINGLETON in XUIFE_SingletonInstances3.cpp; ~156/160 near-miss). Build green. Next: XUIFE_U_cSingleton.h ones with extra fields (8268CF30, 8268D7D0, 8268E098, 8268E3F0, 82690BC8, 82692378, 82693518, 82693700, 826937C0); batch summary via work/xsing.py <addrs>. 825BF1E0/F518 blocked.
Update 60: +9 XUIFE singletons with field init (macro XUIFE_SINGLETON_BODY). Build green (14371 match). Next: more XUIFE_U_cSingleton.h / XUIFE_U_cObserverSet.h todo (8268EE30, 8268FCE0, 82690470, 82690AF0..); use todo.py 0x82680000 0x82800000 + work/xsing.py.
Update 61: +VFX::LoadDropShadowTexture (8259FC00, new vfx/cAfterlight.cpp), RTWUberShader_LoadStreetGlow (82555268). Build green. Sibling 825B51F0 (SunFlare0, owner skybox/globallight file unknown) todo.
Update 62: +VFX::LoadSunFlareTexture (825B51F0, cSkybox.cpp), ConsoleCmd_cmfilter (825DCB68, cCubeMapManager.cpp). Build green. Next: look at 825AF188 (InteriorLightZone.dat), 82584148 (VoA), 8259A260 (Playback.ini), 8258D988 cTriggerManager.
Update 63: +VFX::LoadInteriorLightZones (825AF188, new vfx/cInteriorZone.cpp), cVehicleTrainer::ReloadIni (8259A260). Build green. 82584148 blocked. Next: 8258D988 cTriggerManager, 8257F450 cTargeting, 82506860 cGameMessage.
Update 64: +cTargeting_RegisterMessages (8257F450, new targeting/cTargeting.cpp; tools/pestr.py 0xADDR reads a string). 82506860 blocked (msg send). Next: 8258D988 cTriggerManager, 8253C640, 8253EE50 FileListThread.
Update 65: +cTriggerManager_Init (8258D988; console cmd registration via static Cmd::cConsoleCommand g_cmd*.Add). Build green. Next: 8253C640, 8253EE50 FileListThread, 82549EB0 cQList, 8259A260 siblings.
Update 66 (wrap-up): committed. Counts: matched 13099, functional 2878, todo 12482. Build green (14371 match). Next: 8253EE50 FileListThread (cThreadManager::CreateThread in fundamental/cThread.cpp:162; owner file unknown), 8253C640, 82549EB0 cQList.
