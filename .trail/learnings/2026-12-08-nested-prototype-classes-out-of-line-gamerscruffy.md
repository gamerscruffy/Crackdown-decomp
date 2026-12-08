---
title: "Nested prototype classes: out-of-line base ctor needs noinline; HandleAttributes loop shape still off by a hoisted zero"
author: Gamerscruffy
date: 2026-12-08
branch: main
cost: { minutes: 19, tokens: 153457 }
id: l-6961227e
scope: repo
status: active
src: agent
touches:
  - src/shared/ai/cCharacterEntityIF.h
  - src/shared/ai/cCharacterEntityIF.cpp
  - src/shared/player/cPlayer.h
  - src/shared/rws/attributes.h
  - HANDOFF.md
  - src/shared/player/cPlayer.cpp
  - src/shared/gameobjectmanager/cObjectPrototype.cpp
  - src/shared/gamemanager/cGamePrototype.cpp
  - src/shared/vfx/cSkidMarks.cpp
  - src/shared/fundamental/cSafeDeletable.h
---

## Decided
Prototype classes nest in their owner (X::XPrototype). cCharacterEntityIF's prototype derives from cCharacterInterface's and its constructor is out of line in retail, so it needs __declspec(noinline) under LTCG; then cCharacterEntityIF::MakeNew (the old "byte blocker") and cPlayer::MakeNew match.

## Tried and ruled out
HandleAttributes loops: the separate `pEntry` walker (cSkidMarks/cGamePrototype style) gives 192/232; walking `cursor.m_pEntry` with an inline `IsFinished()` (RWS CAttributeCommandIterator shape, from CD2) gives 220/232. Retail still differs: it keeps a 0 in r31 across the loop and tests `subf/cntlzw` against it. Not solved yet.

## Watch out
Prototype Init overrides return "the word at X", where X differs per TU (Burn: `static RetVal Ret_OK` per TU) while our result.h has one extern Ret_OK, so they are left declared only. 82711D98 already has a PROVISIONAL name (RWS::FindAttributeBlock in rws/attributes.h).

In the code: src/shared/ai/cCharacterEntityIF.{h,cpp}, src/shared/player/cPlayer.h, src/shared/rws/attributes.h (CAttributeCursor::IsFinished).
