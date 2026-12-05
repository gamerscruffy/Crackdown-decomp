---
title: Library template functions emitted inline by our build are only compared once objdiff_map names them
author: Gamerscruffy
date: 2026-12-05
branch: main
cost: { minutes: 11, tokens: 120370 }
id: l-17b9860d
scope: repo
status: active
src: agent
touches:
  - src/shared/audioengine/cAudioSurfaceProfile.cpp
  - HANDOFF.md
  - functions.csv
  - tools/objdiff_map.txt
  - tools/pediff.py
---

## Decided
STL/Dinkumware members (std::locale::~locale, the locale copy ctor, ios_base::clear, a cStringStream scalar deleting destructor) are produced by our own TUs including XDK headers; no source is written for them. Registering the retail address in functions.csv is not enough: the map flags them "f i" and pediff skips those unless tools/objdiff_map.txt has a "<mangled> <ADDR>" line. Overloads (two locale ctors, two clear) share one demangled name, so always map the exact mangled one.

## Watch out
Find the mangled name with grep on build/cd.map before adding it. 82AB50C0 looks like _Wcrtomb but libcpmt's _Wcrtomb is a different (locale-aware) body, so it is not that symbol. Check with: python -I tools/pediff.py build/cd.pe --fn <name> (no relink needed).
