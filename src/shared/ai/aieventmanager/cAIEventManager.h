// z:\rtw\depts\prog\libraries\shared\ai\aieventmanager\cAIEventManager.h (part)
// Retail size 0x2208, global at 82DE23A4. Its base chain is not modelled (see docs/BLOCKED.md), so no data members
// are declared. Fields used so far: +0x84 the event list head (cLinkedListItem of the sentinel event at +0x68),
// +0xA8 the number of queued events.
#ifndef CAIEVENTMANAGER_H
#define CAIEVENTMANAGER_H

#include "script/cSmallBlockAllocator.h"

class cAIEvent;

class cAIEventManager
{
public:
    // PROVISIONAL name: posters skip building an event once this many are queued (inline 0x5DC compare).
    enum { kMaxQueuedEvents = 1500 };

    // PROVISIONAL name: the number of queued events (+0xA8; raw offset until the layout is modelled).
    unsigned int RetNumQueuedEvents() const { return *(const unsigned int*)((const char*)this + 0xA8); }

    // retail 82140A40 (133 callers). Queues pEvent after the list head, or destroys it and returns its block to the
    // event pool when the queue already holds more events than pEvent->RetMaxQueuedEvents().
    void Post(cAIEvent* pEvent);
};

// retail 82DE23A4
extern cAIEventManager* g_pAIEventManager;

// retail 82BACF90 (PROVISIONAL name): the pool every cAIEvent is allocated from.
extern cSmallBlockAllocator g_AIEventPool;

#endif // CAIEVENTMANAGER_H
