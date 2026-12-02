# Handoff (2026-12-02, end of session 56)
- STATUS: 5160 matched, 2368 functional, 19959 todo (unchanged; no code changed this session, research only). README counts current.
- DIRECTION: module by module with real names; HandSmall batching deprecated (CLAUDE.md "Code organisation", docs/SESSION_PROMPT.md). Never add to HandSmall*.cpp.
- cRandGen pilot: DONE, nothing to migrate (src/shared/fundamental/cRandGen.h + cRandManager.cpp; no HandSmall func belongs to it). Leftover only: StaticInit_RandGen_<addr> names in RandGenStatics.cpp (PROVISIONAL, owning TUs unknown).
- Caller bucketing of the 560 HandSmall funcs (retail_info.csv calls column x functions.csv `::` names): useless, callers are almost all unnamed `todo`. Do not retry.
- modmap.py (needs `touch work/paths_ret.txt`; writes work/retail_files.csv) places only 386 retail funcs: top = XDK xgraphics ucode shader compiler (compilertossm 70, linkedlist 42, xltconvert 25, compiledshader 27, cfg 24, compiledprogram 20). Paths known, but NO class/method names anywhere (not in Burn PDB, x_Crash_CW is a different aug05 build), so naming them would be invention. Blocked unless names are found.
- NEXT: pick a game module where the Burn PDB (`pdb_modules.py`) gives method names AND retail funcs can be tied via vtable/strings/offsets (use `pdb_types.py` layouts); migrate its HandSmall funcs then. 35 HandSmall files / ~560 funcs remain.
- NEAR-MISS (1-3 words): CopyRefCounted, CallVirt58OnChild, ReleaseB4AndVirt2AC, Serialize4C50, ResetAndCopy14, InitRefAt4, Check822A16C8, DtorVT86D0.
- IN THE MIDDLE OF: nothing. Untracked: tools/xdk_fake_vs2005.ps1 (left uncommitted).
