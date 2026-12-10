---
title: "A caller can stay unmatched until the function it calls is defined, because link-time code generation uses its register use"
author: Gamerscruffy
date: 2026-12-10
branch: main
cost: { minutes: 1, tokens: 3236 }
id: l-5ac68a5d
scope: repo
status: active
src: agent
---

## Decided
Leave such callers as functional until the callee is written, because contorting the caller cannot change how a declared-only callee is treated.
## Tried and ruled out
Declaring the callee only fails to match: retail keeps values in volatile registers across the call because link-time code generation sees what the callee clobbers, while ours saves them in non-volatile registers and comes out 16 bytes larger.
## Watch out
It looks like a wrong signature, but the difference is only register saving, so check for that first.
In the code: cCharacterEntityIF::EquipItem (821583B8) calls the equip agent's set-item method (8218D668), declared only.
