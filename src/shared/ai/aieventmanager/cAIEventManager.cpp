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

extern void* sub_82A13D68(); // retail 82A13D68 (singleton accessor)
extern float sub_82A12A98(void* pTimer, int nArg); // retail 82A12A98
extern float sub_82A12AF8(void* pTimer, int nArg); // retail 82A12AF8
extern bool sub_821E61C0(cAIEventManager* pThis); // retail 821E61C0 (dispatches the current event to the current subscription)
extern float g_f820722DC; // retail 820722DC (0.0f)
extern char* g_pTimerOwner_82DE2368; // retail 82DE2368 (object whose +0x1E8 is the timer argument)

extern float sub_82A12B70(void* pTimer, int nArg);  // retail 82A12B70
extern bool sub_82A13020(void* pTimer, int nArg);   // retail 82A13020
extern void sub_82A13318(void* pTimer, int nArg);   // retail 82A13318
extern void sub_82A135F8(void* pTimer, int nArg);   // retail 82A135F8
extern void sub_825379E0(void* pWriter, const char* pName, int nValue); // retail 825379E0 (replay record writer)
extern void sub_82537280(void* pReader, void* pDest, unsigned int nSize); // retail 82537280 (replay record reader)
extern char* g_p82DE403C;      // retail 82DE403C
extern int g_n82DE3F90;        // retail 82DE3F90
extern char* g_p82DE3F94;      // retail 82DE3F94
extern float g_f82D1FF20;      // retail 82D1FF20 (accumulator)
extern const float g_f820EE440; // retail 820EE440
extern const char g_sz820809F0[]; // retail 820809F0
extern void* g_vtbl_820E5958;  // retail 820E5958 (final vtable of the replay record writer)

// retail 821E61C0: dispatches the current event to the current subscription's handler, time-budgeted.
bool sub_821E61C0(cAIEventManager* pThis)
{
    char* p = (char*)pThis;
    char* pEvent = *(char**)(p + 0x21F8);
    if (!(*(bool (**)(char*))(*(char**)pEvent + 0x1C))(pEvent))
        return true;
    char* pSub = *(char**)(p + 0x21F4);
    if (*(int*)(pSub + 0x18) == 0)
        return true;
    pEvent = *(char**)(p + 0x21F8);
    if (!(*(bool (**)(char*))(*(char**)pEvent + 0x18))(pEvent))
        return true;

    void* pTimer = sub_82A13D68();
    int nArg = *(int*)(g_pTimerOwner_82DE2368 + 0x1E8);
    bool bTimed = false;
    if (sub_82A12B70(pTimer, nArg) - *(float*)(p + 0x2200) > g_f820722DC)
    {
        if (sub_82A13020(pTimer, nArg))
        {
            sub_82A13318(pTimer, nArg);
            bTimed = true;
        }
    }
    if (!bTimed && *(unsigned int*)(p + 0xA8) < 0x3E8)
        return false;

    pEvent = *(char**)(p + 0x21F8);
    *(char**)(pEvent + 0x3C) = *(char**)(p + 0x21F4);
    char* pRec = *(char**)(g_p82DE403C + 0x4AC);
    *(int*)(g_p82DE403C + 0x490) = 0;
    *(int*)(pRec + 0x3C) = 0x82560308;
    *(unsigned char*)(pRec + 0x30) = 8;
    *(unsigned char*)(pRec + 0x32) = 0;
    *(int*)(pRec + 0x34) = 0x64;
    *(int*)(pRec + 0x38) = 0x64;

    char* pHandler = *(char**)(*(char**)(p + 0x21F4) + 0x18);
    (*(void (**)(char*, char*))(*(char**)pHandler + 0x8))(pHandler, *(char**)(p + 0x21F8));

    unsigned int nValue = *(unsigned int*)(g_p82DE403C + 0x490);
    int nMode = g_n82DE3F90;
    if (nMode == 2 || nMode == 4)
    {
        nValue = (unsigned int)pThis->ReadReplayInt_821E60C8();
    }
    else if (nMode == 1 || nMode == 3)
    {
        unsigned int nLocal = nValue;
        if (nMode == 1)
        {
            int aReader[2];
            aReader[0] = *(int*)(p + 0x64);
            aReader[1] = *(int*)(g_p82DE3F94 + 0x20);
            sub_82537280(aReader, &nLocal, 4);
        }
        else
        {
            int aWriter[4];
            aWriter[0] = (int)&g_vtbl_820E5958;
            aWriter[1] = 0;
            aWriter[2] = *(int*)(g_p82DE3F94 + 0x18);
            aWriter[3] = *(int*)(p + 0x64);
            sub_825379E0(aWriter, g_sz820809F0, (int)nValue);
            aWriter[0] = (int)&g_vtbl_820E5958;
        }
    }

    *(int*)(*(char**)(p + 0x21F8) + 0x3C) = 0;
    float fElapsed = (float)nValue * g_f820EE440;
    if (bTimed)
    {
        *(float*)(p + 0x2200) = *(float*)(p + 0x2200) + fElapsed;
        sub_82A13D68();
        g_f82D1FF20 = g_f82D1FF20 + fElapsed;
        sub_82A135F8(pTimer, nArg);
    }
    return true;
}

