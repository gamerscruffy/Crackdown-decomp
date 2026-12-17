# HANDOFF
Status: build 14314 match / 2479 diff, 12994 matched rows (13042 in csv, 48 stale); green. Committed, not pushed.
Family: remaining declared-but-todo functions not in docs/BLOCKED.md (list: python -I work/decl4.py).
Recipe: find decl with tools/tsearch.py; tools/dis.py ADDR; write in owner file; compile_one.py; work/reg.py ADDR=Name; work/runbuild.py --all --update.
Next: CRegistrar ctor/dtor 82711348/827113B0 (rws/classfactory.cpp may already hold bodies), ProcessSendList 8246D2E0/8246D530, cRaceMission ctor 82205850, IntVector_PushBack 821E8168.
Skip for now: script sound functions 822643B0/82264478/82264568 (unmodelled audio call 8224F580).
Still todo: 822253A8 / 82245DA8 (edit blocked by auto-mode classifier; ask user before redoing).
Pre-existing deleted/untracked .trail/learnings (12-11, 12-12) are not ours; don't stage.
