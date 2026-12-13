// z:\rtw\depts\prog\libraries\shared\ai\aieventmanager\cAIEventManager.cpp (part)
#include "ai/aieventmanager/cAIEventManager.h"
#include "physics/vehiclepartnames.h"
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
      m_pNextLinked(0)
{
}

// Unlinks and frees pSubscription and every subscription chained after it through +0x38. If the manager is dispatching
// to one of them (+0x21F4), that one and the rest of the chain are left alone and the deferred-unsubscribe flag (+0x21FE)
// is raised instead. Always returns null so callers can clear their handle.
cAIEventSubscription* cAIEventManager::Unsubscribe(cAIEventSubscription* pSubscription) // retail 821E5F20
{
    char* pThis = (char*)this;
    do
    {
        cAIEventSubscription* pNext = pSubscription->m_pNextLinked;
        if (pSubscription == *(cAIEventSubscription**)(pThis + 0x21F4))
        {
            *(bool*)(pThis + 0x21FE) = true;
            return 0;
        }
        pSubscription->Remove();
        pSubscription->~cAIEventSubscription();
        g_AIEventSubscriptionPool.Free(pSubscription);
        pSubscription = pNext;
    } while (pSubscription);
    return 0;
}

void cAIEventManager::SetCurrentSubscription(cAIEventSubscription* pNewCurrentSubscription) // retail 821E5FB8
{
    char* pThis = (char*)this;
    cAIEventSubscription*& pCurrentSubscription = *(cAIEventSubscription**)(pThis + 0x21F4);
    bool& bDeleteCurrentSubscription = *(bool*)(pThis + 0x21FE);
    if (bDeleteCurrentSubscription && pCurrentSubscription != pNewCurrentSubscription)
    {
        cAIEventSubscription* pOld = pCurrentSubscription;
        pCurrentSubscription = 0;
        Unsubscribe(pOld);
        bDeleteCurrentSubscription = false;
    }
    pCurrentSubscription = pNewCurrentSubscription;
    *(bool*)(pThis + 0x21FD) = pNewCurrentSubscription && pNewCurrentSubscription->m_eEventType != -1;
}

void cAIEventManager::SetCurrentEvent(cAIEvent* pCurrentEvent) // retail 821E6020
{
    char* pThis = (char*)this;
    *(cAIEvent**)(pThis + 0x21F8) = pCurrentEvent;
    bool bProcessingEvent = pCurrentEvent && pCurrentEvent->RetType() != -1;
    *(bool*)(pThis + 0x21FC) = bProcessingEvent;
    if (bProcessingEvent)
    {
        // ProcessPendingSubscriptions: file every pending subscription, newest first.
        Fun_Runtime::cLinkedListItem* pItem = ((Fun_Runtime::cLinkedListItem*)(pThis + 0x21B8))->m_pPrev;
        Fun_Runtime::cLinkedListItem* pPending = (Fun_Runtime::cLinkedListItem*)(pThis + 0x21B8);
        while (pItem != pPending)
        {
            Fun_Runtime::cLinkedListItem* pCurrent = pItem;
            pItem = pItem->m_pPrev;
            pCurrent->Remove();
            AddSubscription((cAIEventSubscription*)pCurrent);
        }
        int nType = (*(cAIEvent**)(pThis + 0x21F8))->RetType();
        SetCurrentSubscription((cAIEventSubscription*)((Fun_Runtime::cLinkedListItem*)(pThis + 0xAC + nType * 0x3C))->m_pPrev);
    }
}

void cAIEventManager::AddSubscription(cAIEventSubscription* pSubscription) // retail 821E65F8
{
    char* pThis = (char*)this;
    unsigned int eEventType = pSubscription->m_eEventType;
    pSubscription->Insert((Fun_Runtime::cLinkedListItem*)(pThis + 0xAC + eEventType * 0x3C));
    cAIEventSubscription* pChain = pSubscription->m_pNextLinked;
    sIntVector& rChildTypes = g_IntVectors[eEventType];
    for (int* pChildType = rChildTypes.first; pChildType != rChildTypes.last; ++pChildType)
    {
        cAIEventSubscription* pChild = new (g_AIEventSubscriptionPool.Allocate(sizeof(cAIEventSubscription)))
            cAIEventSubscription(*pSubscription, *pChildType, pChain);
        AddSubscription(pChild);
        pChain = pChild;
    }
    pSubscription->m_pNextLinked = pChain;
}

cAIEvent* cAIEventManager::RemoveEvent(cAIEvent* pAIEvent) // retail 821E6800
{
    // The queue runs through m_pPrev (Post inserts after the head), so the following event is the previous link.
    cAIEvent* pNext = static_cast<cAIEvent*>(pAIEvent->Fun_Runtime::cLinkedListItem::m_pPrev);
    pAIEvent->Fun_Runtime::cLinkedListItem::Remove();
    pAIEvent->~cAIEvent();
    g_AIEventPool.Free(pAIEvent);
    *(unsigned int*)((char*)this + 0xA8) -= 1;
    return pNext;
}

cAIEventSubscription* cAIEventManager::Subscribe(cScriptHost* pSubscriber, unsigned int eEventType,
                                                 cScriptHost* pSourceFilter, unsigned int nUserData) // retail 821E5EB0
{
    cAIEventSubscription* pSubscription = new (g_AIEventSubscriptionPool.Allocate(sizeof(cAIEventSubscription)))
        cAIEventSubscription(pSubscriber, pSourceFilter, eEventType, nUserData);
    pSubscription->Insert((Fun_Runtime::cLinkedListItem*)((char*)this + 0x21B8));
    return pSubscription;
}

// S151 batch3 functions without a modelled class yet: free functions named by retail address.
void* sub_82185520(unsigned int nSize); // retail 82185520 (pool allocate)
void* sub_821E59D0(void* p);
// retail 821E5988
void* sub_821E5988()
{
    void* p = sub_82185520(0x2208);
    if (p)
        return sub_821E59D0(p);
    return 0;
}
