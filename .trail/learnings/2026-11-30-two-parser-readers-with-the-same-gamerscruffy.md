---
title: "Two parser readers with the same behaviour are Have vs MustBe, told apart by caller count and body shape"
author: Gamerscruffy
date: 2026-11-30
branch: main
cost: { minutes: 6, tokens: 154553 }
id: l-6a354bd0
scope: repo
status: active
src: agent
touches:
  - src/shared/fundamental/cLexer.h
  - src/shared/fundamental/cLexer.cpp
  - src/shared/fundamental/cParser.h
  - src/shared/fundamental/cParser.cpp
---

## Decided
Retail has two identical-behaviour copies each of the string and identifier readers in cParser. The one with many callers and the early-return shape (`if (!Is..) return false; NextToken(); return true;`) is Have*; the one with one or two callers and the `bool b = Is..(); if (b) NextToken(); return b;` shape is named MustBe* (Burn's MustBe with the Final build's error report compiled out). The MustBe names are provisional.

## Watch out
cParser::Have(etToken, text) in retail compares against a constant _xPUNCT and ignores r4: LTCG folded its only caller's argument. Keep the two-argument signature.
The lexer's comment branch pushes a state and never discards it on success; that is an original bug, not a decompilation slip (verified in the asm at 8237C150..8237C178).

In the code: src/shared/fundamental/cParser.cpp (8237D318/8237D3D0, 8237D2B8/8237D378, 8237D0A0), cLexer.cpp GetNextToken_core.
