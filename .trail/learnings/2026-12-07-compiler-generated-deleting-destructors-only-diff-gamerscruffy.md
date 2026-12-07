---
title: Compiler-generated deleting destructors only diff when listed in objdiff_map.txt
author: Gamerscruffy
date: 2026-12-07
branch: main
cost: { minutes: 14, tokens: 227981 }
id: l-229e9f61
scope: repo
status: active
src: agent
touches:
  - HANDOFF.md
  - README.md
  - docs/BLOCKED.md
  - functions.csv
  - src/shared/ai/ambientcrimemanager/cAmbientCrimeInstance.cpp
  - src/shared/ai/ambientcrimemanager/cAmbientCrimeInstance.h
  - src/shared/ai/ambientcrimemanager/cAmbientCrimeInstanceInfo.cpp
  - src/shared/ai/ambientcrimemanager/cAmbientCrimeInstanceInfo.h
  - src/shared/ai/ambientcrimemanager/cAmbientCrimeManager.h
  - src/shared/ai/targeting/AiTargetingScalars.cpp
---

## Watch out
`??_G` scalar deleting destructors registered in functions.csv never appear in the build log until a line
`??_GcClass@@UAAPAXI@Z ADDR` is in tools/objdiff_map.txt (pediff counts map "f i" symbols only then).
Add it with `python -I tools/comdat_map.py <Class> N=0xADDR` (index from its listing). S103: 821FAE50 and 821F5090 went straight to MATCH once mapped.
