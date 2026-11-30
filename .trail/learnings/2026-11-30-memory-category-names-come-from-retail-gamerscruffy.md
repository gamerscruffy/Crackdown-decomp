---
title: "Memory category names come from retail's GetMemTypeName table, and the provisional memory budget class is Burn's cMemoryLimit"
author: Gamerscruffy
date: 2026-11-30
branch: main
cost: { minutes: 7, tokens: 189586 }
id: l-b5c1da35
scope: repo
status: active
src: agent
touches:
  - src/shared/fundamental/cString.h
  - src/shared/fundamental/Memory.h
---

## Decided
Retail 823811B0 (a leaf with no .pdata, between FunFree and operator new) is Burn's Fun_Runtime::GetMemTypeName: a jump table returning a wide display name for each eMemType 0..70, "UNKNOWN" otherwise. Those strings are the only surviving names for retail's categories, so the eMemType enum is now named from them (Burn's spelling where Burn has the same category). Retail diverges from Burn at 13 (Pos Marker Inst) and from 25 on (Agency Vehicle GFX/Col were inserted), so Burn's values above 24 are wrong for Crackdown 1.
What earlier sessions called cMemoryBudget is Burn's cMemoryLimit without the event-handler base: m_nLimit[3][72], m_bReported[3][72], m_LastReport, static m_pInstance at 82DE2664. 8237FD10 is MemoryLimitInit and 8237FDE8 (the MemoryUsage.txt dump) is MemoryLimitTerm. The usage readers inlined into them are Burn's RetMemTypeAllocated / RetAverage... / RetMax..., and the padding is cString::PadWith(24, ' ').

## Watch out
Category 0x23 is eMem_System, not a localised-string category; 0x42 is eMem_XTL ("XDK Libraries"). The source order of GetMemTypeName's cases is kept as the order of its return blocks in retail, not numeric order, because that is the order the compiler emits them.

In the code: src/shared/fundamental/Memory.h (eMemType, cMemoryLimit), Memory.cpp (GetMemTypeName, MemoryLimitTerm), cString.h (PadWith, cString(count, ch)).
