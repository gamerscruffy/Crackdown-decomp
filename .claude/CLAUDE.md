# Crackdown (Xbox 360) 1:1 decompilation

## Goal
Faithful 1:1 C++ decompilation of retail Crackdown (`Default.xex`), including the statically linked
Xbox libraries (XAPILIB, D3D9LTCG, XGRAPHC, XNET, XONLINE, XAUD, XMP, XUI*, XHV, LIBCPMT, D3DX9, X3DAUDL).
Be faithful now; a Windows port comes later and must not influence this code.

## Method (hybrid)
1. **Functional match**: function behaves identically to the original (same logic, side effects, data layout).
2. **Byte match**: recompiled with the original toolchain, the object code is byte-identical.
Track each function's state in `functions.csv` (`todo` -> `functional` -> `matched`).

## Hard rules
- **Never fix original bugs.** Keep them exactly and mark them: `// ORIGINAL BUG: <what goes wrong>`.
- Toolchain for matching: **XDK 2.0.4802** (Xenon `cl.exe` 14.00.4404, link 8.00.4404), supplied by the user
  and installed in `xdk/` (gitignored, never committed). Claude must never download the XDK (or any part of
  it) from the internet. Retail settings found: `/Ox /GL` + `link /LTCG`, `-D_XBOX -DNDEBUG -D_SECURE_SCL=0
  /EHsc /Gy` (see `tools/xdkenv.py`). A function is `matched` only when `tools/build.py` reports MATCH.
