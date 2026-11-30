# Handoff (2026-11-30)
- Workflow: `python -I tools/fn.py 0xADDR` first (leaf funcs without .pdata show as the previous func: use ppcdis with a count);
  ghidra/decomp/ has C for all functions; work/protomap.csv maps retail->2007; `tools/ilt.py` resolves prototype ILT thunks.
- Done (functional) in src/shared/fundamental/Memory.h/.cpp: memory attributes/headers, cMemoryBlock, operator new 82381650,
  cAllocator, cAllocationTypeSize::Instance 823807D0 (+ Mutex, cPerThread; retail layout 0x940), FunMalloc 82380E50,
  FunMalloc_Contiguous 82380EE8, FunRealloc 82380F80, FunFree 82381170 (Burn PDB names, found by scanning mangled names).
- Kernel thunks: 82B672E4 = RtlInitializeCriticalSection (ord 0x12E), 82B67304 = KeTlsAlloc (0x152), 82ABDF90 = memcpy.
- Memory TODO: XTL Alignment/ContiguousAttributes/XTLMemoryType (82380490/823805D0/82380630, leaf, jump tables);
  cAllocationTypeSize Add/Subtract/Get* (Burn method list); externs DougLea_Malloc 8237F440, DougLea_Free 8237F740, PhysicalProtect 82742540.
- Next: neighbours 823816E0..823821B0 in functions.csv (823817F8 calls Instance()), then 8237FDE8 (MemoryUsage.txt dump).
- Still open: 265 halt_baddata functions (conditional tail branches into import thunks); XDK 2.0.4802 compiler from user.
