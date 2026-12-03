---
title: "Script-visible classes cannot be newed until cScriptHost gets its virtual RetClass and IsA, which clash with the generated static RetClass"
author: Gamerscruffy
date: 2026-12-03
branch: main
cost: { minutes: 18, tokens: 212595 }
id: l-d6d7e021
scope: repo
status: active
src: agent
touches:
  - src/shared/savegame/xenon/SG_X_cPtr.h
  - src/shared/savegame/cSaveGame.h
  - src/shared/savegame/cSaveGame.cpp
  - HANDOFF.md
  - tools/gen_classaccessors.py
---

## Watch out
Every cScriptHost subclass (cLoadStream, cSaveStream, ...) is abstract in our tree because cRegisteredClass's RetClass() const / IsA() are pure and nothing overrides them. Any function that does `new cLoadStream` fails to compile. C++ forbids adding a virtual `RetClass() const` to a class that already has the generated static `RetClass()` (same name, same parameters), so the fix is a rename of the static accessor (CD2 uses StaticCreateClass / ms_p<Class>Class). The user deferred that rename on 2026-12-02: ask before doing it.

## Decided
Retail layout to model, from cLoadStream's ctor and vtables: primary table slots are dtor, RetScriptTypeRegistration (class-specific), OnEvent, RetScriptPosition, RetName, RetDebugString (as CD2's include/fun_runtime/scripthost.h). The cRegisteredClass table at +0x14 is shared by many classes: RetClass and IsA read one fixed class pointer.

In the code:
- cLoadStream vtable 820C7CC0, cRegisteredClass table 8207C2F0 (82185510 RetClass, 821854A0 IsA), OnEvent 8255D010, RetDebugString 8255D280.
- Blocked: cSaveGame 8254D9F8, 8254DBF8, 8254DD50, 8254DDC8, 8254DE40, 8254DFF0, 8254E728 (see HANDOFF).
- Static accessor generator: tools/gen_classaccessors.py.
