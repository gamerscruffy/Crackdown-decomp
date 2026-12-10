---
title: "Script registration names give real method names, but check a batch against an untouched full build"
author: Gamerscruffy
date: 2026-12-10
branch: main
cost: { minutes: 11, tokens: 172851 }
id: l-ab520338
scope: repo
status: active
src: agent
---

## Decided
- Only work on functions whose real name retail proves (the user's rule). The script registration strings are the largest source for todo functions: the string names the method, and the registering class is the owner.
- Methods that take a position by value from script match when written as a three-float struct that builds a vector and calls the vector overload.
## Tried and ruled out
- Writing a route membership test with std::find over the route's weak pointers, and an activity volume query through the manager: both differed from retail, and together with their registration and header changes the build lost 17 unrelated matches. Reverting them brought all of those back.
- Comparing only the new functions' results: the losses were in Lua, memory, file and thread code, nowhere near the edit.
## Watch out
- Build the untouched source and the changed source and compare the matched address sets before keeping a batch.
- A one-argument script method returning a value has no matching helper overload yet, so the registration keeps its stand-in.
In the code: ScriptMethodExposures.cpp, cGameBase::IsInCone, cWorldManager::IsCollisionLoadedAt; reverted cRoute::IsObjectUsingRoute (821C69D8), cNonGameBase::IsInsideAnyActivityVolume (82399E88).
