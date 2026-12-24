# HANDOFF (S205 wrap-up)
Status: full build done (work/build_final.txt: 15937 match / 5794 diff); functions.csv 14678 matched / 6076 functional / 19746 todo.
Recipe: python work/nbr2.py LO HI (bare hex) -> tools/dis.py -> write in owner file -> compile_one.py -> work/reg.py ADDR=Name -> ONE runbuild.py --all --update > work/build_X.txt.
Done S203-S205: MatchId-after-HandleAttributes profile virtuals, tail-call vslot forwarders (cVehicle/cWeapon/cSpinningProp/cTeamManager), 49 agent RetName free functions (new per-agent files in src/shared/ai/agents/), XUIFE entity RetClass/RetName.
Next family: other small string-returning RetName funcs (work/scan_retname.py -> cand_retname2.txt for sizes 8/16/20/24, scan was interrupted), cCharacter 82297xxx-822BBxxx accessors, cCharacterEntityIF 82150xxx/8213Fxxx neighbours.
Scan helpers: work/scan_mid2.py, work/unreg_scan.py. Skip: VMX/float, thunks, lazy statics, static-init pools (see docs/BLOCKED.md).
Unowned/migrate-only files must not receive new functions (docs/MIGRATE_ONLY.txt).
