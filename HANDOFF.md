# HANDOFF (S211 wrap-up)
Status: work/build_s211.txt green = 17448 match / 7178 diff; functions.csv 16225 matched / 7702 functional / 16573 todo.
Done S211: ~900 functional: ~270 this-adjusting thunks (work/_thk.py,_gen*.py,_apply.py), Lua names (77) + 27 name-only fills (work/nm.py), XUI class Register/Unregister/ObjectProc (XuiClassRegister.cpp), HUD element, kynapse class keys, sig audit (work/sigaudit.py; 213 hard conflicts, mostly parser noise/folds).
Recipe: work/nbr2.py LO HI -> compile_one.py -> reg.py ADDR=Name (bare UPPERCASE hex, no CR) -> ONE runbuild --all --update.
Open: Havok agent stopped mid-pass (src/havok non-hkbase; check it builds); 6 Lua-call thunks keep int decls (sub_823508F8 etc.); sub_82257E20/825AFEE8 arity; 823FAC28 extra li; AI_cStateMachine2_* in character/cBaseActionIF.cpp (no owner file).
Open: stray root files `-h` and `0x82084EC0` need user OK to delete; provisional owners hkColor.cpp/hkStringPtr.cpp, kynapse GetClassKey category placement.
Next family: Havok remaining todo (vtable owners), BLOCKED.md leftovers; game windows largely exhausted.
Migrate-only files get no new functions (docs/MIGRATE_ONLY.txt).
