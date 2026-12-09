---
title: Several near-miss functions resisted every source rewrite we tried
author: Gamerscruffy
date: 2026-12-09
branch: main
cost: { minutes: 42, tokens: 131899 }
id: l-686811fb
scope: repo
status: active
src: agent
touches:
  - HANDOFF.md
  - README.md
  - functions.csv
  - src/shared/ai/cAiPlayer.cpp
  - src/shared/ai/navigationmanager/cGraphSeedPoint.cpp
  - src/shared/ai/targeting/cTargetMarker.cpp
  - src/shared/audiologic/Logic/cAudioControlValueProfile.cpp
  - src/shared/audiologic/Logic/cAudioControllerProfile.cpp
  - src/shared/audiologic/Logic/cAudioEmitterGroupProfile.cpp
  - src/shared/audiologic/Logic/cAudioEmitterOffsetProfile.cpp
---

## Tried and ruled out
- RetHighestPriorityEnemyInfo: the inlined enemy count folds to a mask test whenever the shift result is only compared with zero; only the `end() - begin()` form keeps retail's srawi, but then begin is constant-folded to this+0x80.
- LockAccessToThreads: initializer list, locals first, and the original assignment order all give load/store/load/store; retail loads both handles before storing.
- cConsoleCommand::Add: while/for(;;) rewrites of the list search loop did not move the end-pointer load before the next-node load.
- cDeleteGameObject: local factory pointer and unsigned index change nothing.
- SpinReturnTrue_*: li r3,1 always lands after the emitted `or r8,r8,r8` (plain, local, destructor forms).
## Decided
- The SetBitMask (drop `& 0x7f`) and UpdateFlagged (bool local of a bitfield) fixes work but live in migrate-only HandSmall files, so they were reverted.
In the code: src/shared/ai/Team/cTeam.cpp, src/shared/fundamental/cReadWriteLock.h, src/shared/commandprocessor/cCommandProcessor.h
