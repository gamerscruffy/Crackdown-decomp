---
title: "This-adjusting thunks are written into the tail-call target's owner file, and reg.py args must have no CR"
author: Gamerscruffy
date: 2026-12-25
branch: main
cost: { minutes: 69, tokens: 90732 }
id: l-389a9a95
scope: repo
status: active
src: agent
touches:
  - HANDOFF.md
  - README.md
  - docs/BLOCKED.md
  - functions.csv
  - src/havok/classes/hkConvexTransformShapeClass.cpp
  - src/havok/classes/hkDisableEntityCollisionFilterClass.cpp
  - src/havok/classes/hkEntityClass.cpp
  - src/havok/classes/hkMeshShapeClass.cpp
  - src/havok/classes/hkSerializedDisplayMarkerClass.cpp
  - src/havok/classes/hkTransformShapeClass.cpp
---

## Decided
- A this-adjusting thunk (`subi r3,r3,N; b X`: scalar-deleting-dtor, IsA, RetClass) belongs to the class that owns the tail-call target X, provided a unique non-migrate-only owner .cpp exists. That evidence made ~270 thunks writable.
- Lua rows whose source already exists in src/middleware/lua only need names registered. Match the retail body to the source by field offsets.

## Tried and ruled out
- Scalar-deleting-dtor wrappers, vtable-storing ctors and 12-byte class keys are exhausted. Remaining rows share vtables only with other todo rows or with migrate-only files.

## Watch out
- reg.py args read from a CRLF file write a stray CR into the csv names. Strip CR from the args first.
- reg.py downgrades matched rows to functional. To fill only a name, use work/nm.py.
- The address-name signature audit (work/sigaudit.py) is mostly parser noise: nested calls, folded accessors.

In the code: work/_thk.py, work/_apply.py, work/sigaudit.py, work/nm.py
