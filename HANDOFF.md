# Handoff (2026-12-01, session 29: XDK byte matching, LocString / cLocalisedString)
- STATUS: **122 matched** (was 118). `python -I tools/build.py`. New: ReadLocStringFileHeader, ReadLocStringIndex,
  ReadLocStringData, cLocalisedString::Term.
- Keys: cFile::ReadUInt32/ReadUInt16 and FunMalloc pinned noinline; inlined sites call cFile::ReadUInt16_Inlined.
  LocString.cpp has per-file -Ob1 (tools/tuflags.txt). Term writes `delete pString` out (stack-slot model).
- Blocked: LoadLocStringBlob (25 words: retail calls ~cFile out of line, but inlines it in 3 tiny dtors),
  cLocalisedString::Load (retail calls basic_string copy ctor 82620FC0 out of line; pinning it breaks
  GetLocalisedPath/GetParentDir), LookupString (unused-`this` spill, see learnings). Details: trail learning l-589928e4.
- Pre-existing: cMutex::TryToLock listed both MATCH and DIFF. NEXT: another functional module (grep `,functional,`).
