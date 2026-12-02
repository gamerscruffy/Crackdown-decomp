# Session prompt (paste at the start of a session)

Continue the Crackdown decompilation, module by module. Read `HANDOFF.md` and `.claude/CLAUDE.md` first and follow its "Code organisation", "Quality rules" and "Workflow"; read `docs/REFERENCE.md` only where needed.

**Goal:** finish ONE module (source file/class) completely, then the next. Done = every function of its original file is in that one file with real names and types, it compiles in `tools/build.py`, and the matched total has not dropped. List the module's functions in `HANDOFF.md` before coding.

**Choosing a module:** next one in the `HANDOFF.md` plan, else one with clear evidence (`source_paths.txt`, Burn PDB via `tools/pdb_modules.py`, `Class::Method` strings in the 2006 Release build).

**Session-specific rules:**
- A few build iterations per function on bytes at most; record the blocker and move on.
- Extra name/layout references: `orig/pdb_refs/` (burn, ruffking, skate, skate2, spore; see its README.md, search with `grep -r`).
- Use the advisor for tricky layout or control flow.

**When I say stop:** make the build green (or revert the unfinished function), write the module, remaining functions and blockers in `HANDOFF.md`, update README progress, commit (don't push), and list which `work/` files are no longer useful. Until then keep going.
