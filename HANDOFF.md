# HANDOFF (S176)
Status: 5143 functional / 13441 matched / 9875 todo (final build work/build_final.txt: 14708 match, 5041 diff, links clean).
Registered names must equal the C++ symbol (`sub_ADDR` free fns, `Class::Method` members) or runbuild shows 0/0. `reg.py ADDR=Name` takes NO 0x; `work/nbr2.py LO HI` takes BARE hex (0x prints nothing).
Key lesson: todo/unmodelled callees, bases, globals are NOT blockers; use extern sub_ADDR + raw offsets when the owner FILE is evidenced (many BLOCKED.md lines are stale).
Done S176: props/Constrained + cTrafficLight, gamemanager game classes (cStar/cSphere/cJammer/cRollIt/cDemo), gang/boss, mission chain, Kynapse Agents, audio profile dtors, HUD cEnforcerRating dtor.
Check at link: sub_8247D4A0 is 1-arg in cStarPickup.cpp vs 2-arg in phantombody/cAITrigger.cpp.
Next family: window-scan `python work/nbr2.py <bare LO> <bare HI>` over 82100000-82200000, 82300000-82380000, 82400000-82500000, 82560000-82620000 (last agent was stopped; try cAiTargetInfo/cAiTargetPositionInfo/cAiTargetStack).
Unowned: HUD dtors 823F0A00/823F2160, 82548C28, 8229B0B8; cAnimActions.* is migrate-only (never add).
Recipe: nbr2 -> fn.py -> write in owner file -> compile_one.py -> reg.py -> runbuild.py --all --update > work/build_X.txt (bg, tail -3).
