# Handoff
Status: 13820 match / 12735 matched rows (committed).
Family: todo `Dtor_<ADDR>` externs of DeletingDestructors.cpp (bodies in src/shared/core/DtorBodies.cpp). List: `python work/dtorlist.py` -> work/dtors.txt (read ~100 lines/call; done to ~line 2680, size 244).
Recipe: `void Dtor_ADDR(void* pObj){ unsigned* pThis=(unsigned*)pObj; ... }`, vtbls as `extern char Vtbl_ADDR[]`, free = `Fun_Runtime::cMemoryBlock block(p, eMemCtorType_X); block.Deallocate();` (X = ctor-type arg: 1=New, 0=None). Compile `compile_one.py`, `reg.py ADDR=Dtor_ADDR`, check `runbuild.py --fn Dtor_ADDR --diff`, bank with `runbuild.py --all --update > work/build_X.txt`.
Idioms: null-guarded `p+N` = `(p != 0) ? p + N : 0`; load globals inside the `if` they feed; unsigned loop counter for cmplwi.
Open near-misses (docs/BLOCKED.md): bodies with an embedded vector/list clear inlined (retail frame larger, this+N cached in r30): 821CA788, 8231F460, 823DC5C8, 82190328, 825AFE48, 82561A68; 824592B0; 82621080; 82741950; also 8251E270, 8253DAC8, 8242B120, 82607990 (vector erase/frames), 821B9EE8.
Next: switch lever. todo=13393 (6.0MB; 100-300B:6881, 300B-1KB:4626, 1-3KB:957) is mid-size logic needing unmodeled owner classes; 2259 `functional` near-misses are cheaper wins (work/near24.txt, frame/register diffs). Dtor_* one-by-one (done to ~line 2680 of work/dtors.txt) has stopped paying off.
Why session gain was small: easy dtor families are exhausted; ~20 dtors stuck on retail frame size/reg order. Try a shared-owner-class family instead.
