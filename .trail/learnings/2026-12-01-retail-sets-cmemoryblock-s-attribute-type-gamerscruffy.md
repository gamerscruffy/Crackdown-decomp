---
title: "Retail sets cMemoryBlock's attribute type in the constructor body, and Burn-style loops index rather than walk pointers"
author: Gamerscruffy
date: 2026-12-01
branch: main
cost: { minutes: 17, tokens: 169035 }
id: l-10e4eb03
scope: repo
status: active
src: agent
touches:
  - functions.csv
  - src/shared/fundamental/cFile.cpp
  - src/shared/fundamental/cLog.cpp
  - tools/anchors.txt
  - tools/build.py
  - tools/ourasm.py
  - tools/pediff.py
  - src/shared/fundamental/Memory.h
  - src/shared/fundamental/cFile.h
  - src/shared/fundamental/cSpew.cpp
---

## Decided
Source-shape facts that byte matching established:
- cMemoryBlock(const cMemoryAttributes_X&) assigns m_AttributeType in the body (stored after the three vtables). With the init-list form, FunMalloc and XMemAlloc mismatched.
- FunMalloc/FunMalloc_Contiguous pass `nAlignment != 0 ? nAlignment : 16` inline (retail copies the argument to a new register), not an if that rewrites the parameter.
- cFile's NarrowPath is an indexed for loop (pSrc[i]); the pointer-walk form put the copy before the first test.
- cFile::Write is one `return WriteFile(...) && nSize == nWritten;` expression; cLog::Printf sets buffer[998] = 0 after _vsnwprintf_s.

## Watch out
cMemoryBlock(void*, eMemCtorType) compares the header type signed (cmpwi) and loads every header field before storing, which points at `m_Attributes_X = cMemoryAttributes_X(...)` (operator= skips the vptr) and a signed header field. Not tried yet.

In the code: src/shared/fundamental/Memory.h, Memory.cpp, cFile.cpp, cLog.cpp