// retail 821E6488 (PROVISIONAL name)
void cAIEventManager::ProcessEvents_821E6488()
{
    char* pThis = (char*)this;
    if (!*(bool*)(pThis + 0x21FC))
    {
        char* pHead = *(char**)(pThis + 0x8C);
        SetCurrentEvent(pHead ? (cAIEvent*)(pHead - 0x1C) : 0);
    }
    while (*(bool*)(pThis + 0x21FC))
    {
        while (*(bool*)(pThis + 0x21FD))
        {
            if (!sub_821E61C0(this))
                goto done;
            cAIEventSubscription* pCur = *(cAIEventSubscription**)(pThis + 0x21F4);
            cAIEventSubscription* pNext = *(cAIEventSubscription**)((char*)pCur + 0x8); // next subscription of this event type
            SetCurrentSubscription(pNext);
        }
        SetCurrentEvent(RemoveEvent(*(cAIEvent**)(pThis + 0x21F8)));
    }
done:
    void* pTimer = sub_82A13D68();
    float fStart = sub_82A12A98(pTimer, *(int*)(g_pTimerOwner_82DE2368 + 0x1E8));
    float fEnd = sub_82A12AF8(pTimer, *(int*)(g_pTimerOwner_82DE2368 + 0x1E8));
    float fBudget = (fEnd + *(float*)(pThis + 0x2200)) - fStart;
    if (fBudget > g_f820722DC)
        *(float*)(pThis + 0x2200) = fBudget;
    else
        *(float*)(pThis + 0x2200) = g_f820722DC;
}

class cReplayBinInReader // declared only (replay/cReplayBinIn.cpp)
{
public:
    bool MatchesMarker();                                // retail 82536E78
    void ReadForClient(void* pDest, unsigned int nSize); // retail 82536EF0
};
extern bool cReplayParser_IsCurrentClient_82537E00(int** pThis); // retail 82537E00
extern unsigned int cReplayParser_ReadInt_82537F20(int** pThis, int* pValue); // retail 82537F20
extern int g_n82DE3F90; // retail 82DE3F90 (replay mode: 2 = binary reader, 4 = parser)
extern char* g_p82DE3F94; // retail 82DE3F94 (replay state)

// retail 821E60C8 (PROVISIONAL name). The 8-byte reader handles are {input, id} for the parser and {id, input} for the binary reader.
int cAIEventManager::ReadReplayInt_821E60C8()
{
    int nValue = 0;
    if (g_n82DE3F90 == 2)
    {
        int aReader[2];
        aReader[0] = *(int*)((char*)this + 0x64);
        aReader[1] = *(int*)(g_p82DE3F94 + 0x1C);
        if (reinterpret_cast<cReplayBinInReader*>(aReader)->MatchesMarker())
        {
            reinterpret_cast<cReplayBinInReader*>(aReader)->ReadForClient(&nValue, 4);
            return nValue;
        }
    }
    else if (g_n82DE3F90 == 4)
    {
        int* aReader[2];
        aReader[0] = *(int**)(g_p82DE3F94 + 0x14);
        aReader[1] = *(int**)((char*)this + 0x64);
        if (cReplayParser_IsCurrentClient_82537E00(aReader))
        {
            nValue = -1;
            cReplayParser_ReadInt_82537F20(aReader, &nValue);
            return nValue;
        }
    }
    return 0;
}

// retail 821E5DA0 (PROVISIONAL name): destructor body reached from the deleting destructor 821E5CC8. Restores the derived
// vtables (+0x00, +0x08, +0x60), unsubscribes a pending current subscription, removes every queued event, clears the
// singleton and the 141 subscription sentinels + the pending list, then the event-list sentinel, then the base vtables.
extern char Vtbl_8207B734[]; // retail 8207B734 (sentinel node vtable)
extern char Vtbl_820E5958[]; // retail 820E5958 (safe-pointer base vtable)

