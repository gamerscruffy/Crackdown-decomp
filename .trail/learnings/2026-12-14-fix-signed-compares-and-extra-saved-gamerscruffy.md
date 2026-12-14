---
title: "Fix signed compares and extra saved registers at the type and statement level, not with local casts"
author: Gamerscruffy
date: 2026-12-14
branch: main
cost: { minutes: 1, tokens: 1031 }
id: l-3db7b901
scope: repo
status: active
src: agent
---

## Decided
When retail compares unsigned and ours compares signed, change the member and getter type where they are declared, because casting at the use site did not change the emitted compare. When ours saves one register more than retail around a call, force the order the call arguments are computed in, because the compiler computes them right to left and then has to keep an extra value alive.

## Tried and ruled out
Local casts and helper functions alone, because the compare stayed signed.

## Watch out
Changing a shared type needs a full build, because other functions that read it can stop matching.

In the code: cEnemyInfo status is unsigned (cmplwi). IsDamageTolerated (821504C8) matched after sequencing with a comma operator and writing the second test as its own `if (...) return true;`.
