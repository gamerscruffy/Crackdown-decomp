# HANDOFF (S174)
Status: 5007 functional / 13414 matched / 10038 todo. Last full build green (14684 match, 4907 diff).
Registered names must equal the C++ symbol (`sub_ADDR` for free fns, `Class::Method` for members) or runbuild shows 0/0.
Next family: deferred >600 B parsers in `cAudioMusicText.cpp` (8227F318 entry reader, 8227FEF8, 8227ECC8); style = raw-offset like sub_8227F118. FindSoundByName = AudioPlatform_FindSoundByName_82258440.
Then: unblock docs/BLOCKED.md entries with evidenced owners (cFile inline 821C0A40, std::string 8220B870).
Remaining todos are mostly VMX/float, Havok (no owner files), std/CRT, virtual-base ctors, unevidenced owners.
Recipe: tools/todo.py LO HI -> fn.py -> write in owner file -> compile_one.py -> work/reg.py -> work/runbuild.py --all --update > work/build_X.txt (bg, sleep, tail -3).
