---
title: "cFile reads test end-of-file after reading, and allocation category 0x23 is not specific to localised strings"
author: Gamerscruffy
date: 2026-11-30
branch: main
cost: { minutes: 8, tokens: 176325 }
id: l-fb3cbc0b
scope: repo
status: active
src: agent
touches:
  - src/shared/fundamental/cFile.h
  - src/shared/fundamental/LocString.h
  - src/shared/fundamental/cString.h
  - src/shared/fundamental/Memory.h
  - src/shared/fundamental/LocString.cpp
  - src/shared/fundamental/cFile.cpp
---

## Decided
- The file wrapper used by the .str loader is cFile (cFile.cpp, name from the Release assert "cFile::DoesFileExist"). Its +8 member is a byte-order flag: anything other than 1 makes every read/write byte-swap, so .str files are little-endian on disk.
- Many cFile helpers (Tell, GetSize, Seek, Close, ReadUInt16, IsEOF) are inlined by LTCG into callers in other files while an out-of-line copy also exists; declare them once in cFile.h and note "also inlined".

## Watch out
- cFile::ReadChar and the .str string reader test EOF after the read, so the file's last character is lost (-1 / 0xFFFF). That is original behaviour; keep it.
- Allocation category 0x23 (currently the macro eMem_LocalisedString) is also used by cFile::CreateDirTree's vector<cString>, so the real enum name is probably something more general. Rename the macro once the real name turns up.
- A call to 82742D10 with no arguments after CreateFileA is GetLastError (it jumps to 82746048, which reads the thread's last error); the result is discarded in Final.

In the code: src/shared/fundamental/cFile.h, src/shared/fundamental/cFile.cpp, src/shared/fundamental/LocString.cpp; retail 8237A170..8237AC90, 82382960..82382EE0.
