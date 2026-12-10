---
title: "Loops over fixed lists match when the end is read once, and some name-search loops stay different"
author: Gamerscruffy
date: 2026-12-10
branch: main
cost: { minutes: 27, tokens: 177643 }
id: l-ca5c74d9
scope: repo
status: active
src: agent
touches:
  - functions.csv
---

## Decided
- Iterate fixed in-place lists with the end cached in the loop header; retail reads it once, and re-reading it each pass costs a match.
- Script method stand-in declarations were left registered; the real class method is added beside them under the same retail name.
## Tried and ruled out
- Keeping the found element in a local across a virtual name call: our build still reloads it from the list, likely because it sees fewer overrides than retail did. Left functional.
- A compare that differs by one word was signedness: make ids and enum fields unsigned.
## Watch out
- A script method returning a bool from a position can differ only because retail knows the leaf lookup it calls leaves a register alone; that cannot match until the lookup exists.
In the code: cGangManager::RetGangInfoByName, RetBossInfoByName, cGangInfo::IsInControl (callee 826A4E70, no functions.csv row), cZoneManager::RetNamedPopulationZone, cTimeOfDay::RemoveTimeOfDayEvent.
