# HANDOFF (S206 wrap-up)
Status: last full build work/build_final.txt (15937 match / 5794 diff) predates the S206 edits; functions.csv 14678 matched / 6112 functional / 19710 todo.
Recipe: python work/nbr2.py LO HI (bare hex) -> tools/dis.py -> write in owner file -> compile_one.py -> work/reg.py ADDR=Name -> ONE runbuild.py --all --update > work/build_X.txt.
Done S206: RetClass/IsA pairs (work/add_ria.py file Class RetClassAddr IsAAddr [global]) for cGlobalLight(Manager), cGlassWall, cWeapon, cHUDDebugMessage, cAmbientVFXSpawner, cProjectedDecal, XUIFE entities, cGangManager; cCharacterEntityIF::Unknown82155600, cLOD4Environment::Unknown826036A0, cAIFileIO dtor body; subagent B weapon/gang/equipment/vehicle functions.
Next family: remaining RetClass/IsA pairs in work/pairs_ria.txt / pairs_ria2.txt (821F3368, 82317D38, 82581D98, 8258C018, 82B0C460 unexamined); 82148FB8 (cTeam RetScriptTypeRegistration?) unverified; then RetName funcs (work/scan_retname.py, interrupted).
Not yet built/verified for MATCH: S206 functions (run one runbuild.py --all --update first). Subagent D was stopped mid-run: check git diff for its edits in 0x82140000-0x82300000 / 0x82500000-0x82600000 compile before trusting.
Skip: VMX/float, thunks, lazy statics, static-init pools, Xui/std/D3D library code (docs/BLOCKED.md). Migrate-only files get no new functions (docs/MIGRATE_ONLY.txt).
