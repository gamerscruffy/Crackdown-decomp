---
title: Writing Python with escapes through a bash heredoc breaks it
author: Gamerscruffy
date: 2026-11-30
branch: main
cost: { minutes: 19, tokens: 380616 }
id: l-dc79cab4
scope: repo
status: active
src: agent
touches:
  - tools/ghidra_xenon/gen_vmx128.py
  - tools/ghidra_scripts/CreatePdataFunctions.java
  - tools/ghidra_scripts/ImportStats.java
  - tools/pdb_types.py
  - tools/ghidra_xenon/install.py
  - tools/xref.py
  - src/shared/fundamental/cRandGen.h
  - src/shared/fundamental/cRandManager.h
  - src/shared/fundamental/cRandManager.cpp
---

## Watch out
- Python source containing \n, \w or \0 passed through a quoted-in-command bash heredoc came out with real newlines or NUL bytes, which broke gen_vmx128.py, install.py and xref.py. Write such files with the editor tools instead.
- A local hook blocks any command containing the word "del", including Python's `del` statement.
In the code: tools/xref.py, tools/ghidra_xenon/gen_vmx128.py
