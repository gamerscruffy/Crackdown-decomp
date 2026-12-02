# Reference material and tools (read on demand; moved out of CLAUDE.md to save tokens)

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

- `orig/pdb_refs/` - PDB-derived header/module dumps of other games (burn, ruffking, skate, skate2, spore; debug variants too). Class layouts and method names for shared engine code; see its README.md.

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
- `python -I tools/pdbref.py <Class> [--game burn,skate] [--all] [--cpp] [--full]`: finds `<Class>.h` in every `orig/pdb_refs` dump (burn, ruffking, skate, skate2, spore), lists the matches and prints the first header compactly (no includes/typedefs, 120-line cap). Prefer it over `grep -r` for class-level lookups; `orig/pdb_refs` stays out of the trail index on purpose.
- Release-build ASSERT strings are UTF-16BE (L"ASSERT", L"NoCat"); search them as wide strings.
- `C:\Users\Colton\Downloads\Crackdown2-Decomp-main\Crackdown2-Decomp-main\src` is a friend's Crackdown 2 decomp (decomp folder = `src`): read-only reference, never edit it. Many functions there are matched and shared engine code (Fun_Runtime etc.) may carry over as a starting point, but ours must still reach `MATCH` in `tools/build.py` (different game, build and compiler settings; e.g. CD2's lua.lib differs from CD1's LTCG float Lua).
  never edit it.
- **Byte matching**: `python -I tools/build.py [--diff] [--fn Name] [--update]` compiles every `src/**/*.cpp`
  with the XDK (/GL), links one LTCG image `build/cd.pe` (+ `.map`; /OPT:NOREF /FORCE:UNRESOLVED) and runs
  `tools/pediff.py` on it (map name -> functions.csv name -> retail address; overloads by size, or
  `tools/objdiff_map.txt` "mangled 0xADDR"). `--update` sets `matched`. `tools/objdiff.py` diffs plain non-/GL
  .obj files; `tools/flagsearch.py` ranks cl option sets. Retail is LTCG, so only the linked image is final.
- `tools\syntax_check.bat`: syntax-only compile of `src\shared\fundamental\*.cpp` and `src\shared\explosionmanager\*.cpp` (`/I src\shared`) with the host MSVC (VS 18 BuildTools,
  x86) and a stub `tools/syntax_stub/xtl.h`. Optional now that the XDK is here (build.py reports real compile errors); it can never
  byte-match (only the XDK 2.0.4802 Xenon compiler can). Add new .cpp directories to its `cl` line.
- XexTool v6.3: `C:\Users\Colton\Downloads\XexTool_v6.3\xextool.exe`.
- Python: use `python -I` for scripts reading game data.


## Generated data
- Decompiled C: `ghidra/decomp/<top 4 hex>/<ADDR>.c` (gitignored), exported once by
  `sh tools/ghidra_scripts/export_decomp.sh` (resumable; after renaming/retyping in Ghidra, delete only the
  affected files, and ask the user first).
- Prototype map: `work/protomap.csv` + `work/retail_info.csv` (gitignored), rebuilt in ~20 s by
  `python -I tools/protomap.py`; `python -I tools/protomap.py 0xADDR` prints one row. ~17k retail functions map
  to the 2007 Final build. Hints = strings from retail and matched builds.
- trail indexes only `src/` and `orig/`, rooted at `E:\downloads\crackdown` (the parent). Never widen its scope
  to `ghidra/` or `work/`; use fn.py/protomap for binary-side lookups.

## HandSmall batches (LEGACY, DEPRECATED: do not create new ones; see CLAUDE.md "Code organisation")
- `src/shared/core/HandSmall<N>.cpp` = temporary grab-bags of small `todo` functions, NOT final modules.
  Each function has `// retail 0xADDR`; callees are `extern Fn_<addr>`; names are PROVISIONAL (real names must come from protomap/PDB/strings).
- Loop: `python work/dump.py SEED N MIN MAX > work/bNN.txt` (random todo funcs, skips in_r12 funclets) -> write the batch with the Write tool (bash heredocs with C++ break) -> `python work/reg.py ADDR=Name ...` -> `build.py --all > file` -> `bash work/done.sh NN` (runs `--update`, README+HANDOFF via `work/fin.py`, commits). `work/` is gitignored helpers.
- Later: group functions by original module (`source_paths.txt`, protomap), move each into its real `.cpp` (script keyed on the `// retail` comments, dedupe externs into a header), swap `Fn_<addr>` for real names, rebuild after each move and check matched does not drop (link order can shift LTCG), then delete the empty HandSmall files.
- Relocation so far: `work/reloc.py` (gitignored) lists HandSmall functions "sandwiched" between two real-file anchors of one source file by retail address (LTCG keeps link order). Only ~4 of 565 chunks fall in real module files; the rest sit between generated bag files (LinearFuncs etc.), so address alone is not enough. Moved so far: 5 script-glue wrappers into `src/shared/script/ScriptGlue.cpp` (shape: `ScriptGetHandle(vm,1)` then forward `*handle` + `this->+8`). Move only on shape/string/path evidence; confirm `build.py --all` totals unchanged.
