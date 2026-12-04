---
title: "Particle effect manager layout: RuffKing's offsets shifted by 0x34, then 0x30 after the aligned light vectors; the console commands were already decompiled as…"
author: Gamerscruffy
date: 2026-12-04
branch: main
cost: { minutes: 15, tokens: 217885 }
id: l-4808ab06
scope: repo
status: active
src: agent
touches:
  - src/shared/vfx/ParticleSystem/cParticleEffectManager.h
  - src/shared/vfx/ParticleSystem/cParticleEffectManager.cpp
  - HANDOFF.md
  - functions.csv
  - src/shared/core/cDebugConsoleCommands3.cpp
---

## Decided
- VFX::cParticleEffectManager (0x3F0) uses RuffKing's member list. Offsets are RuffKing's +0x34 up to m_EffectResourceMap (cNonGameBase is 0x100 here), then +0x30 from m_LightDir on, because that Vec3 is 16-byte aligned and absorbs 4 bytes. 0x3F0 is just the end of the last console command (0x3EC) rounded up to 16. There is no extra word, unlike cSkidMarks.
- The effect-resource map uses eMem_Effects (44), from its node allocator 825FC578, not RuffKing's 46.
## Watch out
- Before writing a manager's console commands, search cDebugConsoleCommands*.cpp. unload_particles and enable_particles were already matched there as ConsoleCmd_*, and a raw `void* g_pParticleManager` duplicated ms_pInstance (82D9D8F0). Move them into the class and delete the legacy copies, or two definitions link.
- The build's "N match" total is lower than the matched rows in functions.csv (5210 vs 5213, as before this change). To check for regressions, diff matched rows against HEAD's functions.csv, not the printed total.
In the code: src/shared/vfx/ParticleSystem/cParticleEffectManager.h/.cpp, src/shared/core/cDebugConsoleCommands3.cpp.
