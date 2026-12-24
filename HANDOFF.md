# HANDOFF (S202 wrap-up)
Status: build links (work/build_wrap.txt: 14728 match / 5357 diff); functions.csv 13460 matched / 5463 functional / 21577 todo (12,041 leaf functions added from Jeff, see docs/REFERENCE.md). Link of new externs (g_Unknown82C430D8, g_fOne_820722DC, Vtbl_8209Bxxx, g_CFleeAgentVtbl etc.) unverified by name.
Recipe: python work/nbr2.py LO HI (bare hex) -> tools/fn.py -> dis.py -> write in owner file -> compile_one.py -> work/reg.py ADDR=Name -> runbuild.py --all --update > work/build_X.txt.
Done S202: cScriptManager ctor/OpenLua/Init, cTimeOfDay ctor, cSkillSet cluster, cEnemyInfo, Kynapse Follow/Flee, cMoveAgent Sub4/Sub5 Update, cRigidBodyProfile, XL_cFriend ban list, cCWFirearm spawn ctor.
Next family: 82139178 (cLongDistancePropManager), 82130318 (Activity); then 82100000-82200000 and 82380000-82480000 nbr2 scans (82700000-82A00000 is mostly middleware).
Skip (owner unevidenced, see BLOCKED.md): 8214C380, 82148040, 825431D8, 82543E70, 82544180, 82544468, 8231AF68.
Unowned/migrate-only files must not receive new functions (docs/MIGRATE_ONLY.txt).
