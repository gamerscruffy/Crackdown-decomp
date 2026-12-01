# Handoff (2026-12-01, session 31: unmapped functions + cMemoryBlock/cPool inlining)
- STATUS: **151 matched** (was 128). `python -I tools/build.py`. 17 came from adding tools/objdiff_map.txt
  entries for functions we already compiled but pediff could not name (dlmalloc helpers, operator new/delete,
  G_Fundamental/G_Spew initializers, explosion-pool methods, RetNameToIDHash, scalar deleting dtors).
- Code changes: cMemoryBlock(Normal) assigns attrs in the body then sets the type; (Contiguous) sets the type
  first then assigns (matched FunMalloc_Contiguous, FunRealloc, both operator new). ~cPoolBase and
  cPoolBase::ReturnOne pinned noinline (retail calls them). ~cExplosionEffectManager unlink loop reshaped.
- Still DIFF: ThreadEntry (TLS offset 0x20 vs 4: data layout), ~cExplosionEffect (needs cSafeDeletablePointer
  with a virtual dtor so ~cVectorip 82375D48 is out of line), sys_alloc/sys_trim/add_segment, atexit dtors.
- NEXT: check `python -I tools/build.py --all` DIFF rows for more unmapped-name wins before source changes.
