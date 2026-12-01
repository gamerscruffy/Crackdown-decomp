# Handoff (2026-12-01, session 39: static-initialiser families)
- STATUS: 995 matched, 83 functional, no regressions (`python -I tools/build.py`).
- Done: 10 game-type RetClass accessors; 219 `g_pClass_<cls> = <cls>::RetClass()` initialisers; 192 RWS class
  registrars (src/shared/rws/classfactory.h, RWS_REGISTERCLASS / _FN); 73 GOM::cProtoRegistrar `<cls>SpawningRegistrar`
  objects (src/shared/gameobjectmanager/cProtoRegistrar.h, GOM_REGISTER_SPAWNABLE). Names from Burn's PDB.
- New .h/.cpp stubs created where MakeNew is inline in a header; registrar TU is a guess (cJammerZone/cRollItGoalZone
  probably belong in cJammerGame.cpp/cRollIt.cpp by initialiser order).
- Skipped registrars: cCwCharacterStateProfile (factory has no .pdata), CEntity/CNonEntity (RWS), cTestRenderer (80-byte).
- Skipped families (per-TU header statics, same mangled name everywhere): 60-byte cString("D:\\") x102, 84-byte cRandGen x113.
- Next families to look at: 52-byte calls to 821E8168 on 82DF59E0 (x116), 68-byte script fn registrars (8217A1D0 etc.), 96-byte 82953CE8 (x71).
- Then the earlier NEXT: GOM bases (82393830 cObjectPrototype ctor, 823988F0 entity base).
