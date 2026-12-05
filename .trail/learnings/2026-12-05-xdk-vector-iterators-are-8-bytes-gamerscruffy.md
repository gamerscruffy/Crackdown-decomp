---
title: "XDK vector iterators are 8 bytes, so a pointer at local+4 is a plain iterator, not a wrapper class"
author: Gamerscruffy
date: 2026-12-05
branch: main
cost: { minutes: 16, tokens: 239571 }
id: l-4a5e52cb
scope: repo
status: active
src: agent
touches:
  - src/shared/savegame/xenon/SG_X_cDevice.h
  - src/shared/savegame/cSaveGame.cpp
---

## Watch out
In the XDK's VC8 STL, _Iterator_base keeps its _Mycont field even with _SECURE_SCL=0. A std::vector iterator is therefore 8 bytes, with _Myptr at +4. Retail often leaves the _Mycont store out, so an 8-byte stack object whose +0 is never written and whose +4 holds the element pointer is just a vector iterator (or a class wrapping one). Don't model the empty +0 as an unknown member.

## Decided
The save-game helpers that skip ahead to the next file of one XCONTENT type are modelled as cContentFileIterator<dwContentType> (PROVISIONAL name), with Skip out of line. cFile+0x10 is m_ContentData.dwContentType: 1 is a saved game and 2 is marketplace content (DLC).

In the code: src/shared/savegame/xenon/SG_X_cDevice.h (cContentFileIterator) and SG_X_cDLC.cpp. Our build emits the _Mycont store, so Skip DIFFs by 16 bytes.
