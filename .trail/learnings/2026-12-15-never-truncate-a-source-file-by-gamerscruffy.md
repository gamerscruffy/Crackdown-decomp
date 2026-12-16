---
title: Never truncate a source file by indexing a symbol name after a global rename
author: Gamerscruffy
date: 2026-12-15
branch: main
cost: { minutes: 110, tokens: 538788 }
id: l-21d9b2b1
scope: repo
status: active
src: agent
touches:
  - src/shared/core/cDebugConsoleCommands6.cpp
  - HANDOFF.md
  - src/shared/gameobjectmanager/cGameObjectManager.cpp
  - src/shared/core/HandSmall25.cpp
  - src/shared/rws/message.h
  - src/shared/animation/cAnimationProfile.cpp
  - src/shared/character/cCharacter.cpp
  - src/shared/audiologic/Logic/cAudioBaseProfile.h
  - src/shared/core/cDebugConsoleCommands.cpp
  - src/shared/hud/base/HUD_cTimer.cpp
---

## Watch out
After a sed rename of a symbol, a Python `s[:s.index('void Name()')]` matched the forward declaration near the top and wiped the rest of the file, losing uncommitted work. Anchor edits on the retail address comment, or append with `cat >>`. Commit or back up before scripted rewrites.

In the code: src/shared/core/cDebugConsoleCommands6.cpp (recovered from the session transcript).
