---
title: cAiTargetObjectInfo/CharacterInfo layout and Vec3 return shape
author: Gamerscruffy
date: 2026-12-07
branch: main
cost: { minutes: 10, tokens: 163338 }
id: l-494ab441
scope: repo
status: active
src: agent
touches:
  - HANDOFF.md
  - README.md
  - docs/BLOCKED.md
  - functions.csv
  - src/shared/ai/Team/cMemberInfo.cpp
  - src/shared/ai/Team/cMemberInfo.h
  - src/shared/ai/cCharacterEntityIF.h
  - src/shared/ai/targeting/cAiTargetInfo.cpp
  - src/shared/ai/targeting/cAiTargetInfo.h
  - src/shared/ai/targeting/cAiTargetPositionInfo.cpp
---

## Decided
- cAiTargetObjectInfo (0x160) holds its target as cSafeDeletablePointer<cScriptHost> at +0x150 (m_pPtr +0x15C, no adjust); RetCharacterTarget converts with IsA(cGameBase) then static_cast (host - 0x20).
- cAiTargetCharacterInfo's ctor 821F4FE8 takes the target cGameBase and passes it up as cScriptHost (+0x20, null-checked).
- Per-TU tGlobalConstants copies sit in .data next to the TU's expose tables: object info's at 82BADB14 (CONST_FLOAT_0 = 82BADB24), char info's at 82BADA8C (CONST_FLOAT_0 = 82BADA9C). A DAT_ read at copy+0x10 is CONST_FLOAT_0.
## Watch out
- Vec3-returning no-pdata slots load x/y/z and store w = 1.0f from 820722CC; identical bodies fold across classes (821F6A80/6AA8 shared with cAiTargetPositionInfo, 8213F180 far away).
- Writing header comments through a Python heredoc turns "z:\rtw" into a CR (MSVC error C4335 "Mac file format"); use the Write tool for such lines.
- tools/tsearch.py: a regex with "|" breaks (cmd treats it as a pipe); search one term per call. The CD2 index is not built.
