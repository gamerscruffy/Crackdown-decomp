---
title: Null-entry handlers in net player session records keep the original unchecked deref
author: Gamerscruffy
date: 2026-12-18
branch: main
cost: { minutes: 1, tokens: 986 }
id: l-985b33ad
scope: repo
status: active
src: agent
---

## Decided
Record-apply handlers that look up a peer entry in the session list and use it without a null check are kept as-is and marked ORIGINAL BUG, because the retail code derefs it unchecked and fixing it would change behavior and break matching. Send-record builders that leave trailing bytes unfilled are kept the same way.

## Watch out
trail check flags prose in HANDOFF.md/BLOCKED.md as conflicts by word match, otherwise-clean commits show false positives, so say so in the commit message.

In the code: cNetPlayerSession.cpp, ApplyMarkRecord_82473A50, ApplyPeerRecord_824738D0, AddPeerEntry_82470F18, SendPeerRecord98_82473DB8.
