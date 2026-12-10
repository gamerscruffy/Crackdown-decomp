# Crackdown (Xbox 360) 1:1 Decompilation
Target: Faithful C++ decompilation of retail `Default.xex` (incl. static Xbox libs); ignore later Windows port traits.
Tracker: `functions.csv` (`todo` -> `functional` [same behavior/layout/calls/control flow, real names/types where evidenced, builds in `build.py`] -> `matched` [only when `build.py` outputs `MATCH`; never edit tools]).
Reference: `docs/REFERENCE.md` (`grep -n` + narrow line ranges only).

## Functional Pass Rules
- **Research cap:** Stop at ~3 tool calls per function (module owner/file lookups count once per module). If blocked by an unmodeled sub-module or unknown type, log one line in `docs/BLOCKED.md` and take the next function.

## Hard Rules
- **Preserve original bugs:** Never fix bugs; mark each with `// ORIGINAL BUG: <what>`.
- **Build environment:** User-supplied XDK 2.0.4802 in `xdk/` (gitignored; never download XDK parts). Retail flags: `/Ox /GL` + `link /LTCG`, `-D_XBOX -DNDEBUG -D_SECURE_SCL=0 /Gy`, no `/EHsc` (`tools/xdkenv.py`).
- **Read-only & Git:** Friend's CD2 decomp (`E:\downloads\crackdown\cd2_decomp`) is strictly read-only (matched shared code may seed ours, but must still `MATCH` retail here). Never leave the build broken (compile or revert/log in `docs/BLOCKED.md`). Commit only when told to stop; never push (whitelist/author in `docs/REFERENCE.md`).

## Context & Output Guardrails
- **Large files/dirs:** Never read whole `functions.csv`, `build/cd.map`, PDB dumps or logs; never recurse into `build/`, `orig/`, `ghidra/`, `work/`.
- **Project tools:** `fn.py --no-code` to triage; `fn.py` (C) or `tools/dis.py 0xADDR [N] [--calls]` (retail asm, not `ppcdis.exe`) only for the function being written; `tools/comdat_map.py <Class>` instead of grepping mangled names; `work/runbuild.py --fn <Name> --diff` (left = ours).
- **Bulk dumps:** batch stubs (`tools/stub.py ... > work/stub.txt`) and large symbol queries go to `work/`.
- **Search:** `python -I tools/tsearch.py grep|ask ... --in <dir>/` (also for `cd2_decomp`). Never run bare `trail build` from the parent folder.

## Code Organisation & Standards
- **File layout:** One source file per original class/file matching original paths (`source_paths.txt`, Burn PDB via `tools/pdb_modules.py`, `Class::Method` strings). Place functions in address order inside one namespace block, includes at top. Never create grab-bag files (`HandSmall<N>.cpp`, `Misc*.cpp`, `LinearFuncs*.cpp`, or random `todo` sampling); migrate functions out of legacy ones when touching their owner class. Existing `HandSmall*.cpp` files are migrate-only: never polish or near-miss-fix functions in them (ignore them in `work/near24.txt` and closest-miss lists); spend effort on real named functions in their owner class files. Don't create .cpp or .h files not in retail.
- **Naming & evidence:** Real names only; leave unknown functions `todo` (no `Fn_<addr>`). Use `// PROVISIONAL name` only when the module is known and evidence is documented; never rename a placeholder without new evidence.
- **Evidence hierarchy:** Retail (strings, script names, vtable slots, callers) > CD2 decomp (verify against retail) > prototype builds > Burn/`orig/pdb_refs` (match virtuals by behavior, not slot) > Ghidra names. Reference builds inform names/layouts, never matches.
- **Ownership & types:** Mismatched `this` belongs to another class. Vtable entries are `virtual` in that slot on the table's class (or common/secondary base if in multiple tables). Two names at one address = override or identical-body fold. Define types (`class`/`struct` consistent) and globals once in headers (no `extern` in `.cpp`). Unknown gaps inside a modeled class may use filler arrays (`m_Unknown40[0x6A - 0x40]`); never pad a class to an offset when its base chain isn't modeled. Check `docs/REFERENCE.md` / `.trail/learnings/` for compiler quirks before starting a module.

## Workflow
1. **Triage & fetch:** `tools/todo.py LO HI` -> `fn.py --no-code` -> pull C/asm (`| head -80`) or dump batch stubs to `work/stub.txt`.
2. **Compile & verify layout:** `python -I tools/compile_one.py <file.cpp>`. Check offsets via temporary `typedef char chk[(expr) == 0xNN ? 1 : -1];` (remove afterward).
3. **Register:** `python work/reg.py ADDR=Name ...` (marks `functional` + name).
4. **Batch link check:** Run ONE `build.py --all --update` per batch in the background (takes minutes; do not poll), then check `tail -3` and `build.py --fn <Name> --diff | head -40`.
5. **Wrap up:** Verify green build, update `HANDOFF.md` (≤10 lines) and `README.md` progress, then commit (only if stopping).
