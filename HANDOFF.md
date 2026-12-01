# Handoff (2026-11-30, session 26: XDK byte matching, cRandManager module)
- STATUS: **110 matched** (was 109). `python -I tools/build.py`. cRandManager::Create matched (chained `pMgr = g = new`).
- Pin added: list<cRandGen*>::_Insert noinline (retail 82384160, shared by 4 callers) in cRandManager.cpp.
- Blocked: Register/Unregister differ only by retail's `stw r3,home` spill of unused `this`. Bodies on `this` +
  real callers + anchor opt-out reproduce the global load via LTCG but not the spill (same as LookupString).
  Tried: const& bind of this, __noop, __assume, static w/ explicit mgr param, accessors, global/placement callers.
- cRandGen ctors (823782A8/82378308) need game-side callers to be emitted (inline in cRandGen.h).
- orig/default.pe does NOT map to retail VAs used by build.py/fn.py (pediff.Image read garbage at 82378150).
- NEXT: cMemoryBlock functional rows (AllocatePhysical, Allocate, ctor, Deallocate, SizeActual).
- Untracked `tools/xdk_fake_vs2005.ps1` and stray file `105`: still ask user.
