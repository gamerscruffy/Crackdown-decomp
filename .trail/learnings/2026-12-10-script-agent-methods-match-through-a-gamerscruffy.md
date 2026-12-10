---
title: "Script agent methods match through a brain slot accessor, and a lone float load beside a global needs the offset form"
author: Gamerscruffy
date: 2026-12-10
branch: main
cost: { minutes: 20, tokens: 143027 }
id: l-ab154e45
scope: repo
status: active
src: agent
touches:
  - src/shared/ai/cCharacterEntityIF.cpp
---

## Decided
The AI brain is not modelled (its base is unknown), so script methods reach its preallocated agents through an offset accessor instead of padding a brain class. Agent classes are modelled only as far as the fields and virtual slots touched.
Names: script methods use retail's registrar strings; the set-active-agent helper and agent classes use the Crackdown 2 decomp's names.
In the code: cCharacterEntityIF::RetAgentSlot and SetActiveAgent; src/shared/ai/agents/.
## Tried and ruled out
A separate extern float for the value passed to the wander agents: one instruction short, because retail addresses it as an offset from the Lua int default global. Reading it as that global plus 0x10 matches.
In the active-agent setter, incrementing the change counter in place gives the wrong instruction order; read it into a local, store the agent, then write the counter.
## Watch out
runbuild.py --fn rebuilds on every call, so looping over several names takes minutes.
