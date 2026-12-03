# Crackdown (Xbox 360) 1:1 decompilation
Faithful C++ decompilation of retail `Default.xex` incl. static Xbox libs; a later Windows port must not influence the code. `functions.csv` status: `todo` -> `functional` (same behaviour/layout) -> `matched` (byte-identical, only when `tools/build.py` says MATCH). Builds/PDB/Ghidra/tools: `docs/REFERENCE.md` (grep, read only the needed part).

## FUNCTIONAL PASS: functionality over bytes
- Turn `todo` into `functional` everywhere; byte pass later. Max ONE build try per function on bytes: if it compiles and behaviour/layout/calls/control flow are right, register and move on (one-line HANDOFF blocker only if non-obvious).
- `functional` also needs real names/types where evidence exists, compiles in `build.py`, `matched` must not drop (check totals); always `--update`.
- **Pace: 15-30 functions/session.** Loop: `fn.py` -> write -> `compile_one.py` -> `reg.py`; ONE `build.py --update` per batch; fix only regressions and 1-3 word diffs. `tools/todo.py LO HI` lists a module's todo functions; `tools/stub.py ADDR=Name ... > work/stub.txt` dumps Ghidra C as comment stubs.
- Needs an unwritten sub-module or unknown type: note it in HANDOFF, take the next function. Research stops at ~3 tool calls per function (a module's owner/file names count once per module, not per function).

## Hard rules
- **Never fix original bugs**: keep, mark `// ORIGINAL BUG: <what>`.
- XDK 2.0.4802 in `xdk/` (user-supplied, gitignored; never download XDK parts). Retail = `/Ox /GL` + `link /LTCG`, `-D_XBOX -DNDEBUG -D_SECURE_SCL=0 /Gy`, no `/EHsc` (`tools/xdkenv.py`).
- **Commit only when told to stop; never push.** Commit only src, `tools/*.py`, `tools/ghidra_scripts/`, docs, functions.csv, README, HANDOFF, `.claude/CLAUDE.md`, `.trail/learnings/`; never binaries, `orig/`, `ghidra/`, `work/`, `build/`, `source_paths.txt`. `git status` first. Author `gamerscruffy <gamerscruffy@users.noreply.github.com>` (hooks enforce); keep the user's email private.
- Friend's CD2 decomp (path in REFERENCE) is read-only; its matched shared code may seed ours and its names/layouts are evidence (see Evidence order), but ours must still MATCH here.

## Code organisation (overrides "go fast")
- **One source file per original file/class**, original path layout (`source_paths.txt`, Burn PDB via `tools/pdb_modules.py`, `Class::Method` strings). Per module: pick, list its functions in HANDOFF, write the real file. Place functions in the file owning their address range, address order, one namespace block, includes on top.
- **No grab-bag/staging files** (`HandSmall<N>.cpp`, `Misc*.cpp`, `LinearFuncs*.cpp`; no grouping by shape/address range/sampling, no random `todo` sampling). Existing ones are legacy debt: don't add; migrate functions into real modules when their owner is worked on.
- **Real names only** (retail strings, CD2 decomp, prototype builds, PDB). Unknown: research (xref, protomap, `pdb_modules.py`, callers, `source_paths.txt` file names of the area); still unknown -> leave `todo`, no `Fn_<addr>`/`CallWithLookup8`. Placeholder only if the module is known and the name a documented guess marked `// PROVISIONAL name`. Renaming a placeholder without new evidence is evasion.
- **Evidence order**: retail itself (strings, script-registered names, vtable slots, callers) > CD2 decomp (same engine, later build: strongest for shared engine code; verify each name/layout against retail) > prototype builds > Burn/`orig/pdb_refs` (layouts and offsets often differ: verify each against retail; match virtuals by behaviour, not slot number) > Ghidra names (hand-assigned, may be wrong). Reference builds are evidence for names/layouts, never for a match.
- **Ownership**: a function whose `this` doesn't fit its file's class is another class's code (name it after that class). A function in a vtable is `virtual`, in that slot, in the class owning the table; one in several tables belongs to their common/secondary base. A vtable slot holding a base's function where retail has another address = a missing override; two names at one address = an override or an identical-body fold.
- **Types**: each type defined once in its header, with the same `class`/`struct` keyword everywhere; search `src/` before adding one. Globals declared once in their header (no `extern` variables in a `.cpp`). Unknown byte ranges inside a modelled class may be filler arrays (`m_Unknown40[0x6A - 0x40]`); never pad a class out to a field offset when its base chain isn't modelled: the field belongs to a base, so wait.
## Quality rules (from CD2's AGENTS.md)
- **Only tool output is evidence**: report `matched`/`functional` only as `build.py` shows; never edit tools to change what they report.
- **Typed members, not offsets**: declare the member (even `m_word50`) with evidence and use it by name. No pointer arithmetic to reach memory: no `char*` + offset (also not spread over statements or via `void*`), no pointer kept in an integer, no hard-coded addresses, no member typed `char*` just to offset it. A constant subtracted from a loaded pointer is a base cast: use `static_cast` with the real type. Never paste and tidy Ghidra pseudocode. Raw offsets only in `todo`->`functional` stopgaps marked `// TODO typed member`.
- **No fake code**: no dummy/unused locals, `volatile` locals (a `volatile` member/global needs `// volatile: <evidence>`), empty `if`/`else` bodies or bare `;`, `do {} while (0)` outside macros, self-assignments, `+ 0`/`* 1`, no-op casts, members invented only to shift the layout, `pad`/`dummy` virtuals. Ask of every line: would the original team have typed this? Matching bytes from code nobody would write is a fake match. If bytes force an odd construct (`__forceinline`, `memset`, odd order), explain beside it `// RULE-EXCEPTION: <reason>`; never as cover for fake code.
- **Assembly is not source**: no inline asm, `__emit`, `__declspec(naked)`/`allocate`, `#line`, or `#pragma` other than `pack`/`warning`/`once`.
- **Nothing from the game committed**: no retail bytes or disassembly in committed files. Never edit third-party library source (`src/middleware/`) to raise a match.
- **Don't distort correct source to raise a score**: an improvement that doesn't reproduce what retail does isn't progress. Fix a wrong field offset in the header, not the function.
- Compiler quirks: `docs/REFERENCE.md` / `.trail` learnings; read before a module's first function.
- **Never leave the build broken**: compile the file or revert/record the function in HANDOFF.

## Workflow
1. `python -I tools/fn.py 0xADDR...` (row, proto, strings, callers/callees, condensed Ghidra C; `--asm`, `--full` raw, `--no-code`). Batch small functions, large ones singly.
2. `python -I tools/compile_one.py <file.cpp>` before any full build. Layout check: temporary `typedef char chk[(expr) == 0xNN ? 1 : -1];`, remove after.
3. `build.py --fn <Name> --diff` (left = ours, right = retail); plain run = totals + 10 closest misses; `--all`; `--update` sets `matched`. Full builds take minutes: background, don't poll.
4. `python work/reg.py ADDR=Name ...` sets functional + name.
5. Never cat logs/`functions.csv`/maps/`build/`: grep (`tools/logsum.py <log>`). No `grep -r`/`du` on `build/`, `orig/`, `ghidra/`, `work/`. No bare `trail build` outside `Decomp/` or `../cd2_decomp` (never from the parent folder: it walks the whole tree). Searches that should also cover the CD2 decomp: `python -I tools/tsearch.py grep|ask ...` (both trail indexes in one call; REFERENCE, "trail has two indexes"). Always use this too.
6. End: build green, HANDOFF.md (<=10 lines), README progress, commit.

## Context budget
- **Short sessions**: every call re-reads the whole context (past sessions averaged ~165k tokens per call). After one module or ~15 functions, or once context passes ~120k, finish the batch, write HANDOFF and tell the user to start a fresh session; never run on toward the window limit.
- Triage with `todo.py` + `fn.py --no-code` (size, callers, strings); pull full C/asm only for the function about to be written, piped through `head -80`. Never dump functions "to look": unwritten dumps stay in context for good.
- Never `Read`/`cat`/`sed` whole files (`trail skeleton` + offset/limit); no pdb class dumps without `grep`/`head`; scope `trail grep` with `--in <dir>/`; scripts print only matching rows. Read HANDOFF and this file once, REFERENCE by `grep -n` + small ranges.
- Tail/head build output (`tail -3`, `--diff | head -40`); never pipe `trail` through `head`/`tail`. Summarise output in one line; `--no-code` when only names/callers matter. Batch independent calls.