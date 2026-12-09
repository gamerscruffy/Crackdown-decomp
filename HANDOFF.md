# HANDOFF (S132)
- Build green: 5588 MATCH (`work/build_s132.log`). New: 77 ClassFactoryMakers MakeNew stubs (early `return f(); return 0;` form), cLODClump::TermLOD (begin() from g_pTestRenderer directly) / ProcessQueries (dummy[16]), cMorphBufferManager::UpdateCachedMemoryFlag (swap if/else), cCrowdSkinResourceHandler::UnLoad (__forceinline free helper shares the cMemoryBlock stack slot).
- Fast diff without relinking: `python -I tools/pediff.py build/cd.pe --fn <Name> --diff` (left=ours); full list: `pediff.py build/cd.pe --all > work/pd_all.txt`.
- Open near-misses: cDeleteGameObject 82391FE0 (try local factory ptr), cGameManager::Init 82388B80 (store order), cTeam::RetHighestPriorityEnemyInfo, cTeamManager::CreateTeam, cClump::ShutdownGraphics, SpawnNPCWithScript 82141DE8 (Vec3 by-value copy +0x10 frame), cMission 82201230/822018A8/82201908.
- Ruled out: ThreadEntry (TLS slot 4 vs 0x20), OutputString (sthx rA/rB swap), InitString (retail reuses ctor return), AddDangerousObject (vtable addr), CheckResourcesFor (this is cStreamingResourceClient subobject), GetTexture (r9 across call).
- Unfixed families (placeholder files, migrate-only): cPlainVirtual_* scalar deleting dtors (15), cExposedEnum_*::Expose (5).
- Blocked as before: PartNames statics, cActionManager, HUD_cConfig getters.
