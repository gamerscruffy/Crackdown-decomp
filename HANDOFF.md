# HANDOFF (S222)
Status: build green, 18245 match / 7967 diff; functions.csv 17026 matched, 8510 functional, 14964 todo; no matched lost.
Next family: near-misses (<=8 differing words): work/near.py (reads work/mid27.txt) -> work/near.txt; `python -I work/md.py A B` -> work/md.txt (run in background for >30 rows). Skip migrate-only files.
Recipe: cmpwi/cmplwi -> unsigned casts; clrlwi vs extsb -> callee returns unsigned char; branch sense -> invert if; then compile_one.py, one runbuild.py --all --update.
Also open: Kynapse vtable slots in work/kyvt_left.txt. Blocked: docs/BLOCKED.md.
