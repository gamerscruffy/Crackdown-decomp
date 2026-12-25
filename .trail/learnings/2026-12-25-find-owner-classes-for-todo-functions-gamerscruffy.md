---
title: "Find owner classes for todo functions by who loads their vtable, and run the library pipeline in order"
author: Gamerscruffy
date: 2026-12-25
branch: main
cost: { minutes: 1, tokens: 0 }
id: l-8e160265
scope: repo
status: active
src: agent
touches:
  - src/shared/worldmanager/cStaticEnvironment.cpp
---

## Decided
- To find an owner for a todo ctor/dtor body or virtual, list the functions that load the stored vtable address (lis+addi) and take the class of those users; accept only when all users are one class. Hints for addresses >= 82653450 are mostly library or static-init code and are false.
- Library pipeline order: libmatch, libprop, libapply, libscan, then libmark write. Check the match count after the next full build; a wrong library name only shows up as callers failing to match.
## Watch out
- Inserting text with a script at the first "// retail ADDR" marker can land inside the class declaration, where the same comment also appears; anchor on the function definition instead.
In the code: work/vtusers.py, work/vtowner.py, work/vtfind.py, work/libmark.py, src/shared/worldmanager/cStaticEnvironment.cpp.
