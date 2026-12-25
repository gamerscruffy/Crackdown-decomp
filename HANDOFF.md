# HANDOFF (S210 wrap-up)
Status: work/build_s210.txt green (no compile errors) = 17151 match / 6742 diff; functions.csv 15920 matched / 7150 functional / 17430 todo.
Done S209-S210: ~700 functional via owner-evidenced passes (Havok viewers, AIE RetScriptTypeRegistration headers, cPlayer, zonemanager, vtable-scan Class_SlotN_ADDR free functions, particle nodes moved into ParticleNodeReaders.cpp).
Recipes (work/): nbr2.py LO HI; s_vtscan3.py LO HI (vtable-slot scan, owner per vtable -> work/s_vt3c.txt); s3_ok.txt filtered rows; compile_one.py -> reg.py ADDR=Name (bare hex) -> ONE runbuild --all --update.
Open: cVoAManager slots 82584FE0, 82583618 etc. (agent stopped mid-edit; check cVoAManager.cpp builds); 822A46C0, 8249F020, cTransformingCar 824B7A28/824EA2A0; 8258C018/8254C1B8 re-match.
Open: arity/type conflicts to audit: sub_82981E40, sub_8213BD00, sub_8254C568 (float vs char*), 820722DC (0.0f vs 1.0f), g_n82DE2708, sub_824817B8; cZone posters (826A0B70 etc.) may belong in cZone.cpp.
Open: ~1400 this-adjusting thunks deliberately unregistered; stray root files `-h` and `0x82084EC0` need user OK to delete.
Next family: BLOCKED.md leftovers + unnamed-class slot families; Havok viewers and game windows 82130000-82600000 largely exhausted.
Migrate-only files get no new functions (docs/MIGRATE_ONLY.txt).
