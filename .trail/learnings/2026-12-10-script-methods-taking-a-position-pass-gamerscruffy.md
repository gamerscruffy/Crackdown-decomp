---
title: "Script methods taking a position pass sFloat3 by value, not Vec3"
author: Gamerscruffy
date: 2026-12-10
branch: main
cost: { minutes: 11, tokens: 156947 }
id: l-f48fb957
scope: repo
status: active
src: agent
touches:
  - HANDOFF.md
---

## Decided
Declare by-value position parameters of script methods as sFloat3 and build a Vec3 temporary for the callee. All the cCharacterEntityIF position and target methods matched this way.
A float or other argument the wrapper only passes through leaves no instruction but still takes a register slot, so a gap in the register order is a real parameter.

## Watch out
A member value passed as a later argument must be read into a local first, or it loads after the vector copy instead of before it.

In the code: sFloat3 in cNonGameBase.h; cCharacterEntityIF::IsPositionInViewCone; the cDynamicBody target-query wrappers.
