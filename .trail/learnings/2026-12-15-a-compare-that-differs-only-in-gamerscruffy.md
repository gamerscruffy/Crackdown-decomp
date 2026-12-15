---
title: "A compare that differs only in condition register points at the file's size optimisation pragma"
author: Gamerscruffy
date: 2026-12-15
branch: main
cost: { minutes: 16, tokens: 69061 }
id: l-a053717d
scope: repo
status: active
src: agent
touches:
  - src/middleware/network/CRequestManager.cpp
  - tools/objdiff_map.txt
---

## Decided
When a file is built for size but one function differs from retail only in which condition register a compare uses (or a few register choices), reset to default optimisation around that function alone, and mark its small callees noinline so the default setting does not inline them.
In the code: #pragma optimize("", on) before CRequest::Cancel in src/middleware/network/CRequestManager.cpp, then #pragma optimize("s", on) again; SetStatus is __declspec(noinline).

## Watch out
Automatically added symbol mappings can be wrong for folded template helpers: callers that differ only in call targets show the right address. Check unique matches after any bulk mapping.
In the code: tools/objdiff_map.txt, work/blonly.py, work/fixcalls.py.
