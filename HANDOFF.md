# HANDOFF
Status (S151): 5877 matched, 2697 functional. 9 "matched" rows DIFF in a full build, same as before S151 (work/lost.py).
S151: ~40 small (<=88 byte) accessors/wrappers added to owner files as free functions named sub_ADDR; most match first time.
Next: continue that tier (work/small.py dumps candidates; ~200 left at 64..88 bytes), then work/pick.py owner files.
ScriptGlue 8217xxxx thunks are sScriptMethodN/sScriptFunction::Call bodies, 43 shapes in 60; needs templates, not yet tried.
2 .trail/learnings files from 2026-12-08 show deleted in the worktree (not by S151, uncommitted): ask the user.
Older: XUI ctor/delete diffs; 142 libmatch relocation conflicts; AI::Spawn needs Vec3 by-value ABI.
Run builds via `python -I work/runbuild.py`.
