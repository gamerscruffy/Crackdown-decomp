# HANDOFF
Status: build green, 6125 match / 2732 diff (work/b47.log), committed.
User rule: every function worked on must carry its real retail name. No new sub_ADDR free functions.
Next family: methods declared in headers with a `retail 8xxxxxxx` comment but still todo (`python -I work/hd.py` lists them by size). Left: cLightData::MakeNew, HandleAttributes (cHUDPromptProfile, cVoAProfile, RPGGlobals, cVFXPriorityTable), cAiTargetCharacterInfo 821F51B0/821F53A0/821F5530, CalcSuppressingFireInfo 821F6450.
Recipe: example cTeam::AddEntity; disassemble, declare unnamed callees PROVISIONAL in the owner header, compile_one, work/reg.py. Skip what docs/BLOCKED.md lists.
Build: `python -I work/runbuild.py --all --update`; match total must stay >= 6125.
Older: XUI ctor/delete diffs; 142 libmatch relocation conflicts; AI::Spawn needs Vec3 by-value ABI; Chase/EquipItem near-misses.
