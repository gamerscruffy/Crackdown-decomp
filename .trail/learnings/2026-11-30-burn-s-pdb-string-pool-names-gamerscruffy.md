---
title: "Burn's PDB string pool names more Fundamental functions than its type records; retail cMutex has no owner field"
author: Gamerscruffy
date: 2026-11-30
branch: main
cost: { minutes: 10, tokens: 181645 }
id: l-32b59e30
scope: repo
status: active
src: agent
touches:
  - src/shared/fundamental/cMultiThreadingLock.h
  - src/shared/fundamental/cMultiThreadingLock.cpp
  - src/shared/fundamental/cFile.h
  - src/shared/fundamental/cFile.cpp
  - tools/pdb_types.py
---

## Decided
- pdb_types.py only dumps type records (class layouts). Method/free-function names that never appear in a class record (static helpers, free functions) still sit in the PDB as plain strings: a regex over the raw PDB bytes for `Fun_Runtime::cFile::[A-Za-z_]+` gave the real names for cFile's helpers (FindFirstFileA, Delete, DelTree, RemoveDirectoryA, CloseHandle, CreateDirectoryA, CreateDirectoryStructure, GetCurrentDirectory...). The ...A suffixes come from Win32 macros, so the source names are FindFirstFile/RemoveDirectory/CreateDirectory. Retail 82378048 (format into 0x400 wchar buffer, output dropped) is Fun_Runtime::_OutputDebugPrintf.
- Retail cMutex is 0x20 (vtable + CRITICAL_SECTION); Burn/Release's m_nLockingThread (+0x20) and its double-lock assert are Release-only. cMultiThreadingLock has no virtual destructor (4 slots: Lock, TryToLock(u), TryToLock(), Release).
## Watch out
- Naming a cFile static member after a Win32 API (FindFirstFile, CloseHandle) hides the global inside the class: call the API as ::FindFirstFileA etc.
- Still provisional and worth renaming from the same pool: cFile::CreateDir/CreateDirTree (-> CreateDirectory/CreateDirectoryStructure), GetExeDir (-> GetCurrentDirectory?).
In the code: src/shared/fundamental/cFile.*, cMultiThreadingLock.*, cSpew.* ; tools/pdb_types.py
