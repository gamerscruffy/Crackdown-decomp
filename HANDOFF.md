# HANDOFF
Status: 5847 matched (no regressions), 2691 functional.
S150: cTeam + cAiPlayer OnNPC* handlers (8) are functional, not matched: cTeam 56 words off (+12 bytes), cAiPlayer +12. Next: diff cTeam::OnNPCAttacked, then work/pick.py (todo candidates by owner file).
Next (S149): work/automap2.py [write] maps already-reproduced functions; explicit `template class` lines in real owner files feed it (work/inst.py).
~21 tracked .trail/learnings files are deleted in the worktree (not by S149, left uncommitted): ask the user.
Older: XUI ctor/delete diffs in XuiClassRegister.cpp; 142 libmatch relocation conflicts; AI::Spawn needs Vec3 by-value ABI.
Run builds via `python -I work/runbuild.py`.
