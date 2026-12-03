---
title: Retail inlines an invalid-id guard before every RWS LinkMsg call; the debug page handler base is a registered class
author: Gamerscruffy
date: 2026-12-03
branch: main
cost: { minutes: 18, tokens: 209037 }
id: l-ab32b941
scope: repo
status: active
src: agent
touches:
  - HANDOFF.md
  - functions.csv
  - src/shared/rws/eventhandler.h
  - src/shared/rws/message.h
  - src/shared/graphicaldebug/cDebugPageHandler.cpp
  - src/shared/vfx/cSkidMarks.cpp
---

## Decided
- RWS LinkMsg: every retail caller loads the CEventId's pointer, compares it with the word at 831A4BD8 and calls 827102D0 only when they differ. Burn's eventhandler module names 831A4BD8 as the file-static CEventId ERROR_NOT_A_VALID_MESSAGE_ID, and 827102D0 is the static CEventHandler::LinkMsgToEventHandler (it returns bool 1 and bumps the id's linked count). So model LinkMsg as the member that does `if (Id != ERROR_NOT_A_VALID_MESSAGE_ID) LinkMsgToEventHandler(this, Id, fmt, priority)`, defined in the event handler's .cpp so that LTCG inlines it. Final drops the format argument: retail passes only (handler, &id, 0x8000). UnLinkMsg is 827101E0.
- cDebugPageHandler (class size 4) derives from Fun_Runtime::cRegisteredClass. Its base vtable 820A1B44 is [RetClass const, IsA, dtor]. A derived class's table for that base holds adjustor thunks at 826010xx/826011xx that jump to the derived RetClass/IsA/deleting dtor. Those thunks are not overrides of RenderDebugPage.
## Watch out
- A class with a static accessor named RetClass() can't also override the virtual RetClass() const. Rename the static one (CD2/RuffKing: StaticCreateClass) and its functions.csv row together.
- The 0x404 passed as FunMalloc_Contiguous's attributes is PAGE_READWRITE | PAGE_WRITECOMBINE, not MAKE_XALLOC_ATTRIBUTES.
In the code: src/shared/rws/eventhandler.h, src/shared/rws/message.h, src/shared/graphicaldebug/cDebugPageHandler.cpp, src/shared/vfx/cSkidMarks.cpp
