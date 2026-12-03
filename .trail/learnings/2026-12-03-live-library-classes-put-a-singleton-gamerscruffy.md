---
title: "Live library classes put a singleton base first and inherit cUpdate virtually, so the compiler already supplies the gap at +8"
author: Gamerscruffy
date: 2026-12-03
branch: main
cost: { minutes: 20, tokens: 220778 }
id: l-5b538581
scope: repo
status: active
src: agent
touches:
  - src/shared/savegame/xenon/SG_X_cIORequest.cpp
  - tools/objdiff_map.txt
---

## Decided
Live classes that update every frame are written as `class X : public cSingleton<X>, public virtual cUpdate`. Three singletons (cLocalPlayer, cUpdateManager, the cPreference manager) reset to the same base vtable in their destructors. That vtable (820E5958) is the ICF-folded vtable shared by every class whose only virtual is an empty destructor, so the vtable alone never identifies a base.

## Watch out
- Don't add a filler member at +0x08 in a class laid out as vfptr + vbptr followed by an 8-byte-aligned member. MSVC already leaves a 4-byte gap there; a filler shifts every member by 4 while sizeof stays the same. Check offsets with the `char (*p)[offsetof(...)] = 1;` compile-error trick, not with sizeof.
- Retail's constructor for a class with a virtual base drops the most-derived-flag test, because LTCG propagates the only caller's constant. That diff can't be fixed in source.
- Deleting destructors and template `Instance()` functions are only compared once their mangled name is in tools/objdiff_map.txt.

In the code: src/shared/live/utility/XL_U_cSingleton.h, XL_U_cUpdate.h, src/shared/live/XL_cPlayer.h
