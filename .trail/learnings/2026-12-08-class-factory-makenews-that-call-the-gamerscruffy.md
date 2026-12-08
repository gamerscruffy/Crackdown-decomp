---
title: Class-factory MakeNews that call the non-game-base prototype constructor match as a nested prototype class
author: Gamerscruffy
date: 2026-12-08
branch: main
cost: { minutes: 17, tokens: 153358 }
id: l-f819b59c
scope: repo
status: active
src: agent
touches:
  - work/proto_scan.py
  - HANDOFF.md
---

## Decided
Retail MakeNews that allocate 0x70+ bytes with eMem_Prototype, call GOM::cNonGameBasePrototype's out-of-line constructor (82399FC8) and then store two vtables (own at +0, the streaming client's 820BF55C at +0x18) are a per-class prototype, as in CD2 (AIBehaviour::AIBehaviourPrototype). Model it as a nested class `X::XPrototype : public GOM::cNonGameBasePrototype` with an inline constructor, at least one declared virtual override (Init at +0x14 is the usual one), and MakeNew inline in X's header returning `new(eMem_Prototype, __FILE__, line) XPrototype(attr)`. Extra members (cCharacterInterface's word at +0x70) go in the constructor's init list.

## Watch out
Identical prototype vtables are folded by the linker (cVehicleController and CCarController share 820D3DE0), so two classes may legitimately point at one table. Vtable contents don't affect the MakeNew match; only the constructor shape does.

In the code: src/shared/vehiclecontroller/cVehicleController.h, CarController.h, src/shared/character/cCharacterInterface.h; scan script work/proto_scan.py. A second family uses base ctor InitVT7C058 (82159BF8) instead (cPlayer, cTargetMarker).
