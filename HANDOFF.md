# HANDOFF
Status (S152): 5879 matched, 2697 functional. 9 "matched" rows DIFF in a full build, same as before (work/lost.py).
User rule: every function worked on must carry its real retail name. No new sub_ADDR free functions.
Name sources: script registration strings (~80 todo targets in ScriptMethodExposures.cpp), Class::Method strings (Massive SDK 82A9CFE0+).
S152 tried cRoute::IsObjectUsingRoute + cNonGameBase::IsInsideAnyActivityVolume: diff and cost 17 matches, reverted (work/cRoute.h.s152).
After a batch compare full build logs with an untouched baseline (work/cmp.py). Build: `python -I work/runbuild.py --all`.
3 .trail/learnings files from 2026-12-08 show deleted in the worktree (not by S151/S152, uncommitted): ask the user.
Older: XUI ctor/delete diffs; 142 libmatch relocation conflicts; AI::Spawn needs Vec3 by-value ABI.
