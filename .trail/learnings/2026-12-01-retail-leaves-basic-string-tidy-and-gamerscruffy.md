---
title: "Retail leaves basic_string _Tidy and the const-char ctor out of line, so cString.h pins them noinline with the stock bodies"
author: Gamerscruffy
date: 2026-12-01
branch: main
cost: { minutes: 20, tokens: 205839 }
id: l-7f764ef3
scope: repo
status: active
src: agent
touches:
  - tools/pediff.py
  - src/shared/fundamental/cString.h
  - src/shared/fundamental/cLocalisedString.cpp
  - tools/anchors.txt
---

## Decided
Retail calls basic_string<wchar_t, cAllocator>::_Tidy (8213BFF8) from 3263 sites and basic_string(const wchar_t*) (8213BF98) out of line; our small LTCG program inlined both, which broke every function that constructs or destroys a cString. cString.h now has explicit specialisations of _Tidy and basic_string(const T*) for wchar_t and char that copy the VS2005 <xstring> bodies verbatim and only add __declspec(noinline). This took the build from 71 to 81 matches with no regressions.
pediff now accepts switch jump-table words when both point at the same offset from their own function start (they are absolute addresses, so they never compared equal before).

## Tried and ruled out
- tuflags -Ob1 on cString.cpp: no change (wmemcmp, _Tidy are __inline / in-class, so /Ob1 still inlines them).
- Linking a /GL- object with an out-of-line wmemcmp: LTCG still uses the IL copy.
- Anchoring _Tidy with /INCLUDE (tools/anchors.txt): no change.
- Making cAllocator's copy ctor implicit to drop the 16-byte dead slot in cString(float/unsigned): no change. Removing the default ctor too doesn't compile, because the template converting ctor blocks the implicit one.

## Watch out
- Retail is not uniform: cLocalisedString::Term inlines _Tidy inside `delete pString`, so Term cannot match while the pin is global.
- A string temp built as `cString::MyBase(L"...") + f() + L"..."` evaluates f() first (right to left); `cString(L"...")` on the left did not (GetLocalisedPath).
- Retail also keeps basic_string::clear (821E8BA0, 12 callers) out of line and inlines vector::resize into _Insert_n; both are unmodelled.

In the code: src/shared/fundamental/cString.h (specialisations above class cString), tools/pediff.py compare(), src/shared/fundamental/cLocalisedString.cpp
