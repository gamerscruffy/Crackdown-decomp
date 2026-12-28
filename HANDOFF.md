# HANDOFF (S223)
Status: build green, 16963 marked in last build; functions.csv 17067 matched, 8469 functional, 14964 todo; no matched lost.
Next family: near-misses (now <=40 differing words): work/near.py (reads work/mid33.txt) -> work/near.txt; `python -I work/md.py A B` -> work/md.txt (run in background for >30 rows). Skip migrate-only files.
Recipe: cmpwi/cmplwi -> unsigned casts; clrlwi vs extsb -> callee returns unsigned char; branch sense -> invert if, cmplwi/blt chains -> switch; then compile_one.py, one runbuild.py --all --update.
Also open: Kynapse vtable slots in work/kyvt_left.txt. Blocked: docs/BLOCKED.md.
