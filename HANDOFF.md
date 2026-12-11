# HANDOFF
Status: build green, 6108 match (work/b24.log), uncommitted: mission/checkpoint/race methods, character script methods, cRoute, cRegion, cDistributionMission, cTimeOfDay, global lights, SetPopZoneControl.
User rule: every function worked on must carry its real retail name. No new sub_ADDR free functions.
Next: `python work/am2.py` tables (82169438 behaviour, ambient VFX 825D59E0, SetTeamSide 822B74A8: owner unconfirmed); see docs/BLOCKED.md for skips.
Recipe: example cDistributionMission::DeleteAllRegions; swap the exposure stand-in for the real class only if it uses multiple inheritance (member-pointer size), else keep the stand-in. Unnamed callees: PROVISIONAL declarations.
Build: `python -I work/runbuild.py --all --update`; compare MATCH sets with work/b24.log.
Not ours, left uncommitted: .claude/, .trail/.gitignore, hook.cjs, deleted 2026-12-08/09 learnings: ask the user.
Older: XUI ctor/delete diffs; 142 libmatch relocation conflicts; AI::Spawn needs Vec3 by-value ABI; Chase/EquipItem near-misses.
