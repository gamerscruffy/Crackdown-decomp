---
title: "Save game container requests: content roots are numbered save<N> from a reuse pool, and opening/closing does nothing when no one is signed in"
author: Gamerscruffy
date: 2026-12-05
branch: main
cost: { minutes: 11, tokens: 228803 }
id: l-a530e251
scope: repo
status: active
src: agent
---

## Decided
- Open, close and delete are cIORequest state machines (0 start, 1 wait, 2 done). Root names are "save<N>". N comes from a pool singleton that hands out the highest freed number first, and that shrinks its next-number counter back down when the top numbers are freed.
- When nobody is signed in, cFile::Open only sets m_bOpen = true and cFile::Close only sets it false. No request is queued.
- The open request's slot 4 returns the XContentCreateEx flags: 0x13 (open existing) for reads, 0x12 (create always) for writes. The content size is 0x19000 for saved games.
- In the open request's Poll, ERROR_INVALID_NAME and ERROR_ACCESS_DENIED do the full corrupt-save signal. Any other failure only drops the current save and sets the device-I/O flag04.

## Watch out
- The free-image and delete requests share deleting dtor 82550F50 (an identical fold).
- The matched legacy DeletingDtor_82550858 calls an unresolved extern Dtor_825507F0. It links only because of /FORCE:UNRESOLVED, so don't remove it until the class's own deleting dtor matches.
- The create-always subclass (vtable 820C7DAC) is built only by retail 8254EDC8, which passes an extra r7 = 1 to the matched cFile ctor.

In the code: src/shared/savegame/xenon/SG_X_cIORequest.{h,cpp}, SG_X_cFile.cpp (Open/Close), vtables 820C7D20/7D44/7D68/7DAC/7DC0, pool 8254FDF8.
