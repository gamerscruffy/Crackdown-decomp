# Handoff (2026-11-30, session 28: XDK byte matching, cMemoryAttributes_XTL module)
- STATUS: **118 matched** (was 115). `python -I tools/build.py`. New: cMemoryAttributes_XTL::Alignment,
  ContiguousAttributes, XTLMemoryType (whole XTL attributes class now matched).
- Keys: XTLMemoryType follows the real XDK eXALLOCAllocatorId_* values (0x86 = XBDM/Debug ... 0x90 = XCAM/Camera)
  in retail block order; middleware range check must re-extract the ID per compare or MSVC folds it.
  Alignment switches on `m_Attributes >> 31` (physical case first, explicit DEFAULT cases); ContiguousAttributes
  needs an explicit `case 2`.
- Blocked (same r10/r11 regalloc swap family as cMemoryBlock::Allocate): FunMalloc_Contiguous (8 words),
  FunRealloc (7). Tried: if-vs-ternary alignment, named attrs local, type in ctor init list, one generic
  cMemoryBlock(const cMemoryAttributes&) ctor (broke 4 others).
- Pre-existing: cMutex::TryToLock `matched` in csv but DIFF. NEXT module: cLocalisedString / LocString loaders.
