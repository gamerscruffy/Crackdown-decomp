---
title: Copying the report data pointer to a local does not close the NPC report handler gap
author: Gamerscruffy
date: 2026-12-10
branch: main
cost: { minutes: 4, tokens: 43519 }
id: l-46bf38d1
scope: repo
status: active
src: agent
touches:
  - src/shared/ai/cAiPlayer.cpp
---

## Tried and ruled out
- Copying pData into a local and passing its address to CallMethod: ours grows 296 -> 300 bytes against retail 288 (61 -> 52 words differ), so the shape is still wrong. Reverted.
## Watch out
- Leave the eight NPC report handlers functional until the byte-matching pass.
In the code: cAiPlayer::OnNPCInFriendlyFire (retail 8214E338) in src/shared/ai/cAiPlayer.cpp.
