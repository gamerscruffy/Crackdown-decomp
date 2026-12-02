# Handoff (2026-12-02, session 52)
- STATUS: 5076 matched, 2025 functional, 20386 todo. All committed locally; user pushes. README table updated (byte columns approximate).
- This session: src/shared/core/HandSmall11..15.cpp (+31 matched). Tool: `python -I work/dump.py SEED N MINSZ MAXSZ` dumps compact Ghidra C of random todo fns. Workflow: write batch of 20-25, `work/reg.py ADDR=Name ...`, ONE `build.py --all > file`, grep, `--update`, commit by name (never git add -A; user's .claude/CLAUDE.md, docs/REFERENCE.md, tools/xdk_fake_vs2005.ps1 are not ours).
- BLOCKERS (leave functional): `if(alloc==0) 0 else Ctor(m)` (retail cr0 + shared epilogue); values kept in volatile r4-r12 across calls; bool arg via stack temp.
- LEARNED: &param => declare `unsigned long long` param; adjacent globals => one struct; ternary `v?(T*)(v-0x20):0`; float callee params must be `float`. See .trail learning.
- NEAR-MISS (<=4 words, try first): DtorVT5958C, FlagBit30Then, BaseThenShrink, PreIfNoFlag40, ReleaseTwoSlotsFB8, CallVirt14ReturnArg, SetupEntry, GetEntryTouchIfSet, ConvertAndApply.
- IN THE MIDDLE OF: nothing. Next = more batches with new dump.py seeds.
