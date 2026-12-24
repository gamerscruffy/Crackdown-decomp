# HANDOFF (S200 wrap-up)
Status: green build (build_s200: 14726 match / 5304 diff); functions.csv 13458 matched / 5408 functional / 9593 todo. VMX/float scans (fpscan3/fpscan1 over 82100000-82900000) are exhausted; remaining hits are middleware/unowned (see docs/BLOCKED.md).
Done this stretch: cLandVehicle.cpp (824C2xxx-824D0xxx, matrix-slot copy family 824C2D28/2FE8/32A8/3568, light-bind/poll), cDynamicBody.cpp (82485xxx-82488xxx tick/EnterPhysicalState/damage-event 82486F30), cBody.cpp classifiers, cVirtualCamera/cCameraManager/cTransformingCar/cStarPickup/cWeapon/cPopulationManager/cBillboard/cExplosionEffectManager float fns.
Recipe: tools/todo.py LO HI | awk '$2+0<=450' -> fn.py -> dis.py -> write in owner file (work/ownmap.py LO HI shows which src file owns an address range) -> compile_one.py -> work/reg.py ADDR=Name -> runbuild.py --all --update > work/build_X.txt.
Next family: non-float small todo with evidenced owner: replay-parser family, weapon classes (cCWFirearm 823580B8-823616B8, 823592C0 slot-lookup fn), cHWProjectile; skip Havok glue 8248A708-8248F000 and 8248AE10 callers (BLOCKED).
Unowned/migrate-only files must not receive new functions (docs/MIGRATE_ONLY.txt).
