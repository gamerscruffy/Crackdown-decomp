// z:\rtw\depts\prog\libraries\shared\ai\aieventmanager\cAIEventManager.cpp (part)
#include "ai/aieventmanager/cAIEventManager.h"
#include "ai/aieventmanager/cAIEvent.h"
#include "ai/aieventmanager/cAIEventSubscription.h"
#include "script/cSmallBlockAllocator.h"

unsigned int cAIEventSubscription::ms_nNextID; // retail 82DF62B0

void cAIEventManager::Post(cAIEvent* pEvent) // retail 82140A40
{
    char* pThis = (char*)this;
    if (pEvent->RetMaxQueuedEvents() < *(unsigned int*)(pThis + 0xA8))
    {
        pEvent->~cAIEvent();
        g_AIEventPool.Free(pEvent);
    }
    else
    {
        // The list head is the cLinkedListItem of the sentinel cAIEvent at +0x68 (the null guard is retail's).
        cAIEvent* pSentinel = (cAIEvent*)(pThis + 0x68);
        pEvent->Insert(pSentinel);
        *(unsigned int*)(pThis + 0xA8) += 1;
    }
}

cAIEventSubscription::cAIEventSubscription(cScriptHost* pSubscriber, cScriptHost* pSourceFilter, unsigned int eEventType,
                                           unsigned int nUserData) // retail 821E69E0
    : m_pSubscriber(pSubscriber),
      m_pSourceFilter(pSourceFilter),
      m_eEventType(eEventType),
      m_nUserData(nUserData),
      m_nID(ms_nNextID++),
      m_nUnknown38(0)
{
}
