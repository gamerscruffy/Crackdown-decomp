---
title: Our own linked build already contains many retail functions that only need naming
author: Gamerscruffy
date: 2026-12-13
branch: main
cost: { minutes: 14, tokens: 176290 }
id: l-d19e2c07
scope: repo
status: active
src: agent
touches:
  - work/disours.py
  - work/selfreloc.py
  - work/selfiter.py
  - src/shared/equipment/Weapon/cShrapnelGrenade.cpp
  - src/shared/ai/InterestingObjectManager/cStaticInterestingObject.cpp
  - src/shared/fundamental/Vector.h
  - src/shared/animation/cAnimationProfile.cpp
---

## Decided
Before hand-writing more code, harvest matches from the build itself: template instantiations, small helpers and library code we already compile often sit at unmapped retail addresses. Name a retail callee, vtable slot or loaded function pointer of an already mapped function, keep it only if a byte compare with relocations masked agrees, then confirm with a full build. This added about 800 matches.

## Watch out
A mapped address with no row in the tracker crashes the build's compare step, so add the row and the mapping together and prune the ones that do not match.

In the code: work/selfreloc.py, work/selfiter.py, work/selfunl.py, work/unliter.py.