- **Commit and push to `origin main` (https://github.com/gamerscruffy/Crackdown-decomp) at the end of every
  full response.** Commit only source code we write (src, our scripts in `tools/*.py` and
  `tools/ghidra_scripts/`, docs, `functions.csv` tracker). Never commit third-party tools (Ghidra, XexTool,
  XDK), original binaries/dumps/PDBs/ISO, prototype builds or extracted reference data (`orig/`,
  `ghidra/`, `source_paths.txt`); `.gitignore` enforces this, so check `git status` before every commit.
  **gamerscruffy is the only account this project uses**: author/committer
  `gamerscruffy <gamerscruffy@users.noreply.github.com>`, remote `https://gamerscruffy@github.com/...`.Local `pre-commit`/`pre-push` hooks in
  `.git/hooks/` refuse anything else (`user.useConfigOnly=true`). Keep the user's real email private.
- Use `trail` (ask/grep/note/check) and `opengrep` scoped to changed files. One subagent at a time.

## Reference material (what to use it for)
- `orig/default.pe` - retail decrypted base PE (xextool -b). Base 0x82000000, entry 0x82745DA8.
  Function boundaries come from `.pdata` (`tools/pdata_funcs.py`), 27,476 functions.
- `orig/proto_2007-04-30/` - **build 01.24.04.3000 (Apr 2007, post-launch, has DLC data), same XDK 2.0.4802.
  Closest relative of retail: start every function here.**
  - `CW_RW4_Final.pe` (== that build's Default.xex): 28,723 funcs; 21,583/27,476 retail funcs have
    identical bytes once relocatable immediates are masked. Use it to confirm a match and to find what changed.
  - `CW_RW4_Test.pe`: 37,421 funcs, links non-LTCG D3D9 / XUIRUN; middle ground with assert strings.
  - `CW_RW4_Release.pe`: 120,368 funcs, minimal inlining, most strings. Best for un-inlined bodies + names.
  - `meta/logfiles/Spew_*.txt`, `CallStack.txt`: runtime logs with `file.cpp(line)` emit sites from the
    original tree, and a symbolizable call stack. `meta/` also has console.ini, Vince, TicketTracker configs.
- `source_paths.txt` (`tools/collect_source_paths.py`): 1,967 source paths from all builds and logs. Original
  tree root is `z:\rtw\depts\prog\libraries\shared\<subsystem>\` (+ `middleware\speedtree`, `xboxsdk`).
  Mirror this layout under `src/` for game code.
- `orig/proto_2006-03-21/Release.pe` - **Crackdown dev build 2006-03-21**, 112,729 functions, far less
  inlining, many assert/source-path and `Class::Method` strings. Primary source for CD1 names and for
  seeing un-inlined bodies of functions that are inlined in retail.
- `orig/proto_2006-03-21/CW_RW4_Final.pe` - same prototype, Final config (closest in shape to retail).
- `orig/proto_2006-03-21/x_Crash_CW.pe` - unrelated GPU shader compiler tool; ignore.
- `../Semi-related PDB/burn_release.pdb` - Burn (cut CD2-based game). Types, class layouts, method
  signatures, source tree (`Z:\Burn\Main\Source\Code\Projects\CarWars\...`). No Burn binary, so names and
  types only, never code diffs. Contains CD1 leftovers (CD1Barrier, Crackform, NetCrackdown).
- Retail binary has almost no RTTI (6 std classes); names come from strings, the prototype and the PDB.

## Tools
- Ghidra 12.2: `tools/ghidra_12.2_PUBLIC` (gitignored). Use project `ghidra/CrackdownX.gpr` (the old
  `Crackdown.gpr` uses stock A2ALT and mis-decodes vector code). Language `PowerPC:BE:64:Xenon` from
  `tools/ghidra_xenon/` (VMX128 + lvlx/lvrx/stvlx/stvrx families, generated from the `powerpc` Rust crate by
  `gen_vmx128.py`); `python -I tools/ghidra_xenon/install.py` installs it and derives `ppc_isa_xenon.sinc`
  (stock ISA minus Book-E stvepx/stvepxl, whose encodings Xenon reuses for lvrxl/lvlxl).
  Import: `sh tools/ghidra_scripts/import_retail.sh` (8G heap; 2G runs out of memory). Its pre-script
  `CreatePdataFunctions.java` makes functions from `.pdata`, splits the save/restore helpers, and adds
  `gap_*` candidates for leaf functions that have no `.pdata`.
- `orig/*.pe` files are laid out by VA: file offset = VA - 0x82000000.
- `tools/ppcdis/target/release/ppcdis.exe <pe> 0xADDR [count]`: fast Xenon disassembler (Rust, `cargo build
  --release --offline`). No count = the whole `.pdata` function; it annotates call targets and lis/addi strings.
- `python -I tools/xref.py <pe> <string|0xADDR>...`: code references to a string or address (lis+D-form pairs).
- `python -I tools/pdb_types.py <pdb> <class>...`: class layouts and methods from Burn's PDB.
- Release-build ASSERT strings are UTF-16BE (L"ASSERT", L"NoCat"); search them as wide strings.
- `C:\Users\Colton\Downloads\Decomp\Crackdown2-Decomp` is a friend's Crackdown 2 project: read-only reference,
  never edit it.
- **Byte matching**: `python -I tools/build.py [--diff] [--fn Name] [--update]` compiles every `src/**/*.cpp`
  with the XDK (/GL), links one LTCG image `build/cd.pe` (+ `.map`; /OPT:NOREF /FORCE:UNRESOLVED) and runs
  `tools/pediff.py` on it (map name -> functions.csv name -> retail address; overloads by size, or
  `tools/objdiff_map.txt` "mangled 0xADDR"). `--update` sets `matched`. `tools/objdiff.py` diffs plain non-/GL
  .obj files; `tools/flagsearch.py` ranks cl option sets. Retail is LTCG, so only the linked image is final.
- `tools\syntax_check.bat`: syntax-only compile of `src\shared\fundamental\*.cpp` and `src\shared\explosionmanager\*.cpp` (`/I src\shared`) with the host MSVC (VS 18 BuildTools,
  x86) and a stub `tools/syntax_stub/xtl.h`. Run it after every edit; it catches compile errors but can never
  byte-match (only the XDK 2.0.4802 Xenon compiler can). Add new .cpp directories to its `cl` line.
- XexTool v6.3: `C:\Users\Colton\Downloads\XexTool_v6.3\xextool.exe`.
- Python: use `python -I` for scripts reading game data.

## Token-efficient workflow (follow this; tokens are the budget)
1. **Start every function with `python -I tools/fn.py 0xADDR`.** One call gives: tracker row, prototype matches
   and name hints, strings, named callees/callers, and Ghidra's decompiled C. Add `--asm` only when the C is
   unclear or for byte-matching details; `--no-code` for just the context. Don't separately run ppcdis, xref
   and the PE readers for what fn.py already shows.
2. **Decompiled C** lives in `ghidra/decomp/<top 4 hex>/<ADDR>.c` (gitignored), exported once by
   `sh tools/ghidra_scripts/export_decomp.sh` (resumable; re-run after renaming/retyping in Ghidra by
   deleting only the affected files - ask the user first).
3. **Prototype map** `work/protomap.csv` + `work/retail_info.csv` (gitignored), built in ~20 s by
   `python -I tools/protomap.py`; `python -I tools/protomap.py 0xADDR` prints one row. ~17k retail functions
   map to the 2007 Final build (identical masked bytes, or call-graph propagation from identical bodies).
   Hints = strings from retail and the matched builds (`Class::Method`, source file names, L"..." asserts).
4. **Logs**: read any long log only through `python -I tools/logsum.py <log>`; never cat a whole log.
5. **trail indexes only `src/` and `orig/`.** Its index is rooted at `E:\downloads\crackdown` (parent folder).
   Never run a bare `trail build`: despite its help text, it ignores the saved scope and parses ~39k files.
   The automatic refresh does respect the saved scope, so a manual build is rarely needed. If one is, run it from
   the parent as `trail build --only-dir Decomp/src --only-dir Decomp/orig`. Never widen the scope to `ghidra/`
   or `work/`. Use fn.py and protomap for binary-side lookups.
6. One module per session: finish, update HANDOFF.md, commit, then the user starts a fresh session.
   Keep this file to rules and pointers.

## Session hygiene
- Read `HANDOFF.md` at session start; overwrite it (<=10 lines) after every major task.
