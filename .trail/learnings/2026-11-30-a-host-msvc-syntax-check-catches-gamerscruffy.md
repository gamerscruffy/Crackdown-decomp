---
title: "A host MSVC syntax check catches compile errors in the decomp sources, but it can never byte-match"
author: Gamerscruffy
date: 2026-11-30
branch: main
cost: { minutes: 1, tokens: 12017 }
id: l-a6316c8d
scope: repo
status: active
src: agent
---

## Decided
The user's VS 18 BuildTools (MSVC 14.44/14.50, x86/x64/ARM) is used only for a syntax-only pass (cl /Zs) over src, through tools/syntax_check.bat with a stub xtl.h. It targets the wrong CPU and is a far newer compiler, so it says nothing about byte matching; functions stay at "functional" until the XDK 2.0.4802 Xenon compiler is supplied.

## Watch out
The first run found an include bug that review by eye had missed (cRandGen.h used ASSERT without including Memory.h), so run the check after every edit. C4291 warnings (placement operator new without a matching delete) are expected, because retail has none.

In the code: tools/syntax_check.bat, tools/syntax_stub/xtl.h.
