# HANDOFF (S127)
- Build green: 5492 MATCH in `work/build_s127d.log` (+15, no regressions); tracker 5501 matched, 2745 functional.
- Near misses fixed: 5 char->bool (extsb vs retail clrlwi: CallIfNot88D0, CallIfVirt0True, ClearIfVirt8, SetState1A, ConditionalNotify04); 8 LinearFuncs stack buffers resized to retail's frame (locals end = frame - saves).
- New: XUIFE_cGameStaticEntity now derives from the real cGameBase (HandleAttributes functional: 0 real diffs, likely string reloc; Term matched; RetName inline). cGameBase::RetGameBaseOwner 82396C90 matched + static IsNonGameObject 82394A90 (both PROVISIONAL names).
- User direction: work on `todo` functions now, not near misses.
- WATCH OUT: `python -I tools/build.py` still broken (`tools/dis.py` shadows stdlib); use `python work/runbuild.py`. `work/reg.py` takes addresses without `0x`.
- cr0-compare near misses (`cmplwi r3,0` vs ours cr6) are a known blocker (see HandSmallNoGL.cpp); skip them.
- Next todo: XUIFE_G_cGameWorld.cpp (82612000-82614800) needs the XUIFE world singleton (8268CD00, size 0x40, XUIFE STL allocator 82688AD0) for 82613B00/826139E8; cGameBase 823962F0 needs cGameBasePrototype +0x70..0x7C (4 mesh resource handles, vslot 0x28); cManagerBase gaps 8239A328/8239A748/8239A930/8239AA98; `work/gaps.py` lists todo gaps inside modeled files.
