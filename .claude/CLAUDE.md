# Crackdown (Xbox 360) 1:1 decompilation

Faithful 1:1 C++ decompilation of retail Crackdown (`Default.xex`) incl. statically linked Xbox libs; a later Windows port must not influence the code.
Tracker `functions.csv`: `todo` -> `functional` (same behaviour/layout) -> `matched` (byte-identical with the XDK; only when `tools/build.py` says MATCH).
Reference builds, PDB, Ghidra, tools: `docs/REFERENCE.md` (read only the part needed).

## Phase: FUNCTIONAL PASS (decompile everything first)
- Turn `todo` into `functional` everywhere; don't chase bytes (few build tries, note blocker, move on). Byte pass comes once nearly all is `functional`.
- `functional` = same behaviour, struct layouts/offsets, calls, control flow, real names/types where evidence exists; compiles in `tools/build.py`, `matched` must not regress (check totals). Always `--update`.

## Hard rules
- **Never fix original bugs**: keep and mark `// ORIGINAL BUG: <what>`.
- Toolchain: XDK 2.0.4802 in `xdk/` (user-supplied, gitignored; never download XDK parts). Retail = `/Ox /GL` + `link /LTCG`, `-D_XBOX -DNDEBUG -D_SECURE_SCL=0 /Gy`, no `/EHsc` (`tools/xdkenv.py`).
- **Commit only when the user says stop; never push.** Commit only our code (src, `tools/*.py`, `tools/ghidra_scripts/`, docs, functions.csv, README, HANDOFF); never binaries, `orig/`, `ghidra/`, `work/`, `build/`, `source_paths.txt`. `git status` first. Author `gamerscruffy <gamerscruffy@users.noreply.github.com>` (hooks enforce); keep user's email private.
- Friend's CD2 decomp (path in `docs/REFERENCE.md`) is read-only; matched shared code may seed ours, which must still reach MATCH here.

## Code organisation (overrides any "go fast / as many as possible")
- **One source file per original file/class**, original path layout (`source_paths.txt`, Burn PDB via `tools/pdb_modules.py`, prototype `Class::Method` strings). Work module by module: pick one, collect its functions, write its real file.
- **No batch/grab-bag/staging files** (`HandSmall<N>.cpp`, `Misc*.cpp`, `LinearFuncs*.cpp`-style, grouped by shape/address range/sampling); no random sampling of `todo`. Existing `HandSmall*`/shape-bag files are legacy debt: don't add; migrate functions into real modules when their owner is worked on.
- **Real names only** (PDB, prototype builds, strings). Unknown module/name: research first (xref, protomap, `pdb_modules.py`, callers); still unknown -> leave `todo`, no `Fn_<addr>`/`CallWithLookup8` placeholders. Placeholder only when module is known and the name a documented best guess marked `// PROVISIONAL name`.
- Fewer, correctly placed functions beat many misplaced ones.

## Quality rules (adapted from the Crackdown 2 decomp's AGENTS.md)
- **Only tool output is evidence**: report `matched`/`functional` only as `build.py` shows; never edit tools to change what they report.
- **Typed members, not offsets**: no `*(int*)(p + 0x50)` in finished code; declare the member in the class header (even `m_word50`) with evidence. Raw offsets only in `todo`->`functional` stopgaps, marked `// TODO typed member`.
- **No fake code**: no dummy locals/temporaries, unevidenced `volatile`, self-assignments, `+ 0`, no-op casts just to match bytes. A match from code nobody would write isn't a match; if bytes force an odd construct, say why beside it (`// RULE-EXCEPTION: <reason>`).
- **Claim before writing**: list the module's functions and mark the current one in `HANDOFF.md`.
- **Layout follows original**: a function goes in the file owning its address range, in address order, one namespace block per file, all `#include`s on top.
- Compiler-quirk notes live in one place (`docs/REFERENCE.md` / `.trail` learnings); read before your first function in a module.
- **Never leave the build broken**: before stopping make the file compile or revert/record the unfinished function in `HANDOFF.md`.

## Workflow
1. `python -I tools/fn.py 0xADDR` (row, proto matches, strings, callers/callees, Ghidra C; `--asm` only if unclear). One function at a time: its output is large.
2. Before any full build compile the touched file alone: `python -I tools/compile_one.py <file.cpp>` (seconds; syntax/include/layout; layout check: temporary `typedef char chk[(offsetof-style expr) == 0xNN ? 1 : -1];`, remove afterwards). Full `build.py` takes minutes: only once the file compiles.
3. `python -I tools/build.py --fn <Name> --diff` per function (always `--fn` for one); plain run = totals + 10 closest misses; `--all` lists all; `--update` sets `matched`.
4. Never cat logs, `functions.csv`, maps or `build/`; grep them (`python -I tools/logsum.py <log>` summarises a build log). File-reading budget is in the global CLAUDE.md. Register new rows with `python work/reg.py ADDR=Name ...` (sets functional + name).
5. Never run bare `trail build`; from the parent: `trail build --only-dir Decomp/src --only-dir Decomp/orig`.
6. Long commands (full builds, Ghidra) in the background; don't poll. Never `grep -r`/`du` over `build/`, `orig/`, `ghidra/`, `work/` (minutes).
7. End of session: build green, overwrite HANDOFF.md (<=10 lines), update README progress, commit.
