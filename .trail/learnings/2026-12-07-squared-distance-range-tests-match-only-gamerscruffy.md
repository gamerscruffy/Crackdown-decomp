---
title: Squared-distance range tests match only with a Vec3 temp and an explicit if/return true/false
author: Gamerscruffy
date: 2026-12-07
branch: main
cost: { minutes: 12, tokens: 109082 }
id: l-dd403ca5
scope: repo
status: active
src: agent
touches:
  - HANDOFF.md
---

## Decided
Range tests that compare a float against vmsum3fp(d, d).x and return bool match retail only when the dot product is stored into a Fun_Runtime::Vec3 local (vDist.m_Vector = __vmsum3fp(d, d)) and the result is returned through `if (fRange > vDist.m_Vector.x) return true; return false;`, with the range on the left of the comparison.

## Tried and ruled out
`return __vmsum3fp(d, d).x <= fRange;` and `return fRange >= ...;` both leave the bool in r11 with a trailing clrlwi and load the two vectors in the wrong order. Binding the virtual results to const Vec3& locals is worse (copies, different prologue).

## Watch out
Write the vsubfp arguments as (other, mine): MSVC evaluates them right to left, so the call on `this`'s object happens first as in retail.

In the code: cDynamicInterestingObject::IsInRange (821FD9C8, <=) and cStaticInterestingObject::IsInRange (821FD1C0, strict <), both MATCH.
