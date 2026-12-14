---
title: "When defining a function makes LTCG inline it and un-match its callers, mark it noinline"
author: Gamerscruffy
date: 2026-12-14
branch: main
cost: { minutes: 11, tokens: 127657 }
id: l-c4c61ad0
scope: repo
status: active
src: agent
touches:
  - src/shared/gameobjectmanager/cProtoRegistrar.cpp
---

## Decided
The spawn registrar constructor was left undecompiled because defining it made link-time code generation inline it into every registrar initialiser and lose dozens of matches. Retail calls it out of line, so define it with __declspec(noinline). It then matches and the callers stay matched.
In the code: src/shared/gameobjectmanager/cProtoRegistrar.cpp. Its body needs the hash table insert inlined, but the table's Insert is itself noinline, so cHashTable has a second __forceinline InsertInline.

## Watch out
Check other "defining it un-matches the callers" entries the same way before giving up on them.
