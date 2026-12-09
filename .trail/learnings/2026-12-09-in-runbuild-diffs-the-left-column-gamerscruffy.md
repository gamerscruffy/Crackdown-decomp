---
title: In runbuild diffs the left column is ours and the right is retail; near-miss MakeNews that stay unmatched
author: Gamerscruffy
date: 2026-12-09
branch: main
cost: { minutes: 1, tokens: 1793 }
id: l-3ba4cbcb
scope: repo
status: active
src: agent
touches:
  - HANDOFF.md
  - README.md
  - functions.csv
  - src/shared/activitymanager/SpawnPoint/cSpawnPoint.cpp
  - src/shared/ai/InterestingObjectManager/cStaticInterestingObject.cpp
  - src/shared/ai/streaming/cStreamingDataHolder.cpp
  - src/shared/audioengine/cAudioSurfaceProfile.cpp
  - src/shared/audiologic/Logic/cAudioCharacterSurfaceProfile.cpp
  - src/shared/audiologic/Logic/cAudioCueListProfile.cpp
  - src/shared/audiologic/Logic/cAudioPositionProfile.cpp
---

## Watch out
In `runbuild.py --fn X --diff`, the left hex column and the "N/M" size are ours and the right column (with the disassembly and `-> sub_` names) is retail. Misreading it sent two attempts the wrong way (prologue helper vs manual save, extra loads).
A raw-pointer float store block that retail addresses through a base register (`addi r11,r31,0x60` then `stfs 4(r11)`) did not reproduce with an Init() helper, a struct member, placement new or `__assume`. Placement new also adds a null check retail lacks.

## Tried and ruled out
bsearch: merging the three EINVAL checks into one `if` (308 insns vs 288) and three separate validate blocks (340) both missed; retail's layout puts one shared error block before the loop.
cSpawnPoint, cExplosivesSkillProfile, cTransformingTruck, cWaterProfile: only store-scheduling differences remain; source reorderings and `volatile` did not move them.

In the code: Decomp/work/runbuild.py, Decomp/src/shared/crt/bsearch.cpp, Decomp/src/shared/audiologic/Logic/cAudioPositionProfile.cpp.
