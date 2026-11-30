# Handoff (2026-11-30)
- Workflow: `python -I tools/fn.py 0xADDR` first (leaf funcs without .pdata show as the previous func: use ppcdis with a count);
  ghidra/decomp/ has C for all functions; work/protomap.csv maps retail->2007; `tools/ilt.py` resolves prototype ILT thunks.
- Done (functional) in src/shared/fundamental/Memory.h/.cpp: memory attributes/headers, cMemoryBlock (Allocate, AllocatePhysical,
  SizeActual, Deallocate 82380C78, pointer ctor 82380BC0), operator new 82381650, Fun_Runtime::cAllocator<T, eMemType>
  (823C6508 = allocate for 12-byte pointer list nodes, eMem_Game). 82384160 = std::list<T*>::_Insert (XDK <list>, used by cRandManager).
- Retail cMemoryBlock is 0x3c (Burn 0x38). Nothing compiled yet (no XDK compiler here).
- Memory TODO: XTL Alignment/ContiguousAttributes/XTLMemoryType (82380490/823805D0/82380630); provisional externs
  MemoryManager_HeapLock 823807D0 (= Burn's cAllocationTypeSize::Instance(), lock at +0), DougLea_Malloc 8237F440,
  DougLea_Free 8237F740, PhysicalProtect 82742540; no out-of-line operator delete found yet (delete is inlined).
- Next: decompile 823807D0 as cAllocationTypeSize (layout in Burn PDB), then the neighbours 82380E50..823821B0 in functions.csv.
- Still open: 265 halt_baddata functions (conditional tail branches into import thunks); XDK 2.0.4802 compiler from user.
