---
title: A destructor that stores only the base vtable does not identify its class
author: Gamerscruffy
date: 2026-12-17
branch: main
cost: { minutes: 1, tokens: 1653 }
id: l-5a830109
scope: repo
status: active
src: agent
touches:
  - src/shared/character/cGameDamageProfile.cpp
---

## Decided
Name a deleting destructor only when it stores a vtable belonging to that class. When the derived store is optimised away and only the attribute-handler base vtable is left, keep the function todo. A candidate owner shared by many destructors is a base class, not the owner.

## Tried and ruled out
Attributing such a destructor to the game damage profile: it clears a global that sits next to, but is not, that profile's list pointer, so the attribution was reverted.

## Watch out
A successful link does not show a global name is right. Compare the address retail uses, and search for that address before adding a new extern.

In the code: `src/shared/character/cGameDamageProfile.cpp` (822C5FD0 clears 82DE258C; the profile list is 82DE259C); base vtable 82075144; candidates come from `work/dd2.py`.
