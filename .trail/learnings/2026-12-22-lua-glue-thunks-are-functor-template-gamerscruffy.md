---
title: "Lua glue thunks are functor template instantiations, not a ScriptGlue file"
author: Gamerscruffy
date: 2026-12-22
branch: main
cost: { minutes: 7, tokens: 80094 }
id: l-7de76c5b
scope: repo
status: active
src: agent
touches:
  - src/shared/script/ScriptGlue.cpp
---

## Decided
Glue thunks (Lua binding stubs at 8217B2xx-8217FCxx) belong to the cMethodFunctor_NArg / cConstMethodFunctor templates under shared\script\exposure, not a ScriptGlue.cpp grab-bag.

## Watch out
In the code: src/shared/script/ScriptGlue.cpp is an invented name; migrate out of it, do not append. Evidence: source_paths.txt exposure/*.h list.
