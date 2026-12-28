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

#include "fundamental/Vector.h"

extern void sub_82160940(void* pObj); // retail 82160940 (cMoveAgent: pops inactive entries)

// retail 821699F0 - script "Cancel" (this = the agent, then the request handle): removes the queued request whose +0x428 equals the
// handle (releasing the active one at +0x20 first when it is the front request), deletes it, then clears the agent's pending
// flag at +0x9D4->+0x160 and pops the move agent when its state (+0x12C) is 1.
void cTraversalService_Cancel_821699F0(char* pAgent, int nHandle)
{
    char* pService = *(char**)(g_pAIManager_82DE2368 + 0x1c8);
    std::deque<char*>& queue = *(std::deque<char*>*)(pService + 0x24);
    std::deque<char*>::iterator it = queue.begin();
    while (it != queue.end())
    {
        if (*(int*)(*it + 0x428) == nHandle)
        {
            if (it == queue.begin() && *(char**)(pService + 0x20))
            {
                void* pPool = *(void**)(g_pAIManager_82DE2368 + 0x1bc);
                AiNode_ReleaseOwned_821662F0(*(char**)(pService + 0x20));
                sub_82A20C20(pPool, *(void**)(pService + 0x20));
                *(int*)(pService + 0x20) = 0;
            }
            if (*it)
            {
                (*(void(**)(void*, int))(**(void***)*it))(*it, 1);
                *it = 0;
            }
            queue.erase(it);
            break;
        }
        ++it;
    }
    if (pAgent && *(char**)(pAgent + 0x9d4))
    {
        char* pHandle = *(char**)(pAgent + 0x9d4);
        if (*(char*)(pHandle + 0x160))
        {
            int nState = *(int*)(pHandle + 0x12c);
            *(char*)(pHandle + 0x160) = 0;
            if (nState == 1)
                sub_82160940(pHandle);
        }
    }
}

extern char g_TraversalEvalResult_82DEE200[]; // retail 82DEE200 PROVISIONAL name: static result record (0x100+ bytes)
extern int g_nUnknown82BAAE84;                // retail 82BAAE84
extern void sub_82166C70(char* pRequest, char* pResult, float* pPosition); // retail 82166C70, declared only

// retail 82169D28 - script "EvaluatePosition" (this = the request handle, then a Vec3 by value): fills the static result record
// at 82DEE200 (+0x40..+0xF7 cleared, byte +0xF8 = 82BAAE84, +0xFC = request+0x428) and asks 82166C70 to evaluate the position.
char* cTraversalService_EvaluatePosition_82169D28(char* pRequest, Fun_Runtime::Vec3 vecPosition)
{
    char* pResult = g_TraversalEvalResult_82DEE200;
    *(int*)(pResult + 0xFC) = *(int*)(pRequest + 0x428);
    *(char*)(pResult + 0xF8) = (char)g_nUnknown82BAAE84;
    for (int i = 0; i < 0x17; ++i)
        ((__int64*)(pResult + 0x40))[i] = 0;
    float aPosition[3];
    aPosition[0] = vecPosition.X();
    aPosition[1] = vecPosition.Y();
    aPosition[2] = vecPosition.Z();
    sub_82166C70(pRequest, pResult, aPosition);
    return pResult;
}

extern void* kyList_PopEntry_82A20B98(void* pPool, void* pFree);        // retail 82A20B98
extern void cTraversalCallback_Start_82166368(void* pCallback, void* pRequest); // cTraversalCallback.cpp
extern void sub_82166168(void* pCallback);                              // retail 82166168
extern void sub_82140A40(void* pMgr, void* pEvent);                     // cAIEventManager::Post

// retail 82169BD8 - PROVISIONAL name: runs the queued requests (deque at +0x24) through one pooled callback (+0x20),
// posting its finished event and popping the request until one is still pending.
void cTraversalService_ProcessQueue_82169BD8(char* pThis)
{
    while (*(unsigned int*)(pThis + 0x34) != 0)
    {
        char* pDeque = pThis + 0x24;
        unsigned int nOff = *(unsigned int*)(pDeque + 0xC);
        unsigned int nBlock = nOff >> 2;
        if (*(unsigned int*)(pDeque + 8) <= nBlock)
            nBlock -= *(unsigned int*)(pDeque + 8);
        void* pPool = *(void**)(g_pAIManager_82DE2368 + 0x1bc);
        void* pRequest = (*(void****)(pDeque + 4))[nBlock][nOff & 3];
        if (*(void**)(pThis + 0x20) == 0)
        {
            void* pNew = kyList_PopEntry_82A20B98(pPool, *(void**)(g_pAIManager_82DE2368 + 0x230));
            *(void**)(pThis + 0x20) = pNew;
            cTraversalCallback_Start_82166368(pNew, pRequest);
        }
        sub_82166168(*(void**)(pThis + 0x20));
        char* pCallback = *(char**)(pThis + 0x20);
        if (*(int*)(pCallback + 0x38) != 5)
            break;
        void* pEvent = *(void**)(pCallback + 0x4C);
        *(int*)(pCallback + 0x48) = 0;
        *(int*)(pCallback + 0x38) = 0;
        *(int*)(pCallback + 0x4C) = 0;
        sub_82140A40(*(void**)(g_pAIManager_82DE2368 + 0x1cc), pEvent);
        if (*(unsigned int*)(pThis + 0x34) != 0)
        {
            if (*(unsigned int*)(pDeque + 8) * 4 <= ++*(unsigned int*)(pDeque + 0xC))
                *(unsigned int*)(pDeque + 0xC) = 0;
            if (--*(unsigned int*)(pDeque + 0x10) == 0)
                *(unsigned int*)(pDeque + 0xC) = 0;
        }
        if (pRequest != 0)
            (**(void (***)(void*, int))pRequest)(pRequest, 1);
        sub_82A20C20(pPool, *(void**)(pThis + 0x20));
        *(void**)(pThis + 0x20) = 0;
    }
}
