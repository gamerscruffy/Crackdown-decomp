# HANDOFF (2026-12-19)
Status: build green (0 LNK), 14375 match / 2895 diff; csv: 13103 matched, 2902 functional, 12454 todo. Done: crowd family, cWeapon smalls, XUIFE singleton block 8268C720-8268E4A8, 8232EFF0/82345DB8.
Next family: remaining `XUIFE_U_cSingleton.h` lazy singletons (8268E4A8..826935E0); list via `python -I tools/todo.py 0x82500000 0x82700000 > work/todo_scan2.txt`, filter `grep Singleton`.
Recipe: `tools/fn.py 0xADDR`; append `static __forceinline XUIFE_Build_ADDR()` + `XUIFE_SingletonInstance_ADDR()` (`static void* s = Build()`) to `src/shared/xuifrontend/XUIFE_SingletonInstances3.cpp`; vtables `extern char Vtbl_<ADDR>[]`; unnamed ctors `extern void sub_ADDR(void*,int)`; virtual-base variant: example 8268D3B8.
Blocked (docs/BLOCKED.md): singletons storing callback addresses (82691130/82691308/82690910), std::list sentinels (8268CD00), VMX, action-state handlers (cBaseActionIF), STL internals.
Build: `python work/runbuild.py --all --update > work/build_out.txt` (background), then `tail -2` and `grep -c LNK`.
