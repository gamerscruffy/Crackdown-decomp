---
title: "Retail reaches several float literals off one shared base register; ours cannot yet, so those functions stay functional"
author: Gamerscruffy
date: 2026-12-08
branch: main
cost: { minutes: 21, tokens: 162272 }
id: l-437d6911
scope: repo
status: active
src: agent
touches:
  - src/shared/ai/Team/cEnemyInfo.h
  - src/shared/ai/Team/cTeam.h
  - src/shared/ai/Team/cTeam.cpp
  - work/ourdis.py
  - src/shared/ai/Team/cMemberInfo.h
  - README.md
  - HANDOFF.md
  - tools/pediff.py
  - src/shared/gameobjectmanager/cNonGameBase.h
  - src/shared/rws/eventhandler.h
---

## Watch out
Retail functions that use several float literals load one lis/addi base (e.g. 820701F0, 8207047C) into a register and reach every literal as an offset from it; our build does a separate lis per __real@ literal, so such functions stay functional even when every other word matches. Not solved yet; reshaping the source (hoisting, locals, ternaries) does not change it.

## Decided
Calling a base-class virtual straight through the derived pointer (pMember->RetScriptPosition()) matches retail's this-adjust without a null check; static_cast<cScriptHost*>(p)->... adds a null check retail lacks. A `cond ? expr : 0` share followed by a separate `!= 0` test reproduced retail's out-of-line zero block.

In the code: cTeam::CalculateMembersPerEnemy 8216F708, cTeam::RetAssignmentScore 8216F968 (src/shared/ai/Team/cTeam.cpp). work/ourdis.py disassembles our linked copy for side-by-side reading.
