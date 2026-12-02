# Crackdown (Xbox 360) 1:1 decompilation

Faithful 1:1 C++ decompilation of retail Crackdown (`Default.xex`) incl. statically linked Xbox libraries. Be faithful; a later Windows port must not influence this code.
Tracker: `functions.csv`: `todo` -> `functional` (same behaviour/layout) -> `matched` (byte-identical with the XDK, only when `tools/build.py` says MATCH).
Reference builds, PDB, Ghidra, tools, HandSmall batch workflow: `docs/REFERENCE.md` (read only the part you need).

## Current phase: FUNCTIONAL PASS (decompile everything first)
- Turn `todo` into `functional` across the whole game; do not chase bytes (a few build tries max, note the blocker, move on). Byte pass comes once nearly everything is `functional`.
- `functional` = same behaviour, struct layouts/offsets, calls and control flow, real names/types where evidence exists. Must compile in `tools/build.py` and not regress `matched` (check totals). Always run `--update`.

## Hard rules
- **Never fix original bugs**; keep and mark `// ORIGINAL BUG: <what>`.
- Toolchain: XDK 2.0.4802 in `xdk/` (user-supplied, gitignored); never download XDK parts. Retail = `/Ox /GL` + `link /LTCG`, `-D_XBOX -DNDEBUG -D_SECURE_SCL=0 /Gy`, no `/EHsc` (`tools/xdkenv.py`).
- **Commit at the end of every full response; the user pushes.** Commit only our code (src, `tools/*.py`, `tools/ghidra_scripts/`, docs, functions.csv, README, HANDOFF); never binaries, `orig/`, `ghidra/`, `work/`, `build/`, `source_paths.txt`. Check `git status` first. Author `gamerscruffy <gamerscruffy@users.noreply.github.com>` (hooks enforce); keep the user's email private.
- Friend's Crackdown 2 decomp (`C:\Users\Colton\Downloads\Crackdown2-Decomp-main\Crackdown2-Decomp-main\src`) is read-only; matched shared engine code may seed ours, but ours must still reach MATCH here.
- `trail` for src lookups (ask/grep/note/check); one subagent at a time.
- Update README progress every session.

## Workflow
1. New function: `python -I tools/fn.py 0xADDR` (tracker row, proto matches, strings, callers/callees, Ghidra C). `--asm` only if unclear.
2. Iterate with `python -I tools/build.py --fn <Name> --diff`; plain run = totals + 10 closest misses; `--all` lists all; `--update` sets `matched`. Always pass `--fn` on a single function.
3. Never read whole big files: `trail skeleton <file>`, then `Read` with offset/limit (<=120 lines). Never cat logs, `functions.csv`, maps or `build/`; grep them (`python -I tools/logsum.py` for logs).
4. Never run a bare `trail build`; if needed from the parent: `trail build --only-dir Decomp/src --only-dir Decomp/orig`.
5. Run long commands (full builds, Ghidra) in the background; don't poll.
6. End of session: finish, overwrite HANDOFF.md (<=10 lines), commit.
