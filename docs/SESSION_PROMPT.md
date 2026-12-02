# Session prompt (paste at the start of a session)

Continue the Crackdown decompilation, module by module. Read `HANDOFF.md` and `.claude/CLAUDE.md` first (follow "Code organisation" and "Quality rules"); read `docs/REFERENCE.md` only where needed.

**Goal:** finish ONE module (source file/class) completely, then the next. Done = every function of its original file is written in that one file with real names and types, compiles in `tools/build.py`, and the matched total has not dropped. Structure and correctness beat function count. List the module's functions in `HANDOFF.md` before coding.

**Choosing a module:** next one in the `HANDOFF.md` plan, else one with clear evidence (`source_paths.txt`, Burn PDB via `tools/pdb_modules.py`, `Class::Method` strings in the 2006 Release build).

**Hard rules:**
- Real names only. If a name or owner can't be found after research, leave the function `todo` and note why. Never invent names or `Fn_<addr>` placeholders.
- No batch/staging/grab-bag files, no random sampling of `todo`, nothing new in legacy `HandSmall*` files; migrate their functions out when you work the owning module (build total unchanged).
- Only `build.py` output counts as evidence. No fake code, no original-bug fixes (mark `// ORIGINAL BUG:`).
- A few build iterations per function on bytes at most; record the blocker and move on.
- Extra name/layout references: `orig/pdb_refs/` (PDB dumps of burn, ruffking, skate, skate2, spore; see its README.md, search with `grep -r`).
- Use `tools/fn.py`, `build.py --fn X --diff`, `pdb_types.py`/`pdb_modules.py`, `trail ask/grep`, and the advisor for tricky layout or control flow.

**When I say stop:** make the build green (or revert the unfinished function), write the current module, remaining functions and blockers in `HANDOFF.md` (<=10 lines), update README progress, commit (don't push), and list which `work/` files are no longer useful. Until then, keep going; don't stop early.
