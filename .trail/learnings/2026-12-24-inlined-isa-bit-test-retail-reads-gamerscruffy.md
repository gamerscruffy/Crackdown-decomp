---
title: "Inlined IsA bit test: retail reads a constant pair at 82BAAC1C; modelling it in the shared inline did not match yet"
author: Gamerscruffy
date: 2026-12-24
branch: main
cost: { minutes: 12, tokens: 26748 }
id: l-25e443c9
scope: repo
status: active
src: agent
touches:
  - src/shared/fundamental/cClass.h
  - src/shared/ai/targeting/AiTargetingScalars.cpp
  - src/shared/physics/cVehicle.cpp
  - src/shared/script/ExposeTables.cpp
  - src/shared/ai/ambientcrimemanager/cAmbientCrimeType.cpp
  - src/shared/trigger/CallBack/cCallBackManager.cpp
  - src/shared/audioengine/Platform/AudioPlatform.cpp
---

## Decided
Left the shared inline `cClass::IsA` unchanged. Every RetClass/IsA pair diffs 84/108 bytes because retail does not compute `(1 << bit) & byte`; it loads two words from a constant pair and tests `((pair[1] << bit) & byte) != pair[0]`.

## Tried and ruled out
- Reading the pair as an extern and using `!= pair[0]` made the compiler outline IsA (12 B tail jump), so `__forceinline` is needed.
- With `__forceinline` it inlines (100 B), and with a `? true : false` tail it reaches 96 B vs retail 108. Retail ends with `xori; cmplwi 0; li 0; beq; li 1; clrlwi`, sharing one `li 1` with the same-ID early exit, so the source likely uses one result variable. Not matched.

## Watch out
Editing `cClass.h` forces a rebuild of nearly everything (5+ minutes per probe). Probe with one class file and revert if it does not match.

In the code:
- src/shared/fundamental/cClass.h `IsA`; retail pair at 82BAAC1C ({0,1}); example function cCallBackManager::IsA 8258C028.
