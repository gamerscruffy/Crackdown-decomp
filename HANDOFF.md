# HANDOFF
Status 2026-12-11: S167 committed; green, 6130 match / 2757 diff (work/b72.log). User rules: real retail names only; never edit HandSmall files.
Done: attribute handlers with modelled/no base (recipe: src/shared/player/cDebugPlayer.cpp; big ones generated like work/sp_write.py). Blocked ones in docs/BLOCKED.md.
Next family: base attribute handlers. Start at 82397EA0 (tag 8208909C = "cGameBase", calls CollectResources on this), then check what 8251B480 (cProp) chains to.
Also open: 824428A0 (10088 B, ~589 cases writing globals, calls 8254A580).
Build: compile_one, `python work/reg.py ADDR=Name` (no 0x), `python -I work/runbuild.py --all --update`; match >= 6130.
Git: .trail/learnings deletions, .claude/hooks/, SpawnClassAtMatrix.h predate S167 (not mine); left uncommitted.
