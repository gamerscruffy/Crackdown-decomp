# Handoff (2026-11-30, session 27: XDK byte matching, cMemoryBlock module)
- STATUS: **115 matched** (was 110). `python -I tools/build.py`. New: cMemoryBlock::SizeActual, AllocatePhysical,
  cMemoryBlock(void*), Deallocate, plus cMemoryLimit::CurrentUsage (side effect).
- Keys: Attributes() has explicit `case Normal`; Instance/SizeActual pinned noinline; Zero() then Size() locals
  before memset; ctor uses signed switch + `m_Attributes_X = cMemoryAttributes_X(...)`.
- Blocked: cMemoryBlock::Allocate (7 words) = r28/r29 swap of pUnaligned vs aligned temp; tried list in Memory.cpp.
- Pre-existing: cMutex::TryToLock is `matched` in csv but build.py says DIFF (16/52) - check before trusting.
- NEXT: FunMalloc_Contiguous (8 words) / FunRealloc (7 words), then cMemoryAttributes_XTL functional rows.
- Untracked `tools/xdk_fake_vs2005.ps1` and stray file `105`: still ask user.
