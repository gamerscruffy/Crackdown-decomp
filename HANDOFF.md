# Handoff (2026-12-01, session 54)
- STATUS: 5141 matched, 2237 functional, 20109 todo. Batches 22-29 (HandSmall22..29.cpp) built, registered, committed locally; user pushes.
- Workflow unchanged: `work/dump.py SEED N MIN MAX > work/bNN.txt`, write batch with Write tool, `work/reg.py ADDR=Name ...`, one `build.py --all > file`, `build.py --update`, commit by name (git add src functions.csv README.md).
- Rules: cmpwi vs cmplwi 1-word diff => pointer/unsigned (but `void*` did not fix CallVirt58OnChild); `ld` vs `lwz` => use long long load; learned .trail l-5cd96793.
- NEAR-MISS: CopyRefCounted(1w), CallVirt58OnChild(1w), ReleaseB4AndVirt2AC(1w), ResetState10(2w), SetState1A(2w), ScopedKeep1(2w), DtorVT86D0(3w).
- IN THE MIDDLE OF: nothing. Next: batch 30 with new dump.py seed (e.g. 3001).