// retail 821E5D28 (cAIEventSubscription sentinel dtor, PROVISIONAL name): unlinks the sentinel nodes at +0x1C and +0x0C (when linked) and restores the base vtables.
void Dtor_821E5D28(void* pThis)
{
    char* p = (char*)pThis;
    char* pNode = p + 0x1C;
    *(char**)pNode = Vtbl_8207B734;
    if (*(int*)(pNode + 0xC) != 0)
    {
        char* pNext = *(char**)(pNode + 0x4);
        char* pPrev = *(char**)(pNode + 0x8);
        *(char**)(pPrev + 0x4) = pNext;
        pNext = *(char**)(pNode + 0x4);
        pPrev = *(char**)(pNode + 0x8);
        *(char**)(pNext + 0x8) = pPrev;
    }
    *(char**)pNode = Vtbl_820E5958;
    pNode = p + 0xC;
    int nLinked = *(int*)(pNode + 0xC);
    *(char**)pNode = Vtbl_8207B734;
    if (nLinked != 0)
    {
        char* pNext = *(char**)(pNode + 0x4);
        char* pPrev = *(char**)(pNode + 0x8);
        *(char**)(pPrev + 0x4) = pNext;
        pNext = *(char**)(pNode + 0x4);
        pPrev = *(char**)(pNode + 0x8);
        *(char**)(pNext + 0x8) = pPrev;
    }
    *(char**)pNode = Vtbl_820E5958;
    *(char**)p = Vtbl_820E5958;
}
extern void Dtor_8213FEE8(void* pThis); // retail 8213FEE8 (cAIEvent dtor)
void cAIEventManager::DestroyBody_821E5DA0()
{
    char* p = reinterpret_cast<char*>(this);
    *reinterpret_cast<unsigned int*>(p + 0x00) = 0x82080D80;
    *reinterpret_cast<unsigned int*>(p + 0x08) = 0x82080D98;
    *reinterpret_cast<unsigned int*>(p + 0x60) = 0x82080DB0;
    if (*(p + 0x21FE) != 0 && *reinterpret_cast<cAIEventSubscription**>(p + 0x21F4) != 0)
    {
        cAIEventSubscription* pCurrent = *reinterpret_cast<cAIEventSubscription**>(p + 0x21F4);
        *reinterpret_cast<cAIEventSubscription**>(p + 0x21F4) = 0;
        Unsubscribe(pCurrent);
        *(p + 0x21FE) = 0;
    }
    *reinterpret_cast<unsigned int*>(p + 0x21F4) = 0;
    *(p + 0x21FD) = 0;
    char* pSentinel = p + 0x68;
    unsigned int nHead = *reinterpret_cast<unsigned int*>(pSentinel + 0x24);
    cAIEvent* pEvent = nHead != 0 ? reinterpret_cast<cAIEvent*>(nHead - 0x1C) : 0;
    while (pEvent != reinterpret_cast<cAIEvent*>(pSentinel))
    {
        pEvent = RemoveEvent(pEvent);
    }
    g_pAIEventManager = 0;
    *reinterpret_cast<unsigned int*>(g_pTimerOwner_82DE2368 + 0x1CC) = 0;
    Dtor_821E5D28(p + 0x21B8);
    char* pSub = p + 0x21B8;
    for (int i = 0x8C; i >= 0; --i)
    {
        pSub -= 0x3C;
        Dtor_821E5D28(pSub);
    }
    Dtor_8213FEE8(pSentinel);
    *reinterpret_cast<unsigned int*>(p + 0x60) = 0x820E5958;
    *reinterpret_cast<unsigned int*>(p + 0x08) = 0x8208E040;
    *reinterpret_cast<unsigned int*>(p + 0x00) = 0x8207CAEC;
}

extern char g_Data_82DF58CC[]; // retail 82DF58CC

// retail 821E38A8 (PROVISIONAL name)
void* cAIEventManager::RetStaticData_821E38A8() const
{
    return g_Data_82DF58CC;
}

// retail 821E6888: vtable 82080D98 slot 3 (PROVISIONAL name): state checksum into the running double sum at +0x38, step count at +0x4A.
void cAIEventManager_Slot3_821E6888(char* pThis)
{
    double* pSum = (double*)(pThis + 0x38);
    unsigned short* pCount = (unsigned short*)(pThis + 0x4A);
    for (int i = 0; i < 3; ++i)
    {
        *pCount = *pCount + 1;
        *pSum = (double)(__int64)*(unsigned char*)(pThis + 0x21F4 + i) + *pSum;
    }
    if (*(unsigned char*)(pThis + 0x21F4))
    {
        *pCount = *pCount + 1;
        *pSum = (double)(__int64)*(int*)(*(char**)(pThis + 0x21F0) + 0x28) + *pSum;
    }
    *pCount = *pCount + 1;
    *pSum = (double)(__int64)*(unsigned*)(pThis + 0xA0) + *pSum;
    *pCount = *pCount + 1;
    *pSum = *(float*)(pThis + 0x21F8) + *pSum;
}
