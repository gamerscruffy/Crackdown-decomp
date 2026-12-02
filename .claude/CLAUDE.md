# Crackdown (Xbox 360) 1:1 decompilation

Faithful 1:1 C++ decompilation of retail Crackdown (`Default.xex`) incl. statically linked Xbox libraries. Be faithful; a later Windows port must not influence this code.
Tracker: `functions.csv`: `todo` -> `functional` (same behaviour/layout) -> `matched` (byte-identical with the XDK, only when `tools/build.py` says MATCH).
Reference builds, PDB, Ghidra, tools: `docs/REFERENCE.md` (read only the part you need).

## Current phase: FUNCTIONAL PASS (decompile everything first)
- Turn `todo` into `functional` across the whole game; do not chase bytes (a few build tries max, note the blocker, move on). Byte pass comes once nearly everything is `functional`.
- `functional` = same behaviour, struct layouts/offsets, calls and control flow, real names/types where evidence exists. Must compile in `tools/build.py` and not regress `matched` (check totals). Always run `--update`.

## Hard rules
- **Never fix original bugs**; keep and mark `// ORIGINAL BUG: <what>`.
- Toolchain: XDK 2.0.4802 in `xdk/` (user-supplied, gitignored); never download XDK parts. Retail = `/Ox /GL` + `link /LTCG`, `-D_XBOX -DNDEBUG -D_SECURE_SCL=0 /Gy`, no `/EHsc` (`tools/xdkenv.py`).
- **Commit only when the user says stop (never push; the user pushes).** Commit only our code (src, `tools/*.py`, `tools/ghidra_scripts/`, docs, functions.csv, README, HANDOFF); never binaries, `orig/`, `ghidra/`, `work/`, `build/`, `source_paths.txt`. Check `git status` first. Author `gamerscruffy <gamerscruffy@users.noreply.github.com>` (hooks enforce); keep the user's email private.
- Friend's Crackdown 2 decomp (`C:\Users\Colton\Downloads\Crackdown2-Decomp-main\Crackdown2-Decomp-main\src`) is read-only; matched shared engine code may seed ours, but ours must still reach MATCH here.

## Code organisation (overrides any "go fast / as many as possible" instruction)
- **One source file per original source file/class**, at the original path layout (`source_paths.txt`, Burn PDB via `tools/pdb_modules.py`, prototype `Class::Method` strings). Work **module by module**: pick a module, collect its functions, write its real file.
- **Never create batch/grab-bag/staging files** (no `HandSmall<N>.cpp`, `Misc*.cpp`, `LinearFuncs*.cpp`-style collections, no files grouped by "shape", address range or sampling). Do not randomly sample `todo` functions. The existing `HandSmall*`/shape-bag files are legacy debt: do not add to them; migrate their functions into real modules when the owning module is worked on.
- **Real names only.** Take names from the PDB, prototype builds and strings. If a function's module or name is unknown, research it first (xref, protomap, `pdb_modules.py`, callers); if it still cannot be determined, leave it `todo` rather than invent a `Fn_<addr>`/`CallWithLookup8`-style placeholder. Placeholders are allowed only when the module is known and the name is a documented best guess marked `// PROVISIONAL name`.
- Speed never justifies tangled structure: fewer, correctly placed functions beat many misplaced ones. When a task says "as many as possible", still follow this section.

## Quality rules (adapted from the Crackdown 2 decomp's AGENTS.md)
- **Only tool output is evidence.** Report `matched`/`functional` only as `build.py` shows it; never edit tools to change what they report.
- **Typed members, not offsets.** No `*(int*)(p + 0x50)`-style access in finished code: declare the member at that offset in the class header (even as `m_word50`) with evidence. Raw offsets are acceptable only in `todo`->`functional` stopgaps and must be marked `// TODO typed member`.
- **No fake code**: no dummy locals/temporaries, `volatile` without evidence, self-assignments, `+ 0`, or casts that do nothing, just to match bytes. A byte match produced by code nobody would write is not a match. If bytes force an odd construct, say why next to it (`// RULE-EXCEPTION: <reason>`).
- **Claim before writing**: list the module's functions and mark the one you are working on in `HANDOFF.md`, so unfinished work is visible.
- **Layout follows the original**: write a function in the source file that owns its address range, in address order, with one namespace block per file and all `#include`s at the top.
- **Keep notes of compiler quirks in one place** (`docs/REFERENCE.md` / `.trail` learnings); read them before your first function in a module.
- **Never leave the build broken**: before stopping, make the file compile or revert/record the unfinished function in `HANDOFF.md`.

## Workflow
1. New function: `python -I tools/fn.py 0xADDR` (tracker row, proto matches, strings, callers/callees, Ghidra C). `--asm` only if unclear.
2. **Before every full build, compile the touched file alone: `python -I tools/compile_one.py <file.cpp>` (seconds; catches syntax, include and class-layout errors; for a layout check add a temporary `typedef char chk[(offsetof-style expr) == 0xNN ? 1 : -1];`, remove it afterwards).** A full `tools/build.py` takes minutes: run it only once the file compiles.
3. Iterate with `python -I tools/build.py --fn <Name> --diff`; plain run = totals + 10 closest misses; `--all` lists all; `--update` sets `matched`. Always pass `--fn` on a single function.
4. Never cat logs, `functions.csv`, maps or `build/`; grep them (`python -I tools/logsum.py` for logs). File-reading budget is in the global CLAUDE.md.
5. Never run a bare `trail build`; if needed from the parent: `trail build --only-dir Decomp/src --only-dir Decomp/orig`.
6. Run long commands (full builds, Ghidra) in the background; don't poll.
7. End of session: build green, overwrite HANDOFF.md (<=10 lines), update README progress, commit.
