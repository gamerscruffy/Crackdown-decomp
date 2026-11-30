---
title: "The object at 8306F348 is cFundamental from Fundamental.cpp, not a platform.cpp object"
author: Gamerscruffy
date: 2026-11-30
branch: main
cost: { minutes: 9, tokens: 203842 }
id: l-cad55061
scope: repo
status: active
src: agent
touches:
  - src/shared/fundamental/cParser.h
  - src/shared/fundamental/cStringStream.h
  - src/shared/fundamental/Fundamental.h
  - src/shared/fundamental/Fundamental.cpp
  - src/shared/fundamental/cFile.h
  - src/shared/fundamental/cFile.cpp
  - tools/pdb_types.py
---

## Decided
Retail's global at 8306F348 (set up by 82377278) is Burn's Fun_Runtime::cFundamental / G_Fundamental, minus Burn's DLC tables (retail size 0x108). The 2007 Release build asserts "Fundamental library already initialised!" in Fundamental.cpp, and 82377278 is Fun_Runtime::Init in the same file. Platform.cpp is a different file: it holds the data file list (asserts "!bDataFileListComplete", "nDataFileCount < DataFileListMax").

## Watch out
- The old "root dir at +0x98" is m_OutputDir; read it through RetOutputDir(). Version.txt is read from m_WorkingDir (+0x7c), not the output dir.
- m_nVersionNumber is a checksum (sum of each character & 0x7f), not a parsed number.
- Burn's free functions name more retail code: BuildLogfileName (82376E90), CleanUpLogFiles (82376FD0), and GetMemoryString(unsigned __int64, unsigned, unsigned, eGetMemoryString_BaseUnit), which is our FormatByteSize (82382488).
- The 2 KB log-name stream is Burn's basic_cStringStream1024<wchar_t> (fixedsizestring_buf at +4, buffer at +0x48, basic_ios vbase at +0x848); the text is read through RetString() at stream+0x40.

In the code: src/shared/fundamental/Fundamental.h/.cpp, cStringStream.h, cParser.h; tools/pdb_types.py on Fun_Runtime::cFundamental.
