# Handoff (2026-12-01, session 42: header statics, inheritance registrars, console callbacks, Lua 5.0.2)
- STATUS: 2028 matched, 550 functional, no regressions (`python -I tools/build.py`). build.py now locks build/ and compiles .c.
- Done: header statics DPATH (core/datadrive.h) 55, RANDGEN (character/characterconsts.h, Register noinline) 63, CCTRL
  (character/cCharacterController.h) 3, SIN80 (fundamental/trigconsts.h) 4 + 2 own sines; VEHNAMES (physics/vehiclepartnames.h)
  + 159 atexit array dtors functional (_Tidy inlined in retail loops). 223 cInheritanceRegistrar initialisers (child .cpp).
- Console: 133 more ConsoleCmd_ callbacks in core/cDebugConsoleCommands3-7.cpp (PROVISIONAL grouping: regroup per registrar
  82321728 caller / move to owner TUs); ~115 todo (vtable, Havok clon/cloff, spin/slide/rot, tsm 8260xxxx).
- Lua 5.0.2: src/middleware/lua (from CD2), LTCG + float; 186 matched / 98 functional of 284. Next: lbaselib/lstrlib/liolib/
  ltablib/ldblib diffs, verify lmem/ldo/loadlib CD2 changes vs CD1, rewrite CD2 comments, 7 functions lacking csv rows.
- Next families (need class design): 231 script-expose objects (825640B0/825608A8 cExposeManager), 41+ cFunctorFactory.h
  functors (82561608), 116 vector<int>::push_back(classID) registrations on 82DF59E0. sin(30deg) 82B40E18 literal unknown.
