// cTraversalService (ai/Services/TraversalService/cTraversalService.cpp). Class not modeled; raw offsets.
#include "fundamental/Memory.h"
#include <deque>

extern char* g_pAIManager_82DE2368;
extern void* sub_82168888(void* pThis, void* pOwner, void* pParam); // request ctor

extern void AiNode_ReleaseOwned_821662F0(char* pThis);      // cAiNodeFactories.cpp
extern void sub_82A20C20(void* pPool, void* pObject);       // retail 82A20C20, returns an object to the AI manager's pool at +0x1BC

// retail 82169720 - PROVISIONAL name: tears the service down: releases and frees the object at +0x20, deletes every queued request (virtual destructor, delete flag 1) and destroys the queue at +0x24.
void cTraversalService_Shutdown_82169720(char* pThis)
{
    void* pPool = *(void**)(g_pAIManager_82DE2368 + 0x1bc);
    if (*(char**)(pThis + 0x20))
    {
        AiNode_ReleaseOwned_821662F0(*(char**)(pThis + 0x20));
        sub_82A20C20(pPool, *(void**)(pThis + 0x20));
        *(int*)(pThis + 0x20) = 0;
    }
    std::deque<char*>& queue = *(std::deque<char*>*)(pThis + 0x24);
    for (std::deque<char*>::iterator it = queue.begin(); it != queue.end(); ++it)
    {
        char* pRequest = *it;
        if (pRequest)
        {
            (*(void(**)(void*, int))(**(void***)pRequest))(pRequest, 1);
            *it = 0;
        }
    }
    queue.~deque<char*>();
}

// retail 821698C8 - PROVISIONAL name: create a traversal request and queue it in priority (+0x424) order.
void* cTraversalService_AddRequest_821698C8(void* pOwner, unsigned nPriority)
{
    char* pService = *(char**)(g_pAIManager_82DE2368 + 0x1c8);
    char* pMem = new((eMemType)0x26, "z:\\rtw\\depts\\prog\\libraries\\shared\\ai\\Services/TraversalService/cTraversalService.cpp", 0xc8) char[0x440];
    char* pRequest = pMem ? (char*)sub_82168888(pMem, pOwner, (void*)nPriority) : 0;

    std::deque<char*>& queue = *(std::deque<char*>*)(pService + 0x24);
    std::deque<char*>::iterator it = queue.begin();
    for (; it != queue.end(); ++it)
    {
        if (it == queue.begin() && *(int*)(pService + 0x20))
            continue;
        if (*(unsigned*)(*it + 0x424) < nPriority)
            break;
    }
    queue.insert(it, pRequest);
    return pRequest;
}
