# HANDOFF
Status (S153): 5882 matched, 2702 functional. 8 gang/time-of-day/zone script methods written (3 matched); no lost matches.
User rule: every function worked on must carry its real retail name. No new sub_ADDR free functions.
Name sources: script registration strings (~74 todo targets in ScriptMethodExposures.cpp), Class::Method strings (Massive SDK 82A9CFE0+).
Next: cAiManager::RetAiPlayerByName, cExplosionManager::InitiateExplosion*, cGlobalLightManager::SpawnGlobalLight*.
Skip: cRoute::IsObjectUsingRoute (cost 17 matches), mission family (cBaseMission chain unmodelled).
After a batch compare full build logs with an untouched baseline (work/cmp.py, work/b0.log). Build: `python -I work/runbuild.py --all`.
3 .trail/learnings files from 2026-12-08 and .claude/CLAUDE.md changes are uncommitted and not ours: ask the user.
Older: XUI ctor/delete diffs; 142 libmatch relocation conflicts; AI::Spawn needs Vec3 by-value ABI.
