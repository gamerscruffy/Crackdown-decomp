---
title: "AI memory records are small derived classes, and which constructor stays out of line decides the match"
author: Gamerscruffy
date: 2026-12-10
branch: main
cost: { minutes: 21, tokens: 134030 }
id: l-014ed6d1
scope: repo
status: active
src: agent
touches:
  - src/shared/ai/cAIMemory.h
---

## Decided
- The AI memory remember functions only match when each record is a derived class with no extra data (its vtable folds into the base one, which explains the doubled vtable store). Characters and corpses call an out-of-line constructor; the damage record derives from that same class; threat objects and vehicles inline theirs.
- A recall that retail inlines needs a separate force-inlined find that returns the record pointer, not a bool.
## Tried and ruled out
- One shared record class for all four lists: the constructor was inlined or called in the wrong places.
- Force-inlining the damage record constructor: 192 bytes against retail's 124.
- Remembering threat objects and inoperable vehicles still differs only in store order; left functional.
## Watch out
- Script registration strings give real names for the whole block of methods around one you are matching, including leaf functions missing from the tracker.
In the code: src/shared/ai/cAIMemory.h (cAIEntityRecord, cAIObjectRecord, FindInline), cAiPlayer.cpp 8214BD00-8214C278, ScriptMethodExposures.cpp table 82149248.
