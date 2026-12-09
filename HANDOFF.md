# HANDOFF (S128)
- Build green: 5493 MATCH in `work/build_s128b.log` (+1, no regressions); tracker 5502 matched, 2747 functional.
- cManagerBase: real `~cManagerBase` (8239A328 MATCH; deleting dtor 8239A2C0 now compiler-generated via objdiff_map, stand-in removed). New functional: Virtual_34 8239A930 (spawn check: spawnable class, world bounds, resources) and Virtual_38 8239AA98 (spawn finish).
- Virtual_38 near miss is caused by our short `cNonGameBase::SetOwner` (132 vs 400 bytes, gets inlined): write SetOwner 82399B58 fully to fix both.
- Moved placeholders to headers: sGameManagerPlaceholder + `g_pHelicamBlocker` (82DE3EA8, void*) in cNonGameBase.h, `g_RetFailed82C3E5C0` in result.h, `g_bUnknown82DE2684` in cManagerBase.h, sWorldBoundsPlaceholder (82DE3EEC) in cManagerBase.h; `Mtx::GetPos()` added (Burn name).
- Blocked: Spawn 8239A748 (unmodelled cActivityManager calls, see BLOCKED.md); 8239A070 has no name evidence. cGameBase 823962F0 is ready to write: Burn `cGameBasePrototype::m_apLODResources[4]` at +0x70, CResource vslot 0x28 result -> `m_pClump->RefreshGraphics(apMeshes)`, returns true (watch the `clrrwi r3,r11,0` before each vcall).
- WATCH OUT: `python -I tools/build.py` still broken; use `python work/runbuild.py`. CD2 trail index has no graph (don't `trail grep` from cd2_decomp: it starts a build); plain `grep -rln` in its src/include works.
- Next todo: SetOwner, 823962F0, then XUIFE_G_cGameWorld.cpp (82612000-82614800) per S127 notes.
