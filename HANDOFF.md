# Handoff (2026-11-30)
- Token tooling done (see CLAUDE.md "Token-efficient workflow"): `python -I tools/fn.py 0xADDR` is the entry point;
  ghidra/decomp/ holds exported C for all 37,501 functions; work/protomap.csv maps ~17k retail funcs to the 2007 build.
- trail indexes only src/ and orig/. Read logs only through tools/logsum.py.
- Import thunks: MarkImportThunks.java makes them external thunks and fixes the b tail calls. 265 functions still
  show halt_baddata (likely conditional tail branches); fix later, then re-export with work/redo.txt.
- First module (functional, not yet compiled): src/shared/fundamental/cRandGen.h, cRandManager.h/.cpp.
- Next: ASSERT + debug operator new (retail sub_82381650) headers; name std::list helpers (823C6508, 82384160,
  82380BC0, 82380C78); then the memory manager; work outward from fundamental/.
- XDK 2.0.4802 compiler still needed from the user for byte matching.
