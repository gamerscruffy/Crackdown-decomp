// AI::cAIEventSubscription (RuffKing: AI/Event/cAIEventSubscription.h, size 0x38). Retail size 0x3C, allocated
// from g_AIEventSubscriptionPool by cScriptHost::Subscribe (8255D0B0). Unlike RuffKing, both the subscriber and the
// source filter are cSafeDeletablePointers to cScriptHosts (their vtables fold to 8207B734 and they link into the
// target's list at +4), and retail adds a serial ID (+0x34) and a zeroed word (+0x38).
#ifndef CAIEVENTSUBSCRIPTION_H
#define CAIEVENTSUBSCRIPTION_H

#include "fundamental/cLinkedListItem.h"
#include "fundamental/cSafeDeletablePointer.h"
#include "script/cScriptHost.h"

class cAIEventSubscription : public Fun_Runtime::cLinkedListItem
{
public:
    // retail 821E69E0 (no .pdata). Primary vtable 82080C6C. Retail calls it out of line from Subscribe.
    __declspec(noinline) cAIEventSubscription(cScriptHost* pSubscriber, cScriptHost* pSourceFilter,
                                              unsigned int eEventType, unsigned int nUserData);
    // Inlined into cAIEventManager::AddSubscription (821E65F8): a copy of rParent for the child event type eEventType
    // that keeps rParent's ID and links onto the chain pNextLinked.
    cAIEventSubscription(const cAIEventSubscription& rParent, unsigned int eEventType,
                         cAIEventSubscription* pNextLinked)
        : m_pSubscriber(rParent.m_pSubscriber),
          m_pSourceFilter(rParent.m_pSourceFilter),
          m_eEventType(eEventType),
          m_nUserData(rParent.m_nUserData),
          m_nID(rParent.m_nID),
          m_pNextLinked(pNextLinked)
    {
    }

    Fun_Runtime::cSafeDeletablePointer<cScriptHost> m_pSubscriber;   // +0x0C
    Fun_Runtime::cSafeDeletablePointer<cScriptHost> m_pSourceFilter; // +0x1C
    unsigned int m_eEventType;                                       // +0x2C
    unsigned int m_nUserData;                                        // +0x30
    unsigned int m_nID;                                              // +0x34 PROVISIONAL name: ms_nNextID++
    // +0x38 PROVISIONAL name: cAIEventManager::Unsubscribe (821E5F20) frees the whole chain linked through this field.
    cAIEventSubscription* m_pNextLinked;

    static unsigned int ms_nNextID; // retail 82DF62B0 (PROVISIONAL name)
};

#endif // CAIEVENTSUBSCRIPTION_H
