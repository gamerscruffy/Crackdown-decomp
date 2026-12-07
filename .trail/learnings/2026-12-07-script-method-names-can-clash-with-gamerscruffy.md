---
title: Script method names can clash with cScriptHost virtuals
author: Gamerscruffy
date: 2026-12-07
branch: main
cost: { minutes: 1, tokens: 617 }
id: l-62f79227
scope: repo
status: active
src: agent
---

## Watch out
cScriptHost declares `virtual const char* RetName() const` (slot +0x10). A class whose exposure registers a script method "RetName" returning something else (cAmbientCrimeInstance 821F74A8 returns its cStringc&) cannot use that C++ name (C2555). Check the class vtable slot +0x10 first (still 82184988 there) and give the script method a PROVISIONAL C++ name (RetCrimeName).
