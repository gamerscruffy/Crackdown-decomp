# Handoff (2026-12-01, session 52)
- STATUS: 5069 matched, ~2000 functional, ~20400 todo. All committed locally; user pushes.
- This session: src/shared/core/HandSmall11..14.cpp (+~24 matched). Tool: `python -I work/dump.py SEED N MINSZ MAXSZ` prints compact Ghidra C of random todo fns. Workflow: write batch of 20-25, `work/reg.py ADDR=Name ...`, ONE `build.py --all > file`, grep results, `--update`, commit by name (never git add -A; .claude/CLAUDE.md, docs/REFERENCE.md, tools/xdk_fake_vs2005.ps1 are user's).
- BLOCKERS (skip, mark functional): `if(alloc==0) 0 else Ctor(m)` (retail cmplwi cr0 + shared epilogue, ours cr6); values kept in volatile r4-r12 across calls (LTCG); bool arg passed via stack temp (addi rX,r1,N / lbz).
- LEARNED: taking &param => `std r4,0x78(r1)` homes (declare param unsigned long long, pass &b); globals adjacent => one struct (base reg r31); ternary `v?(T*)(v-0x20):0` matches retail cmplwi order; float args to callee: declare `float`; (float)x vs (double)x matters (frsp).
- IN THE MIDDLE OF: nothing; next = more batches (dump.py with new seeds).
