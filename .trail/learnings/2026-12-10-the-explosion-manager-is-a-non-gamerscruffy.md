---
title: "The explosion manager is a non-game object, and its position-based explosion call stays unmatched"
author: Gamerscruffy
date: 2026-12-10
branch: main
cost: { minutes: 20, tokens: 153439 }
id: l-c0aea38a
scope: repo
status: active
src: agent
---

## Decided
- The explosion manager derives from the non-game base class. Retail's script registration copies 8-byte member pointers, which only a multiply derived class produces; the inheritance registrar says the same.
- The two script explosion methods are kept as functional: behaviour is right and the registration function still matches.

## Tried and ruled out
- Declaring the manager as a plain class: the registration function shrank and lost its match.
- Reading the position into three float locals before building the matrix: no change. Retail loads two float constants from one base address, which depends on final data layout.

## Watch out
- The explosion level info header carried its own stand-in for the RenderWare attribute handler class, which clashes with the real header; it now includes the real one with no lost matches.

In the code: cExplosionManager::InitiateExplosion 82374528 (176/152 bytes), InitiateExplosionFromInfo 823745C0 (10 words, argument order), both forward to the unnamed 82374E60.
