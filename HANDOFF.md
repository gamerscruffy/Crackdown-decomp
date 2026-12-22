Status: green build, 14558 match / 4088 diff; functions.csv 13289 matched, 4163 functional, 11007 todo.
Done: 8 hk*Class registrations, cDamageEvent::RetDebugString, ~21 cInfo glue fns at ScriptGlue.cpp tail.
Next family: remaining cInfo glue (vtables 8207B2D4-8207B8B4). Static: fn ptr at binding+0xC; member: sGlueMethod from m_nField + GlueObject(L,1).
Recipe: dis.py the fn, check lfs/fmr for float args, append to ScriptGlue.cpp, compile_one, reg.py, one runbuild --all --update.
Left glue (unclear args): 8217BC70 C6D0 C880 CB68 CF30 D2E0 DBD0 DCF8 DD80 DEC0 F558 F620 FC40 C390 C530.
Tools: work/rdva.py ADDR N [FNADDR] (read words / find vtable refs); work/vtscan.py (todo by vtable slot).
Blocked: unowned classes (camera mgr, Xui class map, Toucher 8207C9A4, cRaceMission base); see docs/BLOCKED.md.
