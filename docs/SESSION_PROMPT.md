# Session prompt (paste at the start of a session)

Continue the Crackdown decompilation, module by module.

**Start:** read `HANDOFF.md`, `.claude/CLAUDE.md` (especially "Code organisation") and only the part of `docs/REFERENCE.md` you need.

**Goal this session:** finish ONE module (or one class/source file) completely, then start the next. A module is done when every function in its original source file is written in that one file, uses real names and real types, compiles in `tools/build.py`, and the matched total has not dropped. Quality and structure beat function count: ten correctly placed, correctly named functions are worth more than a hundred misplaced ones.

**How to choose the module:** take the next module in the plan in `HANDOFF.md` (or, if none, pick one with clear evidence: a source path in `source_paths.txt`, a class in the Burn PDB via `tools/pdb_modules.py`, `Class::Method` strings in the 2006 Release build). Write its function list into `HANDOFF.md` before coding.

**Naming and placement (hard rules):**
- Real names only, from the PDB, prototype builds, strings and callers. No made-up names, no `Fn_<addr>` placeholders. If a function's name or owner cannot be found after real research, leave it `todo` and note why in `HANDOFF.md`. Do not invent a name to move faster.
- No batch, staging, grab-bag or shape-grouped files. Never randomly sample `todo` functions. Do not add to legacy `HandSmall*` files; when you work a module, migrate its functions out of them and remove them from the legacy file (only with the build total unchanged).
- Keep a class's members, vtable slots and layouts in its header with evidence; reuse headers that already exist.

**Evidence and honesty:**
- Only `tools/build.py` output counts: `functional` = compiles with same behaviour and layout; `matched` = MATCH reported. Never claim more than the tool printed.
- Never fix original bugs (mark `// ORIGINAL BUG:`). No fake code just to match bytes (no dummy locals, no pointer-arithmetic offsets where a typed member exists).
- Spend at most a few build iterations per function on bytes; record the blocker in a comment and move on.

**Tools you should use:** `tools/fn.py` for a function's context, `build.py --fn X --diff` while iterating, `tools/pdb_types.py` and `tools/pdb_modules.py` for names/layouts, the advisor for tricky layout or control-flow questions, `trail ask/grep` before reading source.

**When I say stop:** finish the current function so the build is green (or revert it), write what you were in the middle of and the next steps (module, remaining functions, blockers) in `HANDOFF.md` (at most 10 lines), update the README progress, commit (author per `CLAUDE.md`), and tell me which scratch files under `work/` are no longer useful. Do not push.

Until I say stop, keep working through modules; do not stop early.
