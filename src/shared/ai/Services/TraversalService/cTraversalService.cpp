// cTraversalService (ai/Services/TraversalService/cTraversalService.cpp). Class not modeled; raw offsets.
#include "fundamental/Memory.h"
#include <deque>

extern char* g_pAIManager_82DE2368;
extern void* sub_82168888(void* pThis, void* pOwner, void* pParam); // request ctor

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
