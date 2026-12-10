# HANDOFF
Status (S162): build green. Script methods done: cAiPlayer, cGangInfo, cPopulationZone, cMission, two cCharacterEntityIF (functional: float-constant loads, stack slots, vptr timing).
User rule: every function worked on must carry its real retail name. No new sub_ADDR free functions.
Next: 821FF360 mission script methods (New*Mission 821FFB68/821FFBE0/821FFC60/821FFDE8 = new(size 0x26 tag, cBaseMission.cpp line) + Detach1C; SetPosition 82200048). Then `python work/am2.py` (audio 82264620, AI vehicle spawn 82144F48 on cAiManager).
Recipe: example cGangInfo::SetupEnforcerPedestrian; call unnamed callees only through PROVISIONAL declarations. PEDIFF_MAX/PEDIFF_CONTEXT give full diffs.
Build: `python -I work/runbuild.py --all --update`; compare MATCH sets with work/b14.log (S162 full build: 6097 match, 2685 diff).
Not ours, left uncommitted: .claude/, .trail/.gitignore, hook.cjs, deleted 2026-12-08/09 learnings: ask the user.
Older: XUI ctor/delete diffs; 142 libmatch relocation conflicts; AI::Spawn needs Vec3 by-value ABI; Chase/EquipItem near-misses.
