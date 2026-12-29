# HANDOFF (S232)
Status: full build ok; functions.csv 17233 matched, 9247 functional, 14020 todo.
Current family: VMX-heavy / class-sandwiched todos: work/s232_sand.py -> work/s232_sand.txt (check callers first: some are Havok code). Recipe: write into the neighbour class file, compile_one.py, reg.py, work/linkcheck.py.
Then: near-misses (now <=40 differing words): work/near.py (reads work/mid33.txt) -> work/near.txt; `python -I work/md.py A B` -> work/md.txt (run in background for >30 rows). Skip migrate-only files.
Recipe: cmpwi/cmplwi -> unsigned casts; clrlwi vs extsb -> callee returns unsigned char; branch sense -> invert if, cmplwi/blt chains -> switch; then compile_one.py, one runbuild.py --all --update. `work/linkcheck.py` is the faster compile + link check (no LTCG): it does not report matches and is only for the functional pass.
Also open: Kynapse slots in work/kyvt_left.txt; work/callown.py lists todos with one caller class (large ones left: cAITriggerZone 8269FC40, cVOATriggerZone 826A1880, sub_8214CD18). Blocked: docs/BLOCKED.md. S225 leads: work/vtown.txt (vtable-owned todos), work/own2.txt; CCarController 82594790/82594BE8/82594F88/82595228/825955F0.
