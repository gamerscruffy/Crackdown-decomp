# HANDOFF
Status: build green, 14331 match / 2573 diff; 13059 matched, 2582 functional. This session: HUD map/enforcer/manager, rooftop race, net family start.
Family in progress: remaining HUD todos: `python -I tools/todo.py 823E8000 82400000 | grep -v " t *$"`.
Next: map icon ctors reusing HUD_cMapIcon_Ctor_823E9970: 823EB078/823EB6A8 blocked (smart-ptr tail, logged); 823EA658 done; 823EE0B8 (VMX) and enforcer config readers blocked.
Recipe: fn.py -> dis.py for string literals (tools/pestr.py ADDR+1 reads wide strings) -> declared-only externs `sub_ADDR`/`g_s..._ADDR[]`; compile_one.py; reg.py; runbuild --all --update (unresolved externals allowed).
Blocked (docs/BLOCKED.md): 823FC580 (needs 823FB7E0, 823FD138), 823FDC48 (unmodeled global DAT_82de28f4 layout), 823E7590, 823E5C90, 823F0738, 823F19B0, 823FB248, 823E04A0, 82405268.
Also: cNetPlayerSession/Sockets family after HUD.
HUD dtor family (823F2160/5438/7B70/0A00/2900): helpers in HUD_cElement.cpp (Dtor_823D8240, Dtor_82403E00, HUDElementBase_Term_823D6078); blocked on class names/owner files.
Rooftop race: 8220C998/C6E0/C7C0/CA68/C4F8 done (cRooftopRaceMission.cpp; these are methods: r3=this, double in f1 doesn't use a gpr); 8220CB48 done; 8220D0C0/D1A0 in new cRooftopRaceCheckPoint.cpp; 8220C470/CC48 blocked; 8220D950/DA30 done; 8220EF90 done; 8220E4E8/DDD0 blocked (cCheckPointMission unmodeled); next 8220D210 (1764 B), 8220EA20.. range 8220E000-82210000.
Net family (next): 82477AD8 + 82477ED0 done (cNetProp.cpp new, cPlayerSession.cpp); next cNetProp.cpp fns 824781C8, 82478720, 82478998; 82477D00 (cNetPlayerSession.cpp). Pattern: raw char* offsets + declared-only externs.
