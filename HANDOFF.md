# HANDOFF (S207 wrap-up)
Status: work/build_s207b.txt = 15976 match / 5813 diff; functions.csv 14717 matched / 6095 functional / 19688 todo.
Recipe: python work/nbr2.py LO HI (bare hex, only lists 12 B fns) -> tools/dis.py -> write in owner file -> compile_one.py -> work/reg.py ADDR=Name -> ONE runbuild.py --all --update > work/build_X.txt.
Done S207: RetScriptTypeRegistration (work/add_rstr.py file Class Addr Global) for cWeapon, cLift, cGangManager, cGlobalLight(Manager), cAmbientVFXManager, cScriptManager, cPopulationManager, cStaticTree; cCallBackManager RetClass/IsA; AudioPlatform console toggles (A_Reflections..A_Obs); cVehicle/cVehicleController small accessors.
Open: every RetClass/IsA pair diffs 84/108 B because retail IsA reads a constant pair at 82BAAC1C (see .trail learning on cClass.h); a match there would flip dozens of functions. Best attempt reached 96 B.
Open: cAudioSystemProfile/cVoAProfile/cPoSProfile 12 B getters (82DE4044, 830CC9D4, 830CCA18) unconfirmed; 82258610 (A_ObsLev, swscanf) todo; the 12 B family is mostly exhausted (rest unevidenced, see docs/BLOCKED.md).
Next family: small functions in owner-evidenced classes via tools/todo.py ranges (size <=100); skip VMX/float, thunks, lazy statics, Xui/std/D3D.
Migrate-only files get no new functions (docs/MIGRATE_ONLY.txt).
