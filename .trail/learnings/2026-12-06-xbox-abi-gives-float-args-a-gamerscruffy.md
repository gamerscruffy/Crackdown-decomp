---
title: Xbox ABI gives float args a GPR slot; Lua files outside middleware/lua need USE_FLOAT
author: Gamerscruffy
date: 2026-12-06
branch: main
cost: { minutes: 27, tokens: 147039 }
id: l-92a9498e
scope: repo
status: active
src: agent
touches:
  - HANDOFF.md
  - README.md
  - docs/BLOCKED.md
  - functions.csv
  - src/shared/ai/AIUtil.cpp
  - src/shared/ai/AIUtil.h
  - src/shared/ai/cCharacterEntityIF.cpp
  - src/shared/ai/cCharacterEntityIF.h
  - src/shared/ai/missionmanager/cMission.cpp
  - src/shared/ai/missionmanager/cMission.h
---

## Watch out
- Retail ExposeSetTableNumber is (owner r3, L r4, key r5, len r6, float value f1): the float is declared LAST, because MSVC PPC consumes a GPR slot for a float param. Declaring it first shifted every GPR arg by one.
- Lua is float-number in retail (TObject 8 bytes). Any non-middleware TU touching L->top directly must #define LUA_USER_H luser_number.h and USE_FLOAT before including lua.h (ExposeHelper.cpp does), or setnvalue stores doubles + frsp.
- The 19 enum exposers in class files stay functional: retail pools float constants behind one r29 base (link-layout dependent).
- work/peek.py reads rdata correctly but wrong for .text/.data (use tools/ppcdis). work/genenum.py + emitenum.py generate enum exposers.
