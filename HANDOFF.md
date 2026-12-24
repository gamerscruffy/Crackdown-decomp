# HANDOFF (S177)
Status: 5273 functional / 13448 matched / 9738 todo (final build work/build_final.txt: 14716 match, 5170 diff, links clean).
Registered names must equal the C++ symbol (`sub_ADDR` free fns, `Class::Method` members). `reg.py` and `work/nbr2.py` take bare hex addresses without the 0x prefix.
Key lesson: unmodelled callees/bases/globals are NOT blockers (extern sub_ADDR + raw offsets); only an unevidenced OWNER file blocks. String hits in work/nbr5ev.txt are unreliable (may lie past the function).
Done S177: 300-1500 B tiers (work/nbr3.py/nbr4.py/nbr5.py), hash-tail family, script ExposeMethods_ADDR (hinged/prismatic/spinning), inventory/prop/explosion/cGameManager::HandleEvents, many ctors/dtors; BLOCKED.md pruned.
Check at link: sub_82219C80 arity (7 vs 5), sub_82481BB8, 8245B4A0 sig, Add_82690470/Remove_82690538 sig, sub_82551D30 args, sub_8247D4A0 1-arg vs 2-arg, in-function extern g_Idx_82DE2708.
Out-of-address-order defs to tidy: cNavNodeXml, cPopulationManager 82513CA8, XL_cSessionSearch 82426700, ST_cFile 8256EE28.
Next family: work/nbr5.txt (276 candidates, 100-900 B) triage via vtable membership (work/vs.py + tools/xref.py); skip owner-unevidenced std/D3D/Xui.
Recipe: nbr2/nbr5 -> fn.py -> write in owner file -> compile_one.py -> reg.py -> runbuild.py --all --update > work/build_X.txt (bg, tail -3).
