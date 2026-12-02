# Handoff (2026-12-02, end of session 55)
- STATUS: 5160 matched, 2368 functional, 19959 todo. All committed locally; user pushes. README counts current.
- DIRECTION CHANGED: module by module with real names; HandSmall batching is deprecated (CLAUDE.md "Code organisation", docs/SESSION_PROMPT.md). Do NOT add to HandSmall*.cpp or sample todo functions.
- HANDSMALL CLEANUP (next task): 35 files in src/shared/core/HandSmall*.cpp (~570 tagged funcs: 158 matched, 412 functional). Migrate per module, never delete wholesale (matched must stay 5160; functions.csv rows would go stale).
- STEP 1: `python -I tools/pdb_modules.py "../Semi-related PDB/burn_release.pdb"` lists Burn's file -> procedure names (e.g. cRandGen.obj). Pick one module (pilot: cRandGen), link its retail funcs to PDB names via 2006 Release `Class::Method` strings / pdb_types layouts / callers.
- STEP 2: write the real file with real names; move that module's HandSmall functions in (match `// retail 0xADDR`), rename in functions.csv, `build.py --all`, totals unchanged. Repeat per module. Functions with no findable owner stay in HandSmall until researched (never invent names).
- Done so far: 5 script-glue wrappers moved to src/shared/script/ScriptGlue.cpp. Address-neighbour placement fails (learning l-155360be); assert paths place only ~6/570.
- Helpers (gitignored work/): reloc.py, modmap.py, hsfiles.py, hscount.py, dump/reg/fin/done (legacy batch flow). Untracked: tools/xdk_fake_vs2005.ps1.
- NEAR-MISS (1-3 words): CopyRefCounted, CallVirt58OnChild, ReleaseB4AndVirt2AC, Serialize4C50, ResetAndCopy14, InitRefAt4, Check822A16C8, DtorVT86D0.
- IN THE MIDDLE OF: nothing.
