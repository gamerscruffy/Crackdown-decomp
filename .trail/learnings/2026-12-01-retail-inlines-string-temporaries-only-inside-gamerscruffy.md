---
title: "Retail inlines string temporaries only inside loop bodies, modelled with raw storage and hand-written tidy"
author: Gamerscruffy
date: 2026-12-01
branch: main
cost: { minutes: 31, tokens: 261859 }
id: l-9abc60a8
scope: repo
status: active
src: agent
touches:
  - src/shared/fundamental/cFile.cpp
  - src/shared/fundamental/cFile.h
  - src/shared/fundamental/cString.h
  - src/shared/fundamental/Memory.h
  - tools/objdiff_map.txt
  - tools/pediff.py
---

## Decided
Retail's LTCG inlines a cString temporary's construction (_Tidy(false)) and destruction (_Tidy(true) with
cAllocator::deallocate) only on loop paths that iterate again; everywhere else they stay out of line, which is
why the global noinline pins exist. Model the loop sites with raw aligned storage + placement new and end the
object with cString::TidyInLoop (InitInLoop for the default-ctor body). Feed the next operation from the
placement-new / function return pointer (retail uses r3), not from the storage address.
Burn's PDB signatures settle shapes: cFile::ReadChar returns char (the int return was the 4-word diff);
8213BDF8 is cStringc(const char*), and callers reuse its returned this.

## Tried and ruled out
DelTree stack slots: re-ordering or hoisting the raw-storage declarations does not change the compiler's slot
assignment (identical output), so slot order comes from usage, not declaration order.
Python string patching through the Bash heredoc silently failed or mangled backslashes (L"\*.*").

## Watch out
cAllocator::deallocate null-checks the pointer (retail's inlined copies do); no matched function regressed.
pediff name matching ignores parameters: a new out-of-line overload (e.g. cStringc(const char*)) needs a
mangled-name line in tools/objdiff_map.txt or it is compared against the other overload's address.

In the code: src/shared/fundamental/cString.h (TidyInLoop, InitInLoop, pins), cFile.cpp (CreateDirTree, DelTree),
Memory.h (deallocate), tools/objdiff_map.txt.
