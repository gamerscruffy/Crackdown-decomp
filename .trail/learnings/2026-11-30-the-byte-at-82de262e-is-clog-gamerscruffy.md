---
title: "The byte at 82DE262E is cLog's commit-requested flag, not a spew crash flag; cLog::Commit sets it inline"
author: Gamerscruffy
date: 2026-11-30
branch: main
cost: { minutes: 4, tokens: 107717 }
id: l-e1027a05
scope: repo
status: active
src: agent
touches:
  - src/shared/fundamental/cLog.h
  - src/shared/fundamental/cLog.cpp
---

## Decided
82DE262E was named g_bSpewCrashing (cSpew.cpp) because cSpew::ShowSpewDialog stores 1 to it before flushing. It is really cLog's flag: cLog::OutputString (buffer full), 82562E28 and ShowSpewDialog all store 1, signal the commit event and wait on the committed event, and the writer thread (LogThread 8237C4F8) only signals "committed" when the flag is set, then clears it. So the inlined cLog::Commit() is { s_bCommitRequested = true; RetCommitEvent().Signal(); RetCommittedEvent().WaitOn(); } and g_bSpewCrashing is gone.

## Watch out
Retail cLog is 0x25c, not Burn's 0x268: retail cMutex is 0x20 (no m_nLockingThread), so the mutexes sit at +0x210/+0x230, the event at +0x250 and m_bDeleteMe at +0x258. Buffers are allocated with the inlined AllocateNormal(n*2, 16, eMem_Default), not operator new[].

In the code: src/shared/fundamental/cLog.h, cLog.cpp, cSpew.cpp
