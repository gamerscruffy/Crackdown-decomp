# HANDOFF (S175)
Status: 5042 functional / 13423 matched / 10000 todo. Last full build green (14692 match, 4936 diff; work/build_b3.txt).
Registered names must equal the C++ symbol (`sub_ADDR` for free fns, `Class::Method` for members) or runbuild shows 0/0.
Done S175: cCommonAnimProfile ctors (+82224708), cProfileData base, camera funcs, UpdateRace, cRaceMission text helpers, Dtor_82204008, CountAlphaPackets, cAudioMusicText helpers.
Done S175b (gamemanager): cJammerGame/cSphereGame::Virtual_118, cRollItTimer/cDeathMatchTimer::Virtual_04, cMainGame::Virtual_16C, cTimeTrialGame::Virtual_134 (not yet runbuilt). Next: other timer-subclass vtables (820A0C30/820A0058/820A09F8 slots +8/+C).
Next family: ready candidates in work/unblock2.txt: 82369578/823691A0 (cWeapon.cpp, make extern sub_8237DAB8 int), 82553D10 (SG_X_cDevice.h iterator +4 offset).
Then: rooftop 82209780 using work/rooftop_helpers.txt (needs 82DE23CC hash-map class modelled); 821638E8/82163748 (kaimskel/rsaibigfiledatareader.cpp, blocked on callees).
Remaining todos are mostly VMX/float, Havok (no owner files), std/CRT, virtual-base ctors, unevidenced owners; owner scans (work/next_candidates*.txt) found few clean ones.
Recipe: tools/todo.py LO HI -> fn.py -> write in owner file -> compile_one.py -> work/reg.py -> work/runbuild.py --all --update > work/build_X.txt (bg, tail -3).
