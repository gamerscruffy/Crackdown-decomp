---
title: "Size the disassembly from the tracker's byte size, or big handlers get silently cut short"
author: Gamerscruffy
date: 2026-12-12
branch: main
cost: { minutes: 24, tokens: 333410 }
id: l-2ed93e4f
scope: repo
status: active
src: agent
touches:
  - HANDOFF.md
  - README.md
  - functions.csv
  - src/shared/audiologic/Logic/cAudioBaseProfile.cpp
  - src/shared/audiologic/Logic/cAudioEmitterProfile.cpp
  - src/shared/audiologic/Logic/cAudioEngineProfile.cpp
  - src/shared/audiologic/Logic/cAudioLandVehicleProfile.cpp
  - src/shared/audiologic/Logic/cAudioPointListProfile.cpp
  - src/shared/audiologic/Logic/cAudioSystemProfile.cpp
  - src/shared/audiologic/Logic/cAudioWheelsProfile.cpp
---

## Decided
Pass tools/dis.py an instruction count of the function's size in bytes divided by 4, taken from functions.csv.

## Tried and ruled out
A rounded-down guess: the output stops with no warning. The point-list attribute handler came out wrong that way (last case read as one more matrix, when it is a comma-separated profile name list).

## Watch out
Both versions compile and leave the build green, because a functional function is not byte-checked.

In the code: tools/dis.py 0xADDR N; cAudioPointListProfile HandleAttributes (822758C0, 720 instructions, first dumped with 600).
