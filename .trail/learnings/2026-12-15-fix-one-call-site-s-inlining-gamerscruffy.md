---
title: "Fix one call site's inlining or float loading locally instead of changing a shared class"
author: Gamerscruffy
date: 2026-12-15
branch: main
cost: { minutes: 47, tokens: 200946 }
id: l-482854c7
scope: repo
status: active
src: agent
touches:
  - src/shared/fundamental/cString.h
  - HANDOFF.md
  - src/shared/gameobjectmanager/cObjectPrototype.h
  - src/shared/fundamental/cLog.cpp
  - src/shared/fundamental/cParser.cpp
  - src/shared/audiologic/Logic/cAudioControlValueProfile.cpp
  - src/shared/rws/attributes.h
  - src/shared/script/ExposeHelper.cpp
  - src/shared/ai/Team/cTeam.h
---

## Decided
When retail calls a constructor out of line at one site and then uses the returned object pointer, give that site a small derived helper with a noinline constructor. Float values read from attributes need the float byte swap, not the integer one, even though the stored bytes are the same.

## Tried and ruled out
Keeping the string constructor out of line everywhere lost three matches. A tag-argument overload adds an argument retail does not pass.

In the code: cStringOutOfLine in src/shared/fundamental/cString.h, used by cLexer::InitString; SwapFloat in the audiologic profile HandleAttributes.
