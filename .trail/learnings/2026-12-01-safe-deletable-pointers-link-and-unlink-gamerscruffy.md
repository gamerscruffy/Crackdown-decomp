---
title: "Safe-deletable pointers link and unlink in the derived template, and retail atexits inline their class destructors"
author: Gamerscruffy
date: 2026-12-01
branch: main
cost: { minutes: 25, tokens: 201384 }
id: l-e5ff7fe5
scope: repo
status: active
src: agent
touches:
  - src/shared/fundamental/cSpew.cpp
  - src/shared/fundamental/cSafeDeletablePointer.h
  - tools/anchors.txt
  - src/shared/explosionmanager/cExplosionEffect.cpp
  - src/shared/fundamental/cRandManager.cpp
  - src/shared/fundamental/cString.cpp
---

## Decided
- cSafeDeletablePointer<T> does the Insert/Remove in its own ctor/dtor body (base only stores m_pPtr, empty virtual dtor). Retail stores the vtable before linking and reloads the vtable constant per member in ~cExplosionEffect: each instantiation's vtable is a distinct symbol that the linker folded to 8207B734. The ctor tests the converted m_pPtr, not the raw T* (testing T* lets LTCG thread the null check). Matched ~cExplosionEffect and Initialise.
- Vec3 needs an explicit operator= assigning the __vector4: the implicit one copies two doublewords, retail uses lvx/stvx.
- Atexit destructors: retail inlines the class destructor into `dynamic atexit destructor for G_X`. ~cSpew must be implicit with vector<wstring>::~vector pinned noinline (82387180); cFundamental needs `__forceinline ~cFundamental() {}` (plain inline is not enough). cFundamental's ctor is specialised to the global: opted out in anchors.txt.
- cVectorip::destroy is __forceinline with `(pFirst++)->~T()` (increment before the virtual call).

## Tried and ruled out
- FormatByteSize (/Od): instruction stream is identical, only stack slots differ (retail: unit 0x60, result 0x80, nGroup 0x9c, nValue 0xa0, nRemainder 0xa8, bMost 0xb0, digits 0xc0, frame +0x20). Renaming locals changes nothing; moving scalar declarations only reorders scalars, which our compiler always places before the cString objects. An extra unused local did not flip the order either.
- cExplosionEffect ctor: retail reloads g_fZero after every float member store; ours loads once. Merging the int/float externs into one struct and defining it in a /GL- object did not bring the reloads back.
- cSpew::RemoveCrashHandler: retail folds G_Spew and the handler from its only caller (823238A8, undecompiled); blocked until that caller exists.

In the code: src/shared/fundamental/cSafeDeletablePointer.h, Vector.h, cVectorip.h, Fundamental.h, cSpew.cpp/.h, tools/anchors.txt, src/shared/explosionmanager/cExplosionEffect.cpp
