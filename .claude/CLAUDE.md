# Crackdown (Xbox 360) 1:1 Decompilation
Target: Faithful C++ decompilation of retail `Default.xex` (incl. static Xbox libs); ignore later Windows port traits.
Tracker: `functions.csv` (`todo` -> `functional` [same behavior/layout/calls/control flow, real names/types where evidenced, builds in `build.py`] -> `matched` [only when `build.py` outputs `MATCH`; never edit tools]).
Reference: `docs/REFERENCE.md` (`grep -n` + narrow line ranges only).

## Functional Pass Rules
- **Research cap:** Stop at ~3 tool calls per function (module owner/file lookups count once per module). If blocked by an unmodeled sub-module or unknown type, log one line in `docs/BLOCKED.md` and take the next function. Defer functions >600 B to the end of the family; do small ones first.
- **One family per session:** Work only the family of similar functions that `HANDOFF.md` names, using its recipe (one example done, build command). Once the pattern is set, template the rest of the family; write 8-10 functions per compile/reg/build cycle. At wrap-up, record the next family and its recipe there; this takes priority over detail trimmed to fit the line limit.

## Hard Rules
- **Preserve original bugs:** Never fix bugs; mark each with `// ORIGINAL BUG: <what>`.
- **Build environment:** User-supplied XDK 2.0.4802 in `xdk/` (gitignored; never download XDK parts). Retail flags: `/Ox /GL` + `link /LTCG`, `-D_XBOX -DNDEBUG -D_SECURE_SCL=0 /Gy`, no `/EHsc` (`tools/xdkenv.py`).
- **Read-only & Git:** Friend's CD2 decomp (`E:\downloads\crackdown\cd2_decomp`) is strictly read-only (matched shared code may seed ours, but must still `MATCH` retail here). Never leave the build broken (compile or revert/log in `docs/BLOCKED.md`). Commit only when told to stop; never push (whitelist/author in `docs/REFERENCE.md`).

## Context & Output Guardrails
- **Large files/dirs:** Never read whole `functions.csv`, `build/cd.map`, PDB dumps or logs; never recurse into `build/`, `orig/`, `ghidra/`, `work/`.
- **Project tools:** `fn.py --no-code` to triage; `fn.py` (C) or `tools/dis.py 0xADDR [N] [--calls]` (retail asm, not `ppcdis.exe`) only for the function being written; `tools/comdat_map.py <Class>` instead of grepping mangled names; `work/runbuild.py --fn <Name> --diff` (left = ours).
- **Bulk dumps:** batch stubs (`tools/stub.py ... > work/stub.txt`) and large symbol queries go to `work/`.
- **Jeff:** `python -I tools/jeff.py split|compare|missing LO HI` (Xbox 360 splitter, used alongside Ghidra) is for function boundaries and symbols only; it has no C output, so keep using `fn.py`/`dis.py` for code. Its `fn_ADDR` names are placeholders, never evidence. `work/jeff/cfg/symbols.txt` is 80k+ lines: `grep -n` one address, never read it whole. Setup and caveats: `grep -n Jeff docs/REFERENCE.md`.
- **Search:** `python -I tools/tsearch.py grep|ask ... --in <dir>/` is this project's trail wrapper (also covers `cd2_decomp`). Never run bare `trail build` from the parent folder.
- **Session start:** `HANDOFF.md` is the only orientation. Don't open tool sources (`work/*.py`, `tools/*.py`), `docs/REFERENCE.md` beyond a `grep -n` hit, or `.trail/learnings/*.md`; run a tool's `-h` only if its usage is unknown.
- **Disassembly:** `tools/dis.py 0xADDR N` with N sized to the function (from `fn.py --no-code`); one function per call, never loops over several addresses.

