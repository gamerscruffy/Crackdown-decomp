---
title: "cAiPlayer damage lists: 8217AA80 is a std::list find, owner is cAiPlayer"
author: Gamerscruffy
date: 2026-12-06
branch: main
cost: { minutes: 10, tokens: 35512 }
id: l-ac10cce4
scope: repo
status: active
src: agent
touches:
  - functions.csv
  - HANDOFF.md
  - src/shared/ai/Team/cTeam.cpp
---

## Decided
Entity pointers stored in cTeam members/enemies are cGameBase+0x20; objects at ptr+0xBA8 and obj+0xBC8 are the same list (cAiPlayer::m_DamageCaused, cDamageRecordList). Find 8217AA80 has no functions.csv row: declare only.
## Watch out
8217AAE0/8217A930 (lists +0xBDC/+0xBF0, 0xBC8 insert) use a capacity field at +0xC: custom list, not plain std::list.
