# HANDOFF
Status: build 14309 match / 2445 diff, 12989 matched rows (13035 in csv, 46 stale); green. Committed.
Family: remaining declared-but-todo functions not in docs/BLOCKED.md (work/declared2.txt vs functions.csv).
Recipe: find decl with tools/tsearch.py; tools/fn.py ADDR; write in owner file; compile_one.py; work/reg.py ADDR=Name; work/runbuild.py --all --update (foreground).
Next: cPointLockQuery::FindFirst 82A45058 (ai/cCharacterEntityIF.h; cells like cSpatialQuery::Find, then FindNext), FindBone 825E70F0, GraphicsOpenWithParams 82930930.
Still todo: 822253A8 / 82245DA8 (edit blocked by auto-mode classifier; ask user before redoing).
Pre-existing deleted/untracked .trail/learnings (12-11, 12-12) are not ours; don't stage.
