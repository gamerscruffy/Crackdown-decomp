// cMoveToAndEnterVehicleAgent (evidenced by the RetName string "MoveToAndEnterVehicleAgent"; agent base unmodelled)

#include <new>
#include "ai/cCharacterEntityIF.h"
#include "ai/aieventmanager/cAIEventManager.h"
#include "ai/aieventmanager/cActionFinishedEvents.h"

extern AI::cAgent* sub_821A9B18(void* pFactory, void* pTarget, int nSeat); // retail 821A9B18
extern int g_nUnknown8309E218;

// retail 8219AEE8 (no .pdata): RetName virtual of cMoveToAndEnterVehicleAgent (PROVISIONAL free-function form)
const char* cMoveToAndEnterVehicleAgent_RetName_8219AEE8(void* pThis)
{
    return "MoveToAndEnterVehicleAgent";
}

extern void sub_8219BB50(); // retail 8219BB50 (callback passed to the target's slot 6)

// retail 8219B440 (no .pdata) - PROVISIONAL name: forwards to virtual slot 6 (+0x18) of the object at (+0x68)->+0x1AC,
// passing callback 8219BB50 (tail call; the callee's result is returned).
void* cMoveToAndEnterVehicleAgent_ForwardSlot6_8219B440(char* pThis)
{
    void* pTarget = *(void**)(*(char**)(pThis + 0x68) + 0x1AC);
    typedef void* (*Fn)(void*, void (*)());
    return (*(Fn**)pTarget)[6](pTarget, sub_8219BB50);
}

extern char* AI_cMoveToObjectAgent_Hash_82192E20(char* pThis);

// retail 8219B070: vtable 8207DCD0 slot 3 - state hash: the base accumulate, then the int at +0x230 and the int list at
// +0x234 (count +0x1BC) (PROVISIONAL name)
char* cMoveToAndEnterVehicleAgent_Hash_8219B070(char* pThis)
{
    char* p = AI_cMoveToObjectAgent_Hash_82192E20(pThis);
    double* pSum = (double*)(p + 0x38);
    unsigned short* pCount = (unsigned short*)(p + 0x4A);
    *pCount = *pCount + 1;
    *pSum = (double)(__int64)*(int*)(p + 0x230) + *pSum;
    int* pValue = (int*)(p + 0x234);
    for (int i = 0; i < *(int*)(p + 0x1BC); i++)
    {
        *pCount = *pCount + 1;
        *pSum = (double)(__int64)*pValue++ + *pSum;
    }
    return p;
}


// retail 8219B2F0: vtable 8207DCD0 slot 18 (PROVISIONAL name): either report "did not get in" once, or hand the brain
// the next agent for the target vehicle
void cMoveToAndEnterVehicleAgent_Slot18_8219B2F0(char* pThis, bool bArrived)
{
    char* pBrain = *(char**)(*(char**)(pThis + 0x58) + 0xC0);
    if (!bArrived)
    {
        if (!pThis[0x244])
        {
            cAIEventManager* pManager = g_pAIEventManager;
            if (pManager->RetNumQueuedEvents() < cAIEventManager::kMaxQueuedEvents)
            {
                cEnterVehicleFinishedEvent* pEvent =
                    (cEnterVehicleFinishedEvent*)g_AIEventPool.Allocate(sizeof(cEnterVehicleFinishedEvent));
                if (pEvent != 0)
                {
                    ::new (pEvent) cEnterVehicleFinishedEvent((cScriptHost*)(pBrain != 0 ? pBrain + 0x20 : 0), false);
                }
                pManager->Post(pEvent);
            }
            pThis[0x244] = 1;
        }
        return;
    }

    char* pTarget = 0;
    char* pRef = *(char**)(pThis + 0x1D0);
    if (pRef != 0 && pRef - 0x20 != 0)
    {
        char* pHost = *(char**)(pThis + 0x1D0);
        char* pCast = (pHost != 0 ? pHost - 0x20 : 0) + 0x34;
        typedef bool (*tIsType)(void*, int);
        if ((*(tIsType**)pCast)[1](pCast, g_nUnknown8309E218))
        {
            char* pValid = *(char**)(pThis + 0x1D0);
            pTarget = pValid != 0 ? pValid - 0x20 : 0;
        }
    }

    AI::cAgent* pAgent;
    int nIndex = *(int*)(pThis + 0x1C0);
    if (nIndex == -1)
    {
        pAgent = sub_821A9B18(*(void**)(*(char**)(pBrain + 0x9D8) + 0xF4), pTarget, -1);
    }
    else
    {
        pAgent = sub_821A9B18(*(void**)(*(char**)(pBrain + 0x9D8) + 0xF4), pTarget, ((int*)(pThis + 0x234))[nIndex]);
    }
    ((cCharacterEntityIF*)pBrain)->SetActiveAgent(pAgent);
}
