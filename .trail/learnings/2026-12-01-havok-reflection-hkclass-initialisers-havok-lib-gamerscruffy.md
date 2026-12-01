---
title: "Havok reflection hkClass initialisers: Havok lib is not LTCG, define tables in-TU when retail addresses them relatively"
author: Gamerscruffy
date: 2026-12-01
branch: main
cost: { minutes: 19, tokens: 141426 }
id: l-03f5a50c
scope: repo
status: active
src: agent
touches:
  - tools/tuflags.txt
  - tools/objdiff_map.txt
---

## Decided
- The 209 `<Name>Class` dynamic initialisers (calls to the hkClass ctor at 82953CE8, a leaf with no .pdata) live in src/havok/classes/<TopLevel>Class.cpp, generated from retail by an argument-emulating script. Nested class globals are named <Outer><Inner>Class; the outer was found from which class's member table references the nested hkClass object (Cinfo -> hkVehicleFrictionDescription by adjacency).
- Member/enum tables are only declared extern unless the initialiser addresses one table relative to another (lis/addi base + addi offset): then retail had both tables in the same TU, so define them there.
## Watch out
- Havok's library was not built with /GL: tables and strings land in definition order only with `/GL-` in tools/tuflags.txt (hkMotionClass.cpp, hkxMaterialClass.cpp). With /GL the relative offset came out wrong.
- hkClassEnum (hkInternalClassEnum) is 12 bytes (name, items, numItems), not 16; the hkClass ctor drops the implementedInterfaces pointer.
- hkClass ctor is defined __declspec(noinline) so LTCG never inlines it into the initialisers.
In the code: src/havok/hkbase/class/hkClass.h, tools/tuflags.txt, tools/objdiff_map.txt (??__E<Name>Class@@YAXXZ lines).
