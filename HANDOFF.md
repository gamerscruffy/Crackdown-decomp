# Handoff (2026-12-01, batch 31)
- STATUS: 5149 matched, 2271 functional, 20067 todo. Batches 22-31 (HandSmall22..31.cpp) built, registered, committed locally; user pushes.
- Workflow: `python work/dump.py SEED N MIN MAX > work/bNN.txt` (skips in_r12 funclets), write batch with Write tool (bash heredocs with quotes break), `python work/reg.py ADDR=Name ...`, `build.py --all > file`, `build.py --update`, `python work/fin.py NN` (README+handoff), commit by name (git add src functions.csv README.md HANDOFF.md).
- Rules: cmpwi vs cmplwi 1-word diff => pointer/unsigned; `ld` vs `lwz` => use long long load; learned .trail l-5cd96793.
- NEAR-MISS: CopyRefCounted(1w), CallVirt58OnChild(1w), ReleaseB4AndVirt2AC(1w), Serialize4C50(1w), ResetAndCopy14(1w), InitRefAt4(1w), Check822A16C8(1w), DtorVT86D0(3w).
- IN THE MIDDLE OF: nothing. Next: batch 32 with new dump.py seed (32001).
