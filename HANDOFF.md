# Handoff (2026-11-30)
- Workflow: `python -I tools/fn.py 0xADDR` first; ghidra/decomp/ has C for all functions; work/protomap.csv maps retail->2007.
  New: `python -I tools/ilt.py <pe> 0xADDR...` resolves incremental-link thunks in the prototype (Release/Test) PEs.
- Done (functional): src/shared/fundamental/Memory.h/.cpp: Fun_Runtime::cMemoryAttributes_{Normal,Contiguous,XTL},
  cMemoryHeader_*, cMemoryBlock (Allocate/AllocatePhysical/SizeActual), operator new(size, eMemType, file, line) = 82381650.
  Names come from Burn's PDB; retail layouts differ from Burn/2007 (Normal is 0x14, alignment is a uint, header packed, 0x18).
- Memory TODO: XTL Alignment/ContiguousAttributes/XTLMemoryType (82380490/823805D0/82380630); provisional externs
  MemoryManager_HeapLock (823807D0), DougLea_Malloc (8237F440), PhysicalProtect (82742540, probably XPhysicalProtect); operator delete.
- ASSERT: Final compiles it out; Release handler is 82D10010 (signature in Memory.h comment). eMemType names only trusted up to 31.
- Next: name std::list helpers (823C6508, 82384160, 82380BC0, 82380C78); then operator delete / the memory manager (823807D0).
- Still open: 265 halt_baddata functions (conditional tail branches into import thunks); XDK 2.0.4802 compiler from user.
