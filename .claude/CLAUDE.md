# Crackdown (Xbox 360) 1:1 decompilation
Faithful C++ decompilation of retail `Default.xex` incl. static Xbox libs; a later Windows port must not influence the code. `functions.csv` status: `todo` -> `functional` (same behaviour/layout) -> `matched` (byte-identical, only when `tools/build.py` says MATCH). Builds/PDB/Ghidra/tools: `docs/REFERENCE.md` (grep, read only the needed part).

## FUNCTIONAL PASS: functionality over bytes
- Turn `todo` into `functional` everywhere; byte pass later. Max ONE build try per function on bytes: if it compiles and behaviour/layout/calls/control flow are right, register and move on (one-line blocker in HANDOFF only if non-obvious).
- `functional` also needs real names/types where evidence exists, compiles in `build.py`, `matched` must not drop (check totals); always `--update`.
- **Pace: 15-30 functions/session.** Loop: `fn.py` -> write -> `compile_one.py` -> `reg.py`; ONE `build.py --all` per batch; fix only regressions and 1-3 word diffs. `tools/todo.py LO HI` lists a module's todo functions; `tools/stub.py ADDR=Name ... > work/stub.txt` dumps condensed Ghidra C as comment stubs for small functions.
- Needs an unwritten sub-module or unknown type: note it in HANDOFF, take the next function. Research stops at ~3 tool calls per function.

## Hard rules
- **Never fix original bugs**: keep, mark `// ORIGINAL BUG: <what>`.
- XDK 2.0.4802 in `xdk/` (user-supplied, gitignored; never download XDK parts). Retail = `/Ox /GL` + `link /LTCG`, `-D_XBOX -DNDEBUG -D_SECURE_SCL=0 /Gy`, no `/EHsc` (`tools/xdkenv.py`).
- **Commit only when told to stop; never push.** Commit only src, `tools/*.py`, `tools/ghidra_scripts/`, docs, functions.csv, README, HANDOFF; never binaries, `orig/`, `ghidra/`, `work/`, `build/`, `source_paths.txt`. `git status` first. Author `gamerscruffy <gamerscruffy@users.noreply.github.com>` (hooks enforce); keep the user's email private.
- Friend's CD2 decomp (path in REFERENCE) is read-only; its matched shared code may seed ours, which must still MATCH here.

## Code organisation (overrides "go fast")
- **One source file per original file/class**, original path layout (`source_paths.txt`, Burn PDB via `tools/pdb_modules.py`, `Class::Method` strings). Per module: pick, list its functions in HANDOFF, write the real file. Place functions in the file owning their address range, address order, one namespace block, includes on top.
- **No grab-bag/staging files** (`HandSmall<N>.cpp`, `Misc*.cpp`, `LinearFuncs*.cpp`; no grouping by shape/address range/sampling, no random `todo` sampling). Existing ones are legacy debt: don't add; migrate functions into real modules when their owner is worked on.
- **Real names only** (PDB, prototype builds, strings). Unknown: research (xref, protomap, `pdb_modules.py`, callers); still unknown -> leave `todo`, no `Fn_<addr>`/`CallWithLookup8`. Placeholder only if the module is known and the name a documented guess marked `// PROVISIONAL name`.
- Fewer correctly placed functions beat many misplaced ones.

## Quality rules (from CD2's AGENTS.md)
- **Only tool output is evidence**: report `matched`/`functional` only as `build.py` shows; never edit tools to change what they report.
- **Typed members, not offsets**: no `*(int*)(p + 0x50)` in finished code; declare the member (even `m_word50`) with evidence. Raw offsets only in `todo`->`functional` stopgaps marked `// TODO typed member`.
- **No fake code**: no dummy locals, unevidenced `volatile`, self-assignments, `+ 0`, no-op casts to match bytes; if bytes force an odd construct, explain beside it `// RULE-EXCEPTION: <reason>`.
- Compiler quirks: `docs/REFERENCE.md` / `.trail` learnings; read before a module's first function.
- **Never leave the build broken**: compile the file or revert/record the function in HANDOFF.

## Workflow
1. `python -I tools/fn.py 0xADDR...` (row, proto, strings, callers/callees, condensed Ghidra C; `--asm`, `--full` raw, `--no-code`). Several small functions per call is fine, large ones singly.
2. `python -I tools/compile_one.py <file.cpp>` before any full build. Layout check: temporary `typedef char chk[(expr) == 0xNN ? 1 : -1];`, remove after.
3. `build.py --fn <Name> --diff` (left = ours, right = retail); plain run = totals + 10 closest misses; `--all`; `--update` sets `matched`. Full builds take minutes: background, don't poll.
4. `python work/reg.py ADDR=Name ...` sets functional + name.
5. Never cat logs/`functions.csv`/maps/`build/`: grep (`tools/logsum.py <log>`). No `grep -r`/`du` on `build/`, `orig/`, `ghidra/`, `work/`. No bare `trail build`; from parent: `trail build --only-dir Decomp/src --only-dir Decomp/orig`.
6. End: build green, HANDOFF.md (<=10 lines), README progress, commit.

## Context budget
- Never `Read` whole files (`trail skeleton` + offset/limit); read HANDOFF and this file once, REFERENCE by `grep -n` + small ranges. Don't repeat known facts or tools.
- Tail/head builds (`tail -3`, `--diff | head -40`), never `trail`. Summarise output in one line; `--no-code` when only names/callers matter. Batch independent calls.
- At large context, finish the function, update HANDOFF, stop cleanly.
