# Handoff (2026-12-01, session 40: Havok hkClass reflection initialisers)
- STATUS: 1204 matched, 83 functional, no regressions (`python -I tools/build.py`).
- Done: all 209 Havok `<Name>Class` dynamic initialisers (hkClass ctor 82953CE8, leaf/no .pdata) in
  src/havok/classes/*Class.cpp + src/havok/hkbase/class/hkClass.h; map lines in tools/objdiff_map.txt.
- Havok lib is non-LTCG: hkMotion/hkxMaterial needed their enum/member tables defined in-TU plus `/GL-` (tuflags.txt).
  Other tables are extern declarations only (contents not decompiled). Nested-class outers found from member tables.
- Surveyed but skipped (no names): 116x vector push to 82DF59E0 (821E8168), 65+68 nifty-counter inits (8292F890/908),
  27x `g_f = cos(const)` (82AB60E0), 39x float setters via atof (82ABBE58), 12 debug toggles (823216B0),
  38x cExposeManager enum exposers (82564DB0), 109 shader-disassembler printers (827A3A30).
- Next: GOM bases (82393830 cObjectPrototype ctor, 823988F0 entity base), or name the expose-enum family from strings.
