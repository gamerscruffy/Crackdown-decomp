# HANDOFF
Status: build green, 14334 match / 2598 diff; 13062 matched, 2607 functional. Net family: cNetProp.cpp (824781C8..82479088), cNetPlayerSession.cpp (824770A0..82477E28 done), cNetSatchelCharge/cNetVehicle partly.
Family in progress: net family (src/shared/networkgamemechanics/). Todo scan: `python -I tools/todo.py 82477000 8247A000`.
Next: 82478B40, 82478C48 (1072 B), 82479088..82479970, 824799E0, 82479CC8, 82479ED0 (cNet* grenade/satchel/vehicle ctors, record builders); todo scan: `python -I tools/todo.py 82478B00 8247A000`.
Recipe: fn.py -> dis.py (check arg regs; r3=hidden RetVal* for big returns) -> raw char* offsets + declared-only externs `sub_ADDR`; send-record pattern: BuildRecord(this,rec) then cNetComm::SendMessageTo(type,msgId,rec,size), this+4 += size. compile_one.py; reg.py; runbuild --all --update.
Blocked (docs/BLOCKED.md): 824783D8, 8247A0D0, 82478360 (RetVal-by-value vslot), plus earlier: 823FC580, 823FDC48, 823E7590, 823E5C90, 823F0738, 823F19B0, 823FB248, 823E04A0, 82405268.
Also: HUD todos (`tools/todo.py 823E8000 82400000`); HUD dtor family helpers in HUD_cElement.cpp; Rooftop race next 8220D210, 8220EA20.
