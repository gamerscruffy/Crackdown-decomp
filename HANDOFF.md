# HANDOFF
Status: build green 14417 match / 3277 diff, 0 link errors. Agy NOT used (user said stop). Functional pass ongoing; committed at wrap-up. All cElement funcs live in ONE file XUIFE_XUI_cElement.cpp (user rule: combine per retail file, no splitting).
Done families: cInterestingObjectEvent, XL_cSession Begin/EndUpdatingContents, cBillboard_EnsureFont, RooftopRace announce, exposed enums, Havok shapes, XUIFE screens/singletons, Live streams/ach cache, SpeedTree (Wrapper, Wrapper2, RT, Shader, IdvSpline, WindEngine, FileAccess, Billboard, BundleReader), cQList, XL_cStatistics.
Recipe: `tools/todo.py LO HI > work/t.txt` -> `fn.py --no-code` -> `dis.py 0xADDR N | cut -c1-120 > work/r.txt` -> Read -> write src file -> `compile_one.py` -> `work/reg.py ADDR=Name` -> `work/runbuild.py --all --update > work/build_out.txt`.
Blocked/skipped (see docs/BLOCKED.md): 8245FB70, 8241C718, 82660470, 82670330, 827205E8/82720698, 82295598, 822ECDE0, 8242B600, 82423EE8/82423F78.
Unexplained: MATCH count fell 14415->14413 mid-session (cause not found); 8271E150 later matched.
Next: owner-known small todos are nearly exhausted; remaining candidates need a class-name lookup first (see BLOCKED.md). Try todo.py ranges 0x82600000-0x82700000 and 0x82100000-0x82200000.
