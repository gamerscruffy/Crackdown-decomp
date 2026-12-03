---
title: Small leaf functions in vtables have no functions.csv row; disassemble them with ppcdis directly
author: Gamerscruffy
date: 2026-12-03
branch: main
cost: { minutes: 14, tokens: 213365 }
id: l-f6b542c6
scope: repo
status: active
src: agent
touches:
  - functions.csv
---

## Decided
Leaf virtuals (no .pdata) such as a request's state-switch Update or IsComplete are missing from functions.csv, so fn.py refuses them. Write them anyway (the vtable needs them) and name the retail address in the header comment, but they cannot be registered.

## Watch out
Reading code words straight out of orig/default.pe with a hand-rolled section mapper gave garbage for .text; ppcdis reads it correctly.

In the code: tools/ppcdis/target/release/ppcdis.exe orig/default.pe 0x8254FFA8 (cEnumerateDevicesRequest::Update), 0x8254EA20 (IsComplete, state == 3).
