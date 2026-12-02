# Handoff (2026-12-01, session 54)
- STATUS: 5125 matched, 2156 functional, 20206 todo. Batches 22 (HandSmall22.cpp) and 23 (HandSmall23.cpp) built, registered, committed locally; user pushes.
- Workflow unchanged: `work/dump.py SEED N MIN MAX > work/bNN.txt`, write batch with Write tool, `work/reg.py ADDR=Name ...`, one `build.py --all > file`, `build.py --update`, commit by name (git add src functions.csv README.md).
- Rules: cmpwi vs cmplwi 1-word diff => pointer/unsigned (but `void*` did not fix CallVirt58OnChild); `ld` vs `lwz` => use long long load; learned .trail l-5cd96793.
- NEAR-MISS: CallVirt58OnChild(1w cmplwi), ReleaseB4AndVirt2AC(1w), SetState1A(2w), ScopedKeep1(2w), ReplaceOwned2C(2w), SetFloat4AfterInit(2w reg order), CallCallback8(3w).
- IN THE MIDDLE OF: nothing. Next: batch 24 with new dump.py seed (e.g. 2401).
