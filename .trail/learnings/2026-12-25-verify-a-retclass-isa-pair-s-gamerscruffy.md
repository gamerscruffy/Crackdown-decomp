---
title: "Verify a RetClass/IsA pair's owner through the class descriptor global's initializer, not by address neighbours"
author: Gamerscruffy
date: 2026-12-25
branch: main
cost: { minutes: 1, tokens: 1189 }
id: l-05c1d5e0
scope: repo
status: active
src: agent
touches:
  - tools/xref.py
  - tools/dis.py
  - src/shared/trigger/InitialExperience/cInitialExperienceManager.cpp
  - src/shared/trigger/CallBack/cCallBackManager.cpp
---

## Decided
Attribute a RetClass/IsA pair to a class only after resolving the descriptor global it loads to its `dynamic initializer for g_pClass_X` (xref) and reading the class-name string there, because address neighbours can belong to a different class.

## Watch out
The S207 pair at 8258C018/8258C028 was filed under cCallBackManager by adjacency, but it loads 830CCAAC, which belongs to cInitialExperienceManager (cCallBackManager's own global is 830CCAA8). Otherwise a wrong owner passes compile and only shows up as a MATCH failure. 8258C018 had been marked matched, so it went back to functional and needs re-matching in the next full build.

In the code:
- `python tools/xref.py orig/default.pe 0xGLOBAL`, then `tools/dis.py --calls` on the initializer.
- src/shared/trigger/InitialExperience/cInitialExperienceManager.cpp, src/shared/trigger/CallBack/cCallBackManager.cpp
