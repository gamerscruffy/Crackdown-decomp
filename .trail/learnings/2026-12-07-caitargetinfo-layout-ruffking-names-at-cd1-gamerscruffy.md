---
title: "cAiTargetInfo layout: RuffKing names at CD1 offsets, flag counts per bit"
author: Gamerscruffy
date: 2026-12-07
branch: main
cost: { minutes: 12, tokens: 217302 }
id: l-e2d4109f
scope: repo
status: active
src: agent
touches:
  - HANDOFF.md
  - README.md
  - docs/BLOCKED.md
  - functions.csv
  - src/shared/ai/Team/cTeam.cpp
  - src/shared/ai/Team/cTeam.h
  - src/shared/ai/aieventmanager/cAIEvent.h
  - src/shared/ai/aieventmanager/cAIEventManager.cpp
  - src/shared/ai/aieventmanager/cAIEventManager.h
  - src/shared/ai/aieventmanager/cTeamLeaderChangedEvent.h
---

## Decided
cAiTargetInfo (src/shared/ai/targeting/cAiTargetInfo.h) = cScriptHost (+0) + Network::cNetRoleObject (+0x20, ctor 8231BB08), size 0x100. Method names come from the script exposure 821EC168: pair each name string with the preceding code address (work/frefs.py 821EC168 3524); the 821F4D38..821F4E08 vcall thunks give the virtual slots. Member names are RuffKing's (orig/pdb_refs/ruffking/.../AI/Targeting/cAiTargetInfo.h): RuffKing bool +0x04 maps to CD1 +0x78 up to m_bActive (+0x8E); CD1 inserts m_bLeanOverWall at +0x8F, so later bools shift by 0x75.
+0x99..+0xA9 are NOT RuffKing's m_nFlags: they are 17 per-bit user counts (index = bit of etTargetInfoFlags); SetFlags 821F1AF0 runs the bit's Calc* on the first user. That order names slots +0x58..+0x70 (RuffKing's Calc* order, CalcCombatTargetInfo +0x68 moved in). +0xAA is the reference count.
## Watch out
cAiTargetInfo's owner is reached through m_pTargetStack->m_pOwner (cCharacterEntityIF, still filler); its cScriptHost base is at +0x20, read raw in RetDistance until the base chain is modelled.
The 82BAD5CC loads in the ctor are this TU's g_GlobalConstants copy (CONST_INT_0 / CONST_FLOAT_0), not real globals.
