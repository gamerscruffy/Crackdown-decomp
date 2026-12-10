# HANDOFF
Status: 5847 matched (no regressions), 2691 functional.
S150: cTeam + cAiPlayer OnNPC* handlers (8) are functional, not matched: cTeam 56 words off (+12 bytes), cAiPlayer +12 (FriendlyFire +8). Untested hypothesis: copy pData to a local and pass &local (ours spills pData to its home slot; retail keeps it in a 0xe0 frame). Next: try that, then work/pick.py (todo candidates by owner file).
Next (S149): work/automap2.py [write] maps already-reproduced functions; explicit `template class` lines in real owner files feed it (work/inst.py).
~21 tracked .trail/learnings files are deleted in the worktree (not by S149, left uncommitted): ask the user.
Older: XUI ctor/delete diffs in XuiClassRegister.cpp; 142 libmatch relocation conflicts; AI::Spawn needs Vec3 by-value ABI.
Run builds via `python -I work/runbuild.py`.
