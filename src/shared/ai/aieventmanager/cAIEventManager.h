// z:\rtw\depts\prog\libraries\shared\ai\aieventmanager\cAIEventManager.h (part)
// Retail size 0x2208, global at 82DE23A4. Its base chain is not modelled (see docs/BLOCKED.md), so no data members
// are declared. Fields used so far: +0x84 the event list head (cLinkedListItem of the sentinel event at +0x68),
// +0xA8 the number of queued events.
#ifndef CAIEVENTMANAGER_H
#define CAIEVENTMANAGER_H

class cAIEvent;

class cAIEventManager
{
public:
    // retail 82140A40 (133 callers). Queues pEvent after the list head, or destroys it and returns its block to the
    // event pool when the queue already holds more events than pEvent->RetMaxQueuedEvents().
    void Post(cAIEvent* pEvent);
};

// retail 82DE23A4
extern cAIEventManager* g_pAIEventManager;

#endif // CAIEVENTMANAGER_H
