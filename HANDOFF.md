# HANDOFF (S201 wrap-up)
Status: green build (build_s201: 14726 match / 5305 diff); functions.csv 13458 matched / 5409 functional / 9592 todo. VMX/float scans exhausted; sub_824EA320 added to cVehicleTrainer.cpp (phantom-like obj at +0x180).
Recipe: tools/todo.py LO HI | awk '$2+0<=450' -> fn.py -> dis.py -> write in owner file (work/ownmap.py LO HI shows owning src file) -> compile_one.py -> work/reg.py ADDR=Name -> runbuild.py --all --update > work/build_X.txt.
Next family: batch fn.py --no-code scan of small todo at 82500000-82900000 (work/addrs_i.txt, work/scan_i.py; not yet run to completion) keeping only callers with Class::Method names; retry 824EA158 in cVehicleTrainer.cpp after checking 824EABA8 arg shape.
Skip Havok glue 8248A708-8248F000, 8248AE10 callers, replay record-writer helpers 82537xxx (BLOCKED.md).
Unowned/migrate-only files must not receive new functions (docs/MIGRATE_ONLY.txt).
