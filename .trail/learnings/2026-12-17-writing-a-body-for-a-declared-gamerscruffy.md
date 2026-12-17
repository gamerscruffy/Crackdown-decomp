---
title: Writing a body for a declared-only function can break callers that already matched
author: Gamerscruffy
date: 2026-12-17
branch: main
cost: { minutes: 1, tokens: 1957 }
id: l-f5e768e4
scope: repo
status: active
src: agent
touches:
  - src/shared/live/XL_cMonitorPlayer.cpp
---

## Decided
After giving a previously declared-only function a body, compare the full-build match count; if callers lost their match, wrap the new function in `#pragma optimize("", off)` / `on`.
Why: link-time code generation can see into the new body and changes the code of its callers.
## Watch out
Calling an XDK function the project's library replica does not provide (XUserGetXUID was one, XEnumerate was fine) makes the full link fail with a duplicate symbol error.
In the code: `src/shared/live/XL_cMonitorPlayer.cpp` (cMonitorPlayer::Enumerate); `work/runbuild.py --all --update`.
