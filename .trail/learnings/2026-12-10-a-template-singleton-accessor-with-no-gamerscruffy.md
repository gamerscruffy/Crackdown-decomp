---
title: A template singleton accessor with no caller needs the whole class instantiated and a map line to be compared
author: Gamerscruffy
date: 2026-12-10
branch: main
cost: { minutes: 12, tokens: 140778 }
id: l-13b79ce1
scope: repo
status: active
src: agent
touches:
  - tools/objdiff_map.txt
  - HANDOFF.md
---

## Decided
For Live singletons nothing calls yet, instantiate the whole class template in the owning source file and list the decorated accessor name with its retail address, since the compare does not pair these by plain name.
In the code: `template class cSingleton<cStorage>;` in XL_cStorage.cpp; ?Instance@... lines in tools/objdiff_map.txt.
## Tried and ruled out
Explicitly instantiating only the Instance member: the link-time build emitted no body.
## Watch out
Only the object size matters for a match, but check it in the diff: the friend ban list needed 4 bytes less filler than its allocation size suggested.
