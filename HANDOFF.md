# HANDOFF
Status: build green, 14330 match / 2544 diff / 13010 matched rows. Session made ~60 todo rows functional (session manager, HUD element ctors/timers/percent/vehicle/achievement singletons).
Family done: session manager (exhausted). HUD base/component in progress (HUD_cElement.cpp, HUD_cTimer.cpp, component/*.cpp).
Next family: remaining HUD todos: `python -I tools/todo.py 823E8000 82400000 | grep -v " t *$"`; start 823FC580, 823FEC48, 823FF690, then map (823E9FB8..823EE4B8) and enforcer rating (823EEE40..).
Recipe: dis.py -> write using InitTimer-style helpers in HUD_cTimer.cpp (callback obj 0xC bytes, ReplaceBuffer_82407DD0, QPC stamps); declared-only externs `sub_ADDR`; compile_one.py; reg.py; runbuild --all --update.
Deferred (see docs/BLOCKED.md): 823E7590, 823E5C90, 823F0738, 823F19B0, 823FB248, 823E04A0, HUD config readers (82405268).
Also: cNetPlayerSession/Sockets family after HUD.
