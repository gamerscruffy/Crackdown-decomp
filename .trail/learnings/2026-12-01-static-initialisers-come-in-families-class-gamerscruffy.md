---
title: Static initialisers come in families; class registrars match for free once the class file exists
author: Gamerscruffy
date: 2026-12-01
branch: main
cost: { minutes: 38, tokens: 163683 }
id: l-ded29eea
scope: repo
status: active
src: agent
touches:
  - src/shared/rws/classfactory.h
  - tools/objdiff_map.txt
---

## Decided
- Retail's ~0x82AF0000-0x82B5xxxx initialiser block is mostly generated per-class boilerplate. Group todo functions by masked instruction shape to find families, then generate them by script.
- `g_pClass_<cls> = <cls>::RetClass();` (40 bytes, 219 of them) and `RWS::CClassFactory::CRegistrar` objects (76/80 bytes, ~192) all byte-match as soon as the class's .cpp exists. Registrar name/ctor shape from Burn's PDB; CD1 passes (class name string, MakeNew, size, false).
- When a MakeNew's __FILE__ is a .h, retail defines it inline in the header: declare it there and put the registrar in a sibling .cpp (which .cpp is a guess unless the initialiser address order says otherwise, e.g. cJammerZone/cRollItGoalZone sit between their game type's initialisers).
- Game types register GOM prototype factories (MakePrototype) through the same registrar: RWS_REGISTERCLASS_FN casts the function pointer.

## Tried and ruled out
- The 60-byte `cString x("D:\\")` (~102) and 84-byte cRandGen (~113) initialiser families are per-TU copies of a header static: same mangled name in every TU, so pediff cannot map them one by one. Leave until TUs exist.

## Watch out
- Sizes above 0x7FFF load as lis+ori; parse both or the registrar diffs (cExplosionManager is 0x91980).

In the code: src/shared/rws/classfactory.h, tools/objdiff_map.txt (`??__E<name>@@YAXXZ ADDR` lines map the initialisers).
