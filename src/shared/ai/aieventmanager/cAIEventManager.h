// z:\rtw\depts\prog\libraries\shared\ai\aieventmanager\cAIEventManager.h (part)
// Retail size 0x2208, global at 82DE23A4. Its base chain is not modelled (see docs/BLOCKED.md), so no data members
// are declared. Fields used so far: +0x84 the event list head (cLinkedListItem of the sentinel event at +0x68),
// +0xA8 the number of queued events; RuffKing names: +0xAC m_lSubscriptions[141] (sentinel subscriptions, 0x3C each), +0x21B8 m_lPendingSubscriptions, +0x21F4 m_pCurrentSubscription, +0x21F8
// m_pCurrentEvent, +0x21FC m_bProcessingEvent, +0x21FD
// m_bProcessingSubscription, +0x21FE m_bDeleteCurrentSubscription.
#ifndef CAIEVENTMANAGER_H
#define CAIEVENTMANAGER_H

#include "script/cSmallBlockAllocator.h"

class cAIEvent;
class cAIEventSubscription;
class cScriptHost;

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

    // retail 821E5EB0 (RuffKing name): builds a subscription and queues it on the pending list (+0x21B8); it is filed
    // by AddSubscription when the next typed event is processed.
    cAIEventSubscription* Subscribe(cScriptHost* pSubscriber, unsigned int eEventType, cScriptHost* pSourceFilter,
                                    unsigned int nUserData);
    // retail 821E65F8 (RuffKing name): files pSubscription under its event type, plus a chained copy (via +0x38)
    // for every child type of that event type.
    void AddSubscription(cAIEventSubscription* pSubscription);
    // retail 821E5F20 (RuffKing/CD2 name): unlinks and frees pSubscription and its +0x38 chain; callers store the result
    // back over their handle.
    cAIEventSubscription* Unsubscribe(cAIEventSubscription* pSubscription);
    // retail 821E5FB8 (RuffKing name): performs a deferred unsubscribe of the old current subscription, then makes
    // pNewCurrentSubscription current.
    void SetCurrentSubscription(cAIEventSubscription* pNewCurrentSubscription);
    // retail 821E6020 (RuffKing name): makes pCurrentEvent current; for a typed event it first files the pending
    // subscriptions (+0x21B8 list, RuffKing ProcessPendingSubscriptions, inlined) and then starts at the first
    // (oldest) subscription of the event's type.
    void SetCurrentEvent(cAIEvent* pCurrentEvent);
    // retail 821E6800 (RuffKing name): unlinks pAIEvent from the queue, destroys it, returns its block to the event
    // pool and returns the event that followed it.
    cAIEvent* RemoveEvent(cAIEvent* pAIEvent);
    // retail 821E6488 (PROVISIONAL name): dispatches every queued event to its subscriptions, then updates the time
    // budget at +0x2200 from the elapsed AI time.
    void ProcessEvents_821E6488();
    // retail 821E60C8 (PROVISIONAL name): reads one int for the manager's client id (+0x64) from the replay (mode 2: binary
    // reader, mode 4: parser); 0 in any other replay mode or when the stream does not match.
    int ReadReplayInt_821E60C8();
    // retail 821E5DA0 (PROVISIONAL name): destructor body (the deleting destructor is 821E5CC8).
    void DestroyBody_821E5DA0();
    // retail 821E38A8 (PROVISIONAL name): address of the static data block 82DF58CC (vtable 82080D80 slot 5, between
    // ProcessEvents_821E6488 and the script exposures).
    void* RetStaticData_821E38A8() const;
};

// retail 82DE23A4
extern cAIEventManager* g_pAIEventManager;

// retail 82BACF90 (PROVISIONAL name): the pool every cAIEvent is allocated from.
extern cSmallBlockAllocator g_AIEventPool;

// retail 82BACF74 (PROVISIONAL name; RuffKing: cAIEventManager::ms_SubscriptionAllocator): every cAIEventSubscription.
extern cSmallBlockAllocator g_AIEventSubscriptionPool;

#endif // CAIEVENTMANAGER_H
