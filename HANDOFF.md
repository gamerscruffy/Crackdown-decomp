# HANDOFF
Status: 14090+ match rows / 12925 matched rows in functions.csv (session start 13820/12735). Committed.
Done: all StaticInit_Call stubs MATCH via (a) code-address args as `extern void StaticFn_XXXX();` cast to void*, (b) member ptr as `(g_Data_<base> + 4)`. See .trail learning 2026-12-16.
New tool: `python -I tools/pestr.py 8207A394 ...` prints retail string at VA. `docs/StaticCallPairNames.txt` = (fn addr, status, size, StaticCall, class/string name) for 58 registered factories; 40 still todo (CAction*/CEntity*/cCharacter* attribute factories, Visible*/Hole* pathing checks).
Blocked: 82A0xxxx..82A4xxxx alloc+ctor factories compile differently (see docs/BLOCKED.md); only 8215/8216xxxx factories (8215CFC0, 821642A8, 82164768, 82164840) are matchable.
Ruled out: operand-order edits on ScriptGlue_821F4788, HUD_cSkill ctor reorder, RetTypeFlag named local, AIUtil const Vec3&.
Done: src/shared/ai/cAiNodeFactories.cpp (12 alloc+ctor+vtable factories; use `if (p) { ctor; vtbl; return p; } return 0;`). Next family: remaining 82A0-82A4 factories only if a cr6 variant exists; else closest-miss list (work/near_live.py).