## Code Organisation & Standards
- **ABSOLUTE RULE - owner file only (no exceptions, no "for now", not overridable by a /goal or by speed):** A function is written ONLY into the source file of its evidenced owner class/file. Never write a function into a file just because its address is near, because a sibling lives there, or because it is convenient; a file named for class X may contain only members of X (and its address-neighbour statics proven to belong to X's source file). If the owner file does not exist, create it under the original path (`source_paths.txt`/`pdb_modules.py`/`Class::Method` strings). If the owner is not evidenced, leave the function `todo` and log it in `docs/BLOCKED.md`; do NOT park it in any other file. Before writing, state the owner file and its evidence; before committing, check no file contains foreign-class prefixes (e.g. `AI_cStateMachine2_*` in `cBaseActionIF.cpp`). A violation must be reverted/migrated immediately, never merged "temporarily".
- **File layout:** One source file per original class/file matching original paths (`source_paths.txt`, Burn PDB via `tools/pdb_modules.py`, `Class::Method` strings). Place functions in address order inside one namespace block, includes at top. Never create grab-bag files or sample random `todo` functions. **Migrate-only files:** `docs/MIGRATE_ONLY.txt` lists every grab-bag/invented-name file (HandSmall*, LinearFuncs*, Misc*, ScriptGlue, *DeletingDtors, etc.); NEVER add to them, only migrate functions out when touching the owner class. **Migrate, don't append:** never add new functions to any file on that list; move existing functions out into their real owner file (find it via `source_paths.txt`, `tools/pdb_modules.py`, `Class::Method` strings) and put new functions there. When migrating, delete the function (and any now-unused externs/types) from the original file in the same change so no duplicate definitions remain. If no owner file is evidenced, leave the function `todo` and log it in `docs/BLOCKED.md`. Files on the migrate-only list: never polish or near-miss-fix functions in them (ignore them in `work/near24.txt` and closest-miss lists); spend effort on real named functions in their owner class files.
- **Naming & evidence:** Real names only; leave unknown functions `todo` (no `Fn_<addr>`). Use `// PROVISIONAL name` only when the module is known and evidence is documented; never rename a placeholder without new evidence.
- **Evidence hierarchy:** Retail (strings, script names, vtable slots, callers) > CD2 decomp (verify against retail) > prototype builds > Burn/`orig/pdb_refs` (match virtuals by behavior, not slot) > Ghidra names. Reference builds inform names/layouts, never matches.
- **Ownership & types:** Mismatched `this` belongs to another class. Vtable entries are `virtual` in that slot on the table's class (or common/secondary base if in multiple tables). Two names at one address = override or identical-body fold. Define types (`class`/`struct` consistent) and globals once in headers (no `extern` in `.cpp`). Unknown gaps inside a modeled class may use filler arrays (`m_Unknown40[0x6A - 0x40]`); never pad a class to an offset when its base chain isn't modeled. For compiler quirks, `grep -n` `docs/REFERENCE.md` or use `tsearch.py ask` (it surfaces matching learnings).

## Workflow
1. **Triage & fetch:** `tools/todo.py LO HI` -> `fn.py --no-code` -> pull C/asm for one function, or dump batch stubs to `work/stub.txt`.
2. **Compile & verify layout:** `python -I tools/compile_one.py <file.cpp>` once per batch. Take `sub_ADDR` externs from `dis.py --calls` (one arity per address across files; check before redeclaring). Check offsets via temporary `typedef char chk[(expr) == 0xNN ? 1 : -1];` (remove afterward).
3. **Register:** `python work/reg.py ADDR=Name ...` (marks `functional` + name).
4. **Batch link check:** Run ONE `work/runbuild.py --all --update` per batch (background, output to `work/`), then check `tail -3` and `work/runbuild.py --fn <Name> --diff | head -40` (rebuilds on every call; never loop it over names).
5. **Wrap up:** Verify green build, update `HANDOFF.md` and `README.md` progress, then commit (only if stopping).

## When Compacting
- Keep current struct layouts, compiler flags, register conventions, and remaining unmatched functions.
- Drop raw diff outputs, detailed history for functions that are already matched, and other irrelevant info.