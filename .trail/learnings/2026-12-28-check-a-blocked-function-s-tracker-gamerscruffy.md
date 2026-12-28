---
title: "Check a blocked function's tracker status before trying to unblock it"
author: Gamerscruffy
date: 2026-12-28
branch: main
cost: { minutes: 33, tokens: 504903 }
id: l-35f37e39
scope: repo
status: active
src: agent
touches:
  - HANDOFF.md
  - README.md
  - docs/BLOCKED.md
  - docs/MIGRATE_ONLY.txt
  - functions.csv
  - src/havok/constraint/ragdoll/hkPoweredRagdollConstraintData.cpp
  - src/havok/constraint/ragdoll/hkRagdollConstraintData.cpp
  - src/havok/shape/hkBoxShape.cpp
  - src/havok/shape/hkMoppBvTreeShape.cpp
  - src/havok/shape/hkStorageMeshShape.cpp
---

## Decided
Treat the blocked list as history, not as a live queue. Look up each address in the tracker before disassembling it, because several entries were solved later and never removed. Entries deferred only for vector maths are now worth retrying: plain intrinsics and vtable calls through casts are enough for a functional version.

## Watch out
An entry saying vector code needs an intrinsics model may be out of date.

In the code: docs/BLOCKED.md entries for 8228A248, 82201B20, 822BAF90, 82334C98 and 822A4B18 are already `functional` in functions.csv. 8230A3E8 and 8230DB88 were unblocked in src/shared/character/cBaseActionIF.cpp using XMVector3Normalize and __vmsum3fp.
