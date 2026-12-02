# Handoff (2026-12-02, session 53)
- STATUS: 5113 matched, 2120 functional, 20254 todo. All committed locally; user pushes. Batch 21 (HandSmall21.cpp) registered and built.
- This session: HandSmall16..20.cpp + HandSmallNoGL.cpp (cr0 blockers). Workflow unchanged: `work/dump.py SEED N MIN MAX`, write batch with the Write tool (heredocs with quotes can fail), `work/reg.py ADDR=Name ...`, one `build.py --all > file`, `pediff.py build/cd.pe --fn Name --diff` for near-misses (no relink), `--update`, commit by name.
- RULES LEARNED (.trail learning l-5cd96793): cmpwi vs cmplwi 1-word diff => unsigned/pointer param; retail loads tested value to r3/r4 => Ghidra dropped a callee arg; Ghidra (double) around lfs/fmuls => use float/f literals; `subi r31,r3,N` => `char* o = p - N`. cr0-vs-cr6 compares unfixable (-O2, /GL- tried).
- Files are CRLF (Write tool): normalise \r\n before multi-line python replaces. Check new names with grep before building (duplicate = link failure).
- NEAR-MISS: ClearBit0AfterFree(2w), ReleaseAtNeg0C(1w), SignedDelta(5w), UpdateMinDistance(5w), SetAngleFactor410, CallIndirect138, DtorVT6060, ReleaseRef18Scoped.
- IN THE MIDDLE OF: nothing. Next = more batches (new dump.py seed).
