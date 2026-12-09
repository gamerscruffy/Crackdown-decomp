---
title: "Allocation line numbers must be retail's literal values, and RWS CMsg's networked flag is a word"
author: Gamerscruffy
date: 2026-12-09
branch: main
cost: { minutes: 29, tokens: 151427 }
id: l-1ae0ea11
scope: repo
status: active
src: agent
touches:
  - HANDOFF.md
  - tools/dis.py
  - tools/build.py
  - src/shared/rws/message.h
---

## Decided
Several near-miss functions differed only by the line number passed to the tracking `new(eMem, __FILE__, line)` / FunMalloc call: our `__LINE__` is our file's line, not retail's. Write the retail line as a literal (read it from the `li r6, N` in tools/dis.py output), as cGlobalLightManager already did.
RWS::CMsg +0x10 (bSendNetworked) is stored with stw in every retail constructor, so it is an int here, not Burn's bool.

## Watch out
`python -I tools/build.py` fails since tools/dis.py exists (it shadows stdlib dis via sys.path[0]=tools). Run builds through `python work/runbuild.py` which imports stdlib dis first.
Pure store-ordering diffs around the inlined allocator (cSkidMarks::InitTextureBuffer, cParticleEffectManager::SetMaxInstances) did not respond to line-number fixes.

In the code: src/shared/rws/message.h, cEmitterNode.cpp (678), cParticleEffectManager.cpp (LoadParticles 1853/1862, SetMaxInstances 809..822).
