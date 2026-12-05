# Crackdown (Xbox 360) 1:1 decompilation
Faithful C++ decompilation of retail `Default.xex` incl. static Xbox libs; a later Windows port must not influence the code. `functions.csv` status: `todo` -> `functional` (same behaviour/layout/calls/control flow, real names/types where evidence exists, compiles in `build.py`) -> `matched` (only when `build.py` says MATCH; never edit tools to change what they report). Builds/PDB/Ghidra/tools: `docs/REFERENCE.md` (grep, read only the needed part).

## Functional pass: functionality over bytes
- Max ONE build try per function on bytes, then register and move on. Fix only regressions and 1-3 word diffs; `matched` must not drop.
- **Pace: 15-30 functions/session.** Research stops at ~3 tool calls per function (a module's owner/file names count once per module). Needs an unwritten sub-module or unknown type: one-line HANDOFF blocker, take the next function.

## Hard rules
- **Never fix original bugs**: keep, mark `// ORIGINAL BUG: <what>`.
- XDK 2.0.4802 in `xdk/` (user-supplied, gitignored; never download XDK parts). Retail = `/Ox /GL` + `link /LTCG`, `-D_XBOX -DNDEBUG -D_SECURE_SCL=0 /Gy`, no `/EHsc` (`tools/xdkenv.py`).
- **Commit only when told to stop; never push.** `git status` first; commit only src, `tools/*.py`, `tools/ghidra_scripts/`, docs, functions.csv, README, HANDOFF, `.claude/CLAUDE.md`, `.trail/learnings/`; never binaries, `orig/`, `ghidra/`, `work/`, `build/`, `source_paths.txt`. Author `gamerscruffy <gamerscruffy@users.noreply.github.com>`.
- Friend's CD2 decomp (path in REFERENCE) is read-only; its matched shared code may seed ours, but ours must still MATCH here.
- **Never leave the build broken**: compile the file or revert/record the function in HANDOFF.

## Code organisation
- **One source file per original file/class**, original path layout (`source_paths.txt`, Burn PDB via `tools/pdb_modules.py`, `Class::Method` strings). Functions go in the file owning their address range, address order, one namespace block, includes on top.
- **No grab-bag/staging files** (`HandSmall<N>.cpp`, `Misc*.cpp`, `LinearFuncs*.cpp`, grouping by shape/address range, random `todo` sampling). Existing ones are legacy debt: don't add; migrate functions out when their owner is worked on.
- **Real names only**. Unknown after research (xref, protomap, `pdb_modules.py`, callers, `source_paths.txt` names of the area) -> leave `todo`; no `Fn_<addr>`-style names. Placeholder only if the module is known and the name a documented guess marked `// PROVISIONAL name`; renaming one without new evidence is evasion.
- **Evidence order**: retail (strings, script-registered names, vtable slots, callers) > CD2 decomp (same engine, later build; verify against retail) > prototype builds > Burn/`orig/pdb_refs` (layouts often differ; match virtuals by behaviour, not slot number) > Ghidra names. Reference builds are evidence for names/layouts, never for a match.
- **Ownership**: a function whose `this` doesn't fit its file's class belongs to another class. A function in a vtable is `virtual`, in that slot, in the table's class; one in several tables belongs to their common/secondary base. A vtable slot holding a base's function where retail has another address = a missing override; two names at one address = an override or an identical-body fold.
- **Types**: each type defined once in its header, same `class`/`struct` keyword everywhere; search `src/` before adding one. Globals declared once in their header (no `extern` variables in a `.cpp`). Unknown ranges inside a modelled class may be filler arrays (`m_Unknown40[0x6A - 0x40]`); never pad a class out to a field offset when its base chain isn't modelled.

## Quality rules
- **Typed members, not offsets**: declare the member (even `m_word50`) and use it by name. No pointer arithmetic to reach memory (`char*` + offset, via `void*`, pointer in an integer, hard-coded addresses). A constant subtracted from a loaded pointer is a base cast: `static_cast` to the real type. Never paste and tidy Ghidra pseudocode. Raw offsets only as stopgaps marked `// TODO typed member`.
- **No fake code**: no dummy/unused/`volatile` locals (a `volatile` member/global needs `// volatile: <evidence>`), empty bodies or bare `;`, `do {} while (0)` outside macros, self-assignments, `+ 0`/`* 1`, no-op casts, layout-shifting or `pad` members/virtuals. Would the original team have typed this line? If bytes force an odd construct, explain it with `// RULE-EXCEPTION: <reason>`, never as cover for fake code.
- **Assembly is not source**: no inline asm, `__emit`, `__declspec(naked)`/`allocate`, `#line`, or `#pragma` other than `pack`/`warning`/`once`.
- **Nothing from the game committed** (no retail bytes or disassembly). Never edit `src/middleware/` to raise a match.
- **Don't distort correct source to raise a score**: fix a wrong field offset in the header, not the function.
- Compiler quirks: `docs/REFERENCE.md` / `.trail` learnings; read before a module's first function.

## Workflow
1. Triage: `tools/todo.py LO HI` (a module's todo functions), `python -I tools/fn.py 0xADDR... --no-code` (row, proto, strings, callers/callees). Pull C/asm (`fn.py` default, `--asm`, `--full`) only for the function about to be written, through `head -80`; `tools/stub.py ADDR=Name ... > work/stub.txt` dumps Ghidra C as comment stubs.
2. `python -I tools/compile_one.py <file.cpp>`. Layout check: temporary `typedef char chk[(expr) == 0xNN ? 1 : -1];`, remove after.
3. `python work/reg.py ADDR=Name ...` sets functional + name.
4. ONE `build.py --all --update` per batch, in the background (minutes; don't poll), then `tail -3`. `build.py --fn <Name> --diff | head -40` (left = ours, right = retail).
5. End: build green, HANDOFF.md (<=10 lines), README progress, commit.

## Context budget
- Never cat logs/`functions.csv`/maps/`build/`: grep (`tools/logsum.py <log>`). No `grep -r`/`du` on `build/`, `orig/`, `ghidra/`, `work/`.
- Searches that should also cover the CD2 decomp: `python -I tools/tsearch.py grep|ask ...` (both trail indexes), scoped with `--in <dir>/`. No bare `trail build` outside `Decomp/`, `Decomp\orig\pdb_refs\burn\Burn\Main\Source\Code`, or `../cd2_decomp` (never from the parent folder).
- No pdb class dumps without `grep`/`head`; scripts print only matching rows; REFERENCE by `grep -n` + small ranges.
