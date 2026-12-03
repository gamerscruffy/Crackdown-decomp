---
title: "The friend list file ends where the monitored-player class begins, and never-written debug gates must be plain globals"
author: Gamerscruffy
date: 2026-12-03
branch: main
cost: { minutes: 14, tokens: 230835 }
id: l-b4b89948
scope: repo
status: active
src: agent
touches:
  - src/shared/live/XL_cFriend.h
  - src/shared/live/XL_cFriend.cpp
---

## Decided
- XL_cFriend.cpp is retail 824359F0..82436F20: cFriend, cFriendList and the friends' ban-state cache. The singleton built at 82436F88 (XPresenceInitialize(400), Update 82437518) is cMonitorPlayer: its Update calls 82437940, which holds the XL_cMonitorPlayer.cpp string and L"Get list of players size". So XL_cMonitorPlayer.cpp starts at 82436F20 (its element's virtual-base deleting dtor).
- The bytes 82DE2941/42/43 gate the Update of the user-data, friend-list and monitored-player classes. Nothing writes them, so they are modelled as plain non-static globals: a file-static bool that is never written gets constant-folded away and the load disappears.
- The trace called with L"Get list of friends size" is a variadic function in XL_cLive.cpp (2007 Release formats L"Live Log: %s"). Final empties its body, but a variadic function is never inlined, so the call to the bare blr at 82299000 stays.

## Watch out
- A member slot holding a pointer to a member function of its still-incomplete owner needs `class __multiple_inheritance Owner;` declared first. Without it the pointer is the 16-byte unknown-inheritance form. With it, cFriendList's slot lands at +0x98 and every later offset checks out.
- The ban cache's object at +0x38 is a separate helper module (82718220..827187A0, next to SpeedTreeWrapper.cpp; uses malloc/free and XDK calls). Its constructor, destructor, query and poll stay todo until that module is identified.

In the code: src/shared/live/XL_cFriend.h/.cpp, XL_cLive.h/.cpp, utility/XL_U_cSignal.h (cMemberSlot), utility/XL_U_cPtr.h.
