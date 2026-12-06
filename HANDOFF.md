# Handoff (2026-12-05, session 92 in progress): build green, 5268 matched
- S92: AI::Dist/RetGameTime*; 13 3-int functor factories MATCH (FunctorFactories.cpp); 4 named-self factories 2 words differ. 821655E8 sScriptMethod exposure functional 148/160.
- S92b: GOM::FindPrototype 823925C0 (no pdata, cGameObjectManager.cpp); AI::SpawnPrototype 82141808, AI::Spawn 82141A60, AI::SpawnWithMatrix 82141B40 functional (AIUtil.cpp; reg alloc differs). cSpawner +0x18 float, +0x1D bool added. Legacy Linear_82141B40 removed.
- S92c: ai/cInfo.h (+cInfo::RetInfoByName 8215AD88 224/228 words, RetMatrix 8215AC68 quat->Mtx), AI::SpawnAtNamedLocation 82141B98: all functional.
- Blockers (docs/BLOCKED.md): base vtable 8207CAEC = named-callback registrar (unnamed); SpawnNPC family needs cAiPlayer model (82159F78 sets +0xA94 mission, +0xA90) + cInfo 8215AD88/8215AC68.
- Uncommitted, not ours: `tools/xdk_fake_vs2005.ps1`, `.claude/CLAUDE.md`, `docs/REFERENCE.md`, `.trail/learnings` deletions, deleted `tools/{ourasm,callpairs,keysim,gen_classaccessors}.py`, `tools/scratch_gen/`. Do not stage.
- Next: cAiPlayer model (82159F78) -> SpawnNPC family 82141C08..82141EA8; cInfo 8215A4F0 MakeNew/ctor.
