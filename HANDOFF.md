# HANDOFF
Status: 5878 tracked matched / 6022 built MATCH, no new regressions (the 9 matched-but-DIFF rows predate S149).
S149: work/automap2.py [write] maps functions our build already reproduces (bytes + callees agree) into tools/objdiff_map.txt; then run build.py --all --update and compare lost MATCHes (work/lost.py, work/offend.py).
Next: explicit `template class` lines for containers already used, to feed automap (work/inst.py: 24 compiled; fix eMemType args as (Fun_Runtime::eMemType)N, then rerun all objs). Also std iostream types not yet in StdTemplates.cpp.
Do not instantiate std::allocator wstring there: it breaks _Grow/compare.
~21 tracked .trail/learnings files are deleted in the worktree (not by S149, left uncommitted): ask the user.
Older: XUI ctor/delete diffs in XuiClassRegister.cpp; 142 libmatch relocation conflicts; AI::Spawn needs Vec3 by-value ABI.
Run builds via `python -I work/runbuild.py`.
