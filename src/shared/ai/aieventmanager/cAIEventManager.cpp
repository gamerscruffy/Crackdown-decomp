// z:\rtw\depts\prog\libraries\shared\ai\aieventmanager\cAIEventManager.cpp (part: Post only)
#include "ai/aieventmanager/cAIEventManager.h"
#include "ai/aieventmanager/cAIEvent.h"
#include "script/cSmallBlockAllocator.h"

extern cSmallBlockAllocator g_AIEventPool; // retail 82BACF90 (PROVISIONAL name)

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
