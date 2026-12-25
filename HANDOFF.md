# HANDOFF (S208 wrap-up)
Status: work/build_X.txt green = 16318 match / 6186 diff; functions.csv 15067 matched / 6474 functional / 18959 todo.
Done S208: batches 42-64 (accessors, dtors, agent virtuals, console handlers, gap-row classes, new XUIFE_* owner files); core migrate-only files reverted to HEAD.
Recipes (work/): conreg, extscan*, externaudit, vtv*, ctorscan/vt4/vtfind, gap_scan (gaps.txt); XUIFE: ctor-bounded address blocks + assert-path strings. Then compile_one.py -> reg.py ADDR=Name -> ONE runbuild.py --all --update.
Open: 8258C018 and 8254C1B8 were matched, now functional (re-match); 824637D8 signature differs between cNetPlayerSession.cpp and cNetProp.cpp; sub_824F2E38 arity (FillBossInfo vs cBossInfo::IsDead); g_f82BAA498 undefined (widescreen).
Open: XUIFE_S_WC_cWarChest owner evidence weak; cTargetDebugManager modelled as 4 B. Batch 65 (remaining XUIFE blocks) was stopped unfinished.
Next family: remaining XUIFE blocks (cScreenList, cPause, CharacterProfile, Map, IslandSet), then small owner-evidenced functions via tools/todo.py.
Migrate-only files get no new functions (docs/MIGRATE_ONLY.txt).
