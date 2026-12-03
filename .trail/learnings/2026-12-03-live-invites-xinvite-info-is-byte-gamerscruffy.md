---
title: "Live invites: XINVITE_INFO is byte-packed, one-argument signals pass the argument to slots, and the friend list lives in XL_cFriend.cpp"
author: Gamerscruffy
date: 2026-12-03
branch: main
cost: { minutes: 25, tokens: 177604 }
id: l-8b44beeb
scope: repo
status: active
src: agent
touches:
  - src/shared/live/utility/XL_U_cSignal.h
  - src/shared/live/XL_cInvite.h
  - src/shared/live/XL_cInvite.cpp
  - HANDOFF.md
  - tools/objdiff_map.txt
---

## Decided
- XL_cInvite.cpp holds two singletons: an accepted-invite listener (0x90, virtual cUpdate) and an XInviteSend queue (0x70, non-virtual cUpdate at +4). Both class names are provisional: retail has no class strings, and the 2006 asserts only give "HasInvite()" and a local named Invite.
- A signal whose Emit takes an argument is a separate template (cSignal1<tArg>, same 0x24 layout as cSignal). Retail Emit 82458970 passes r4 straight through to every slot's slot-1 call.

## Watch out
- XINVITE_INFO and XONLINE_FRIEND are declared under #pragma pack(1) in xonline.h. That is why the invite sits at +0xA right after two bools, and why the friend element's dwFriendState sits at an odd offset (+0x1E). Don't "fix" these offsets with filler.
- The byte at 82DE2925 that gates the invite sender's Update is only ever read, never written. It sits next to g_bToggledebuginput (82DE2924), so treat it as a file-static debug bool, not as an unknown class.
- The friend-list singleton (Instance 82458B88, ctor 82435B78, 0xD0 bytes) belongs to XL_cFriend.cpp. Retail has no such path string. The anchor is the 2007 Final build, where the XL_cFriend.cpp string is used at 8248841C next to the mapped ctor 82487DE0.

In the code: src/shared/live/XL_cInvite.h/.cpp, src/shared/live/utility/XL_U_cSignal.h (cSignal1); tools/objdiff_map.txt maps the template and deleting-dtor symbols.
