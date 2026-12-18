# HANDOFF
Status: build green, 14328 match / 2495 diff, 13008 matched rows (csv: 13056 matched / 2504 functional / 12899 todo). Committed.
Done recently: script method tables + exposed enums; ParseBodyType; gang family (CreateGangs, cBossInfo ctor, RetZoneUnknown54At, cBossMarker in cGangManager.h); cGameSessionManager_Create/_Init (823C3858/823C3A38, PROVISIONAL, raw offsets).
Blocked (docs/BLOCKED.md): cGameBase model tables 82396F38/82397C80, HUD map 823EDD10, networkgamemechanics, cScalerManager, cNavigationManager 821C2C00, cGameSessionManager 823C4BD0/823C5068, CastThatRay 82493FF8 family, cGangInfo ctor 823C8C78, cGangManager ctor 823CD098.
Next family: model ONE owner class in one pass (cGameSessionManager members, cNavigationManager, or the cGangManager +0x78 base vtable 820A519C), then write its todo functions.
Recipe: fn.py --no-code ADDR; dis.py ADDR N > work/d_x.txt; compile_one.py file; work/reg.py ADDR=Name; work/runbuild.py --all --update > work/rb_out.txt (background).
Edit with shell/python heredocs, not the Edit tool (user request). Raw PE scans: file offset = RVA.
Skip: script sound 822643B0/82264478/82264568; ask user before 822253A8/82245DA8; 826A4488, 82143730, 8238B028 owners unknown.
Don't stage .claude/ or the deleted .trail/learnings (12-11..12-13).
