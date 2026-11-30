# Handoff (2026-11-30, session 2)
- Workflow: `python -I tools/fn.py 0xADDR` first; leaf funcs without .pdata show as the previous func, so use
  `ppcdis <pe> 0xADDR <count>` and add their tracker rows by hand (prolog 0). No compiler here: review code by eye.
- Memory.cpp (src/shared/fundamental/Memory.h/.cpp) now functional from 82380260 through 82381960 (end of its code):
  all attribute classes incl. XTL Alignment/ContiguousAttributes/XTLMemoryType, cMemoryBlock, cAllocationTypeSize
  Instance + Get/GetMax/GetAverage, FunMalloc/Realloc/Free, operator new (both), delete, delete[], XMemAlloc/XMemFree
  overrides, cMemoryBudget (provisional name) CreateMemoryBudget 8237FD10 + Usage 823817F8. eMemType_XTL 18 = Game.
- Memory.cpp TODO: 8237FDE8 MemoryUsage.txt dump (1140 B, std::wstring/file I/O helpers 82211E38/8213BFF8/8213C1C0
  /82ABADB0 still unnamed); Doug Lea heap 8237F1C8 (tmalloc_small), 8237F440 malloc, 8237F740 free; 82742540 PhysicalProtect.
- Next module option: cLocalisedString.cpp at 823819A0..823821B0 (global DAT_82ba9c6c = language, 0x10 = special;
  82381F28 singleton getter, 82381FF8 string lookup, 82381BD0 builds L"game:\Local\" path; 82382158/823821B0 = safe
  wcsncpy/vsnprintf wrappers that zero-terminate). Naming the std::wstring helpers first would help both.
- `trail check` gives numeric false positives (e.g. "bit 31" vs the eMemType<=31 learning); explain in commit msg.
- Still open: 265 halt_baddata functions (conditional tail branches into import thunks); XDK 2.0.4802 compiler from user.
