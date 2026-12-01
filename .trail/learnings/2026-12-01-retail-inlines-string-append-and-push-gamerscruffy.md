---
title: "Retail inlines string append and push_back only inside loops, so loop sites call a forced-inline copy"
author: Gamerscruffy
date: 2026-12-01
branch: main
cost: { minutes: 42, tokens: 330896 }
id: l-bc2f6bc6
scope: repo
status: active
src: agent
touches:
  - src/shared/fundamental/cLexer.cpp
  - src/shared/fundamental/cString.h
  - src/shared/fundamental/cLexer.h
  - tools/anchors.txt
  - src/shared/fundamental/cFile.h
---

## Decided
Retail's LTCG kept basic_string<wchar_t>::append(count, ch) (821E2D48) and push_back (8213C6F0) out of line at ordinary call sites but inlined them at call sites inside loops (every cLexer handler shows this). Our partial program inlined them everywhere, and no attribute controls inlining per call site. So both are pinned noinline in cString.h with stock bodies, and loop sites call modelling-only __forceinline copies (cString::AppendCharInLoop, cString::PushBackInLoop, cLexer::eatlex_loop). cFile::IsEOF is handled the same way (noinline, plus IsEOF_Inlined for ReadLine and the LocString reader). This took cLexer from 0 to 11 of 12 matched.
Other shapes that matched: comparisons written constant-first (`L'\n' == m_State.nChar`, `0 != iswdigit(c)`) give retail's subf/cntlzw compare against a register holding the constant; NextIsLetter/Symbol/PlusMinus copy nChar into a local first; LexState::operator= returns void; Line/Column are int.

## Tried and ruled out
- /INCLUDE-anchoring append (tools/anchors.txt): an out-of-line copy appears but LTCG still inlines it into eatlex.
- __forceinline on eatlex alone: append then inlines at every site.
- Forcing only _Copy_opt for the state stack's clear(): unchecked_copy, then erase, then clear went out of line one after another; all four had to be forced (and LexState::operator= made noinline) before Reset matched.

## Watch out
- Explicit specialisations must come before any inline code that instantiates the member (C2908). cLexer() and DiscardState are defined after the pins for this reason, and the pins are ordered _Grow -> append -> operator+=.
- A pin on a type used by several files (vector<cString, eMem_System>) must live in cString.h, or another file's implicit instantiation wins.

In the code: src/shared/fundamental/cString.h (pins, AppendCharInLoop, PushBackInLoop), cLexer.h/.cpp, cFile.h (IsEOF_Inlined)
