---
title: Save game singletons are named by the source line that builds them
author: Gamerscruffy
date: 2026-12-03
branch: main
cost: { minutes: 19, tokens: 258954 }
id: l-67e5f138
scope: repo
status: active
src: agent
touches:
  - src/shared/savegame/cLoadStream.h
  - src/shared/savegame/cLoadStream.cpp
  - src/shared/script/cScriptHost.h
---

## Decided
In the SG_X save-game files, the lazy singleton built at line 40 of a file (the 4th operator new argument) is taken to be that file's own class: cDevice (8254EA68), cDeviceIO (8254F138), cSelectDevice (header, 8254F088). Other singletons in the same file (lines 103, 218, 239) are different classes, so do not name them after the file.

## Watch out
The reset of three SG_X singletons that every failed cLoadStream read inlines is modelled as cDeviceIO::SignalCorruptSave (PROVISIONAL). retail 82744568 starts with li r4,1: it is XNotifyCreateListener, not a label inside VirtualFree. orig/default.pe is laid out by VA: file offset = VA - 0x82000000.

In the code: src/shared/savegame/xenon/
