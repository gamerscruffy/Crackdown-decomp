# Reference (read on demand)

## Material
- `orig/default.pe`: retail decrypted PE (xextool -b). Base 0x82000000, entry 0x82745DA8, all `orig/*.pe` are laid out by VA (file offset = VA-0x82000000). Function bounds from `.pdata` (`tools/pdata_funcs.py`): 27,476.
- `orig/proto_2007-04-30/`: build 01.24.04.3000 (Apr 2007, post-launch, DLC data), same XDK 2.0.4802. **Closest to retail: start every function here.**
  - `CW_RW4_Final.pe` (= that build's Default.xex): 28,723 funcs; 21,583/27,476 retail funcs byte-identical with relocatable immediates masked. Confirms matches, shows what changed.
  - `CW_RW4_Test.pe`: 37,421 funcs, non-LTCG D3D9/XUIRUN, assert strings.
  - `CW_RW4_Release.pe`: 120,368 funcs, minimal inlining, most strings: best for un-inlined bodies + names.
  - `meta/logfiles/Spew_*.txt`, `CallStack.txt`: runtime logs with `file.cpp(line)` emit sites, symbolizable call stack. `meta/` also has console.ini, Vince, TicketTracker configs.
- `orig/proto_2006-03-21/`: `Release.pe` (dev build, 112,729 funcs, little inlining, many assert/source-path/`Class::Method` strings: primary source of CD1 names and un-inlined bodies), `CW_RW4_Final.pe` (Final config, shape closest to retail), `x_Crash_CW.pe` (unrelated GPU shader tool: ignore).
- `source_paths.txt` (`tools/collect_source_paths.py`): 1,967 source paths from all builds/logs. Root `z:\rtw\depts\prog\libraries\shared\<subsystem>\` (+ `middleware\speedtree`, `xboxsdk`); mirror it under `src/`.
- `../Semi-related PDB/burn_release.pdb`: Burn (cut CD2-based game): types, layouts, signatures, source tree (`Z:\Burn\Main\Source\Code\Projects\CarWars\...`), CD1 leftovers (CD1Barrier, Crackform, NetCrackdown). No binary: names/types only, never code diffs.
- `orig/pdb_refs/`: header/module dumps of burn, ruffking, skate, skate2, spore (+debug variants) for shared engine layouts/names; see its README.md.
- Retail has almost no RTTI (6 std classes): names come from strings, prototypes, PDB.
- Friend's Crackdown 2 decomp `C:\Users\Colton\Downloads\Crackdown2-Decomp-main\Crackdown2-Decomp-main\src`: read-only, never edit. Matched shared engine code (Fun_Runtime etc.) may seed ours, but ours must still `MATCH` in `tools/build.py` (different game/build/compiler settings, e.g. CD2's lua.lib differs from CD1's LTCG float Lua).

## Tools
- Ghidra 12.2 `tools/ghidra_12.2_PUBLIC` (gitignored), project `ghidra/CrackdownX.gpr` (old `Crackdown.gpr` uses stock A2ALT, mis-decodes vector code). Language `PowerPC:BE:64:Xenon` from `tools/ghidra_xenon/` (VMX128 + lvlx/lvrx/stvlx/stvrx, generated from the `powerpc` Rust crate by `gen_vmx128.py`); `python -I tools/ghidra_xenon/install.py` installs it and derives `ppc_isa_xenon.sinc` (stock ISA minus Book-E stvepx/stvepxl, whose encodings Xenon reuses for lvrxl/lvlxl). Import: `sh tools/ghidra_scripts/import_retail.sh` (8G heap; 2G OOMs); pre-script `CreatePdataFunctions.java` makes functions from `.pdata`, splits save/restore helpers, adds `gap_*` candidates for leaf functions without `.pdata`.
- `tools/ppcdis/target/release/ppcdis.exe <pe> 0xADDR [count]`: Xenon disassembler (Rust, `cargo build --release --offline`); no count = whole `.pdata` function; annotates call targets and lis/addi strings. Run it directly, not via python.
- `python -I tools/xref.py <pe> <string|0xADDR>...`: code refs (lis+D-form pairs). Release ASSERT strings are UTF-16BE (L"ASSERT", L"NoCat"): search as wide.
- `python -I tools/pdb_types.py <pdb> <class>...`: Burn PDB layouts/methods. `python -I tools/pdb_modules.py <pdb> [regex|--modules]`: Burn modules and procedures.
- `python -I tools/pdbref.py <Class> [--game burn,skate] [--all] [--cpp] [--full]`: finds `<Class>.h` in every `orig/pdb_refs` dump, lists matches, prints the first header compactly (no includes/typedefs, 120-line cap). Prefer over `grep -r` (pdb_refs is out of the trail index on purpose).
- **Byte matching** `python -I tools/build.py [--diff] [--fn Name] [--update]`: compiles every `src/**/*.cpp` with the XDK (/GL), links one LTCG image `build/cd.pe` (+`.map`; /OPT:NOREF /FORCE:UNRESOLVED), runs `tools/pediff.py` (map name -> functions.csv name -> retail address; overloads by size or `tools/objdiff_map.txt` "mangled 0xADDR"). `--update` sets `matched`. `tools/objdiff.py` diffs plain non-/GL .obj; `tools/flagsearch.py` ranks cl option sets. Only the linked LTCG image is final.
- `tools\syntax_check.bat`: syntax-only host-MSVC (VS 18 BuildTools, x86, stub `tools/syntax_stub/xtl.h`) compile of `src\shared\fundamental\*.cpp` and `src\shared\explosionmanager\*.cpp` (`/I src\shared`); optional now that the XDK is here, never byte-matches; add new directories to its `cl` line.
- XexTool v6.3: `C:\Users\Colton\Downloads\XexTool_v6.3\xextool.exe`. Python: use `python -I` for scripts reading game data.

## Generated data
- Decompiled C `ghidra/decomp/<top 4 hex>/<ADDR>.c` (gitignored): `sh tools/ghidra_scripts/export_decomp.sh` (resumable; after renaming/retyping in Ghidra delete only affected files, ask the user first).
- Prototype map `work/protomap.csv` + `work/retail_info.csv` (gitignored), rebuilt in ~20 s by `python -I tools/protomap.py`; `python -I tools/protomap.py 0xADDR` prints one row. ~17k retail funcs map to the 2007 Final build. Hints = strings from retail and matched builds.
- trail indexes only `src/` and `orig/` (root `E:\downloads\crackdown`, the parent). Never widen it to `ghidra/` or `work/`; use fn.py/protomap for binary-side lookups.

## HandSmall batches (LEGACY/DEPRECATED: never create new ones)
- `src/shared/core/HandSmall<N>.cpp`: temporary grab-bags of small `todo` functions, not modules. Each function has `// retail 0xADDR`, callees `extern Fn_<addr>`, PROVISIONAL names (real names must come from protomap/PDB/strings).
- Old loop: `python work/dump.py SEED N MIN MAX > work/bNN.txt` (random todo funcs; skips in_r12 funclets) -> write batch (Write tool; bash heredocs break C++) -> `python work/reg.py ADDR=Name ...` (sets functional + name) -> `build.py --all > file` -> `bash work/done.sh NN` (`--update`, README+HANDOFF via `work/fin.py`, commit). `work/` is gitignored helpers.
- Migration: group functions by module (`source_paths.txt`, protomap), move each into its real `.cpp` (script keyed on `// retail` comments, externs deduped into a header), swap `Fn_<addr>` for real names, rebuild after each move and check matched does not drop (link order can shift LTCG), then delete empty HandSmall files. `work/reloc.py` lists HandSmall functions sandwiched between two real-file anchors of one source file by retail address (LTCG keeps link order); only ~4 of 565 chunks fall in real module files (rest sit between bag files like LinearFuncs), so address alone is not enough: move only on shape/string/path evidence and confirm `build.py --all` totals unchanged. Moved so far: 5 script-glue wrappers into `src/shared/script/ScriptGlue.cpp` (shape: `ScriptGetHandle(vm,1)` then forward `*handle` + `this->+8`).
