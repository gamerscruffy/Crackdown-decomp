// cStoreItemAgent (evidenced by the RetName string "StoreItemAgent"; agent base unmodelled)

extern void cFullBodyAnimateAgent_Slot7_8218DCD8(char* pThis);
extern char* sub_82A11B20(void* pHost, void* pKey);      // component lookup
extern void sub_8213E580(void* p);
extern char g_AIComponentKey_82DED2DC;

#include "ai/aieventmanager/cActionFinishedEvents.h"
#include <new>

extern void* sub_82140960(void* pPool, int nSize);      // cAIEvent pool allocate
extern void sub_82140A40(void* pMgr, void* pEvent);     // cAIEventManager::Post
extern char g_AIEventPool_82BACF90[];
extern char* g_pAIEventMgr_82DE23A4;

// retail 8219A820 (no .pdata): RetName virtual of cStoreItemAgent (PROVISIONAL free-function form)
const char* cStoreItemAgent_RetName_8219A820(void* pThis)
{
    return "StoreItemAgent";
}

// retail 8219A830: vtable 8207E0D8 slot 7 - base update; once, while the vehicle allows it, starts action 14
// (PROVISIONAL name)
void cStoreItemAgent_Slot7_8219A830(char* pThis)
{
    cFullBodyAnimateAgent_Slot7_8218DCD8(pThis);
    if (pThis[0x78] != 0)
        return;
    char* pHost = *(char**)(pThis + 0x58);
    char* pBrain = *(char**)(pHost + 0xC0);
    char* pVehA = *(char**)(pBrain + 0x124);
    pVehA = pVehA ? pVehA - 0x20 : 0;
    char* pVehB = *(char**)(pBrain + 0x124);
    pVehB = pVehB ? pVehB - 0x20 : 0;
    if ((((*(unsigned char*)(pVehB + 0x18C4) >> 5) & 1) ^ 1) & (((*(unsigned char*)(pVehA + 0x1550) >> 4) & 1) ^ 1))
    {
        char* pComp = sub_82A11B20(*(void**)(pHost + 0x18), &g_AIComponentKey_82DED2DC);
        sub_8213E580(pComp + 0x10);
        *(int*)(pComp + 0x9C) = 14;
        pComp[4] = 1;
    }
}

// retail 8219A8E8: vtable 8207E0D8 slot 10 - on state change (2,7,3) posts cStoreItemFinishedEvent once (PROVISIONAL name)
void cStoreItemAgent_Slot10_8219A8E8(char* pThis, int nA, int nB, int nC)
{
    if (nA == 2 && nB == 7 && nC == 3)
    {
        char* pMgr = g_pAIEventMgr_82DE23A4;
        char* pBrain = *(char**)(*(char**)(pThis + 0x58) + 0xC0);
        if (*(unsigned*)(pMgr + 0xA8) < 0x5DC)
        {
            void* pMem = sub_82140960(g_AIEventPool_82BACF90, 0x48);
            cAIEvent* pEvt = 0;
            if (pMem)
                pEvt = ::new (pMem) cStoreItemFinishedEvent((cScriptHost*)(pBrain ? pBrain + 0x20 : 0), true);
            sub_82140A40(pMgr, pEvt);
        }
        pThis[0x78] = 1;
    }
}
