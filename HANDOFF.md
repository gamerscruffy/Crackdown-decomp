# Handoff (2026-11-30)
- Xenon Ghidra language now decodes VMX128 + lvlx/lvrx/stvlx/stvrx; installed via tools/ghidra_xenon/install.py.
- Retail re-import into ghidra/CrackdownX.gpr: first run died (OOM at 2G heap); re-running with 8G. Check
  ghidra/importX.log for STATS; pre-script made 27,706 pdata/helper functions + 9,180 gap_* leaf candidates.
- First module written (functional, not yet compiled): src/shared/fundamental/cRandGen.h, cRandManager.h/.cpp.
  Unregister's count decrement outside the lock is marked ORIGINAL BUG.
- Still missing: ASSERT and the debug operator new(size, cat, file, line) (retail sub_82381650) headers.
- Next: name the std::list/allocator helpers (823C6508, 82384160, 82380BC0, 82380C78), then the memory
  manager behind operator new, then work outward from fundamental/.
- XDK 2.0.4802 compiler still needed from the user for byte matching.
