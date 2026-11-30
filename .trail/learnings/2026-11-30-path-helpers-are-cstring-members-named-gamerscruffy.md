---
title: "Path helpers are cString members named from Burn's PDB, and one cString.cpp function is compiled without optimisation"
author: Gamerscruffy
date: 2026-11-30
branch: main
cost: { minutes: 7, tokens: 159379 }
id: l-0d864d30
scope: repo
status: active
src: agent
touches:
  - src/shared/fundamental/cString.cpp
  - src/shared/fundamental/cString.h
---

## Decided
- The path helpers once called AddTrailingSlash/GetParentDirectory are cString members: AppendDirSlash, RemoveDirSlash, GetPath, GetParentDir (names from Burn's Fun_Runtime::cString in the PDB, which also lists Printf, cString(unsigned), cString(float), cString(int)). The 2007 Release build places AppendDirSlash (82D291F0) inside cString.cpp's code range, so they live in cString.cpp.
- Xenon MSVC member functions that return a class take the return slot in r3 and `this` in r4 (seen in c_strc, GetPath). A free function with (ret, const T&) looks identical, so use the PDB to choose.

## Watch out
- Retail 82382488 (FormatByteSize, used by the MemoryUsage dump) is unoptimised code: every local on the stack, size()/ctor/dtor called out of line (8290FF18, 8213C600, 8213C5F0). It is wrapped in #pragma optimize("", off) in our source; keep statement order exactly as the asm shows.
- push_back(ch) on these strings is insert(end(), ch) and rfind(ch) spills ch to the stack and calls rfind(ptr, npos, 1); that is what the out-of-line 8213C750 / 821E27D0 calls are.

In the code: src/shared/fundamental/cString.cpp, cString.h; tracker rows 8213C638, 82186EC0, 821E8A98, 821E8C20, 821E8C80, 82382488, 82386C58, 82386D40, 82386DC0, 823871F8.
