# HANDOFF (S125)
- Tooling/docs session, no decomp changes: build totals unchanged from S124 (5470 MATCH in build_s124d; tracker 5479 matched, 2764 functional).
- New `tools/dis.py 0xADDR [N] [--calls]`: compact retail disassembly (prologue/epilogue and save/restore helpers folded). Use it instead of raw ppcdis.
- `fn.py` default output is compact (callees/callers on one line, save/restore helpers dropped; `--full` for the old view). `tsearch.py` strips trail status lines and calls trail.js via node.
- `.claude/CLAUDE.md` rewritten/condensed; commit whitelist and author moved to `docs/REFERENCE.md` "Git & Commits". Blockers go to `docs/BLOCKED.md`.
- Removed one-off tools: callpairs, gen_classaccessors (-> classaccessors.py), keysim, ourasm, scratch_gen/*.
- Next (from S124): AddEnemyWithPosition diff (read count via RetNumberOfEnemies(), drop Vec3 temp); 82170928 cTeam OnEvent blocked (BLOCKED.md S111); review remaining `work/onediff.txt` classes.
