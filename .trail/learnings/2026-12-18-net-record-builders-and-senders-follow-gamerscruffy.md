---
title: Net record builders and senders follow one raw-offset pattern until the owner classes are modeled
author: Gamerscruffy
date: 2026-12-18
branch: main
cost: { minutes: 21, tokens: 157699 }
id: l-ffb76358
scope: repo
status: active
src: agent
touches:
  - HANDOFF.md
  - README.md
  - docs/BLOCKED.md
  - functions.csv
  - src/shared/networkgamemechanics/cNetPlayerSession.cpp
  - src/shared/networkgamemechanics/cNetProp.cpp
  - src/shared/networkgamemechanics/cNetSatchelCharge.cpp
  - src/shared/networkgamemechanics/cNetVehicle.cpp
---

## Decided
Net family functions (prop, player session, vehicle, satchel) are written with raw char* offsets and declared-only sub_ADDR externs. Send functions follow one shape: build the record into a buffer, call SendMessageTo(type, msgId, rec, size), add size to this+4. Receive dispatchers pass r5=r7 (data pointer) to the vtable slot.

## Tried and ruled out
Fully modeling the owner classes now: too many unknown globals (82DE27E4, 82DE3EA0, 82DE2674) to do within the research cap.

## Watch out
Declaring the same sub_ADDR extern with different arities in different files (824637D8: 1 arg in one, 2 in another) may mangle differently. The build passed, but check unresolved externals if it breaks.
In the code: src/shared/networkgamemechanics/cNetProp.cpp, cNetPlayerSession.cpp. Blocked: 824783D8, 8247A0D0 (docs/BLOCKED.md).
