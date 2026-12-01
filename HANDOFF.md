# Handoff (2026-12-01, session 33: functional -> matched sweep)
- STATUS: **164 matched** (was 158), 42 functional. `python -I tools/build.py`.
- Wins: cFundamental ctor (anchor opt-out), both atexit dtors (implicit ~cSpew + noinline vector<wstring> dtor;
  __forceinline ~cFundamental), ~cVectorip (forceinline destroy), ~cExplosionEffect + Initialise (cSafeDeletablePointer
  links/unlinks in the derived template; Vec3 operator= copies the __vector4).
- Near misses: FormatByteSize 43 words (/Od slot order only), cExplosionEffect ctor (g_fZero reloads), see trail learning
  "Safe-deletable pointers link and unlink...". Older: InitString, OutputString, CreateDir, LockAccessToThreads, Allocate.
- Blocked on callers: RemoveCrashHandler (823238A8), cRandGen ctors, cVector::push_back, Register/Unregister (this spill).
- Leftover: untracked src/shared/explosionmanager/ExplosionConsts.h + ExplosionConstsNoLTCG.cpp from a ruled-out experiment;
  unused, delete them (not committed).
- NEXT: CreateExplosionEffect (160/276), cThreadManager group, or OutputClassList / RetIDToClassMap.
