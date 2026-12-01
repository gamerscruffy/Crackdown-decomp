# Handoff (2026-12-01, session 34: functional -> matched sweep)
- STATUS: **169 matched** (was 164), 37 functional. `python -I tools/build.py`.
- Wins: RetIDToClassMap + cThreadManager ctor (forceinline explicit specialisations of map()/_Tree()/_Init for that
  map's traits, allocate stays out of line), cAllocationTypeSize::Instance + MemoryLimitInit (forceinline ctors;
  loop index type/`!=` decide counting style; QPC into a local), cFile::CreateDir (one combined `||` test).
- Tool: `PEDIFF_CONTEXT=N` / `PEDIFF_MAX=N` env vars widen `build.py --diff` output.
- Dead ends this session (see trail learnings): InitString, LockAccessToThreads, OutputString (sthx operand order),
  Allocate (r28/r29 swap), Have (needs its caller), list _Insert (needs noinline <stdexcept> members).
- NEXT: MemoryLimitTerm (retail inlines cString(const basic_string&) here: try a forceinline helper), then
  OutputClassList / LoadLocStringBlob (~cFile inlining), cRandManager group.
- Leftover untracked: src/shared/explosionmanager/ExplosionConsts*.{h,cpp} (unused; delete with user OK).
