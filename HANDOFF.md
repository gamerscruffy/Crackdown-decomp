# HANDOFF (S214)
Status: functional pass; S214 = XL_cPreference.cpp (ctors, serialize, options load/save, profile read), cEnvColLoader.cpp (new), XL_cSession.cpp state creators/thunks, physics/activity misc. Full build: work/build_final.txt.
Next family: XL_cSession.cpp region 8241D2D8..82420000 (`tools/todo.py 0x8241D000 0x82430000`); next 8241F1D0 (deque diff; sub_8244B178 arity clash: 1-arg in 8241F0F0 vs 2-arg here), 8241D908, 8241DC90.
Recipe: `tools/dis.py ADDR N > work/d_ADDR.txt`, raw-offset char* style, `compile_one.py`, `work/reg.py ADDR=Name`; one `runbuild.py --all --update` at wrap-up.
Deferred XL_cPreference: 8241A110 (ctor), 8241B4B0 (set erase/load), 8241B608 (update state machine). Blocked owners: docs/BLOCKED.md (cUpdate-derived family 8241BDB8..C150).
Watch: sub_82B67024 is unsigned int in XL_cPreference.cpp but bool in XUIFE_S_S_cSplash.cpp. Stray root files `-h`, `0x82084EC0` await user OK to delete.
