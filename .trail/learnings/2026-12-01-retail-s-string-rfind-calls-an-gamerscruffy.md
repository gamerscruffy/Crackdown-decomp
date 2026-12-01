---
title: "Retail's string rfind calls an LTCG-opaque wmemcmp, so callers re-read the string after it; model it with a non-LTCG helper file"
author: Gamerscruffy
date: 2026-12-01
branch: main
cost: { minutes: 24, tokens: 201326 }
id: l-11a76c3a
scope: repo
status: active
src: agent
touches:
  - src/shared/fundamental/cString.h
  - src/shared/fundamental/cLocalisedString.cpp
  - src/shared/fundamental/cString.cpp
  - src/shared/fundamental/cSpew.h
  - tools/tuflags.txt
  - tools/anchors.txt
  - src/shared/fundamental/cLog.cpp
  - src/shared/fundamental/Memory.cpp
---

## Decided
- Retail basic_string<wchar_t>::rfind (821E27D0) calls wmemcmp (821E2268) and _Myptr (82186EA0) out of line. Because LTCG could not prove rfind leaves memory alone, callers (AppendDirSlash, RemoveDirSlash, GetPath) load size() after the call. Our LTCG proved it pure and hoisted the load.
- Fix: rfind pinned noinline with the stock body, calling StlWmemcmp defined in a file compiled /GL- (tuflags), plus a noinline StlMyptr.
- cString(const basic_string&) is noinline (retail 82620FC0); GetLocalisedPath, which retail inlines, uses a __forceinline tagged overload.
- A function whose only caller passes a constant `this` (G_Spew) only gets folded if it is opted out of the /INCLUDE anchors AND its real caller exists in our build (GameSpewHandler 82320CE8 for the spew handlers).
## Tried and ruled out
- noinline helpers alone (still LTCG-visible): LTCG still sees through them and hoists.
- Tagged noinline ctor for RemoveDirSlash: the tag costs an argument register and the returned this is reused.
- -Ob1 on cThread.cpp or cLog.cpp: each loses one existing match.
## Watch out
- Python text-mode writes on Windows produce CRLF; strip CR before committing.
In the code: src/shared/fundamental/cString.h, cStringNoLTCG.cpp, tools/tuflags.txt, tools/anchors.txt, src/game/GameSpew.cpp
