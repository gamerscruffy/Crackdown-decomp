// cThrowAgent (evidenced by the RetName string "ThrowAgent"; agent base unmodelled)

#include <new>
#include "ai/aieventmanager/cActionFinishedEvents.h"
#include "player/cPlayer.h"

extern void cFullBodyAnimateAgent_Slot7_8218DCD8(char* pThis);
extern char* sub_82A11B20(void* pHost, void* pKey);      // component lookup
extern void sub_8213E580(void* p);
extern char g_AIComponentKey_82DED2DC[];
extern int g_n82E523F0;                                  // retail 82E523F0 (class id)
extern int g_n830A33AC;                                  // retail 830A33AC (class id)
extern float g_f82BAAE94;                                // retail 82BAAE94
extern float g_f82BAAE98;                                // retail 82BAAE98

typedef bool (*tIsKindOf)(void*, int);
typedef char* (*tGetOwner)(void*);

extern void* sub_82140960(void* pPool, int nSize);      // cAIEvent pool allocate
extern void sub_82140A40(void* pMgr, void* pEvent);     // cAIEventManager::Post
extern char g_AIEventPool_82BACF90[];
extern char* g_pAIEventMgr_82DE23A4;

// retail 8219A9C8 (no .pdata): RetName virtual of cThrowAgent (PROVISIONAL free-function form)
const char* cThrowAgent_RetName_8219A9C8(void* pThis)
{
    return "ThrowAgent";
}

// retail 8219A9D8: vtable 8207E118 slot 7 - base update; until the shot is marked, starts action 23 unless the last
// target is a player vehicle (PROVISIONAL name)
void cThrowAgent_Slot7_8219A9D8(char* pThis)
{
    cFullBodyAnimateAgent_Slot7_8218DCD8(pThis);
    if (pThis[0x78] != 0)
        return;

    char* pList = *(char**)(*(char**)(pThis + 0x58) + 0xC0) + 0x994;
    bool bFire = true;
    char** ppBegin = *(char***)(pList + 0x18);
    if (ppBegin)
    {
        char** ppEnd = *(char***)(pList + 0x1C);
        if (ppEnd - ppBegin != 0)
        {
            char* pTarget = ppEnd[-1];
            if (pTarget)
            {
                char* pOwner = (*(tGetOwner**)pTarget)[20](pTarget);
                if (pOwner && (*(tIsKindOf**)(pOwner + 0x34))[1](pOwner + 0x34, g_n82E523F0) && *(char**)(pOwner + 0x141C))
                {
                    char* pPlayer = *(char**)(pOwner + 0x141C) - 0x20;
                    if (pPlayer && (*(tIsKindOf**)(pPlayer + 0x34))[1](pPlayer + 0x34, g_n830A33AC) &&
                        ((cPlayer*)pPlayer)->Unknown824F4B80())
                        bFire = false;
                }
            }
        }
    }
    if (bFire)
    {
        char* pComp = sub_82A11B20(*(void**)(*(char**)(pThis + 0x58) + 0x18), g_AIComponentKey_82DED2DC);
        sub_8213E580(pComp + 0x10);
        *(int*)(pComp + 0x9C) = 23;
        *(float*)(pComp + 0x88) = g_f82BAAE98;
        *(float*)(pComp + 0x74) = g_f82BAAE94;
        pComp[4] = 1;
    }
}

// retail 8219AB30: vtable 8207E118 slot 10 - on state change (3,13,3) / (3,6,3) posts cThrowFinishedEvent
// (succeeded / not) and marks the throw done (PROVISIONAL name)
void cThrowAgent_Slot10_8219AB30(char* pThis, int nA, int nB, int nC)
{
    if (nA != 3)
        return;
    bool bSucceeded;
    if (nB == 0xD)
    {
        if (nC != 3)
            return;
        bSucceeded = true;
    }
    else
    {
        if (nB != 6 || nC != 3)
            return;
        bSucceeded = false;
    }
    char* pMgr = g_pAIEventMgr_82DE23A4;
    char* pBrain = *(char**)(*(char**)(pThis + 0x58) + 0xC0);
    if (*(unsigned*)(pMgr + 0xA8) < 0x5DC)
    {
        void* pMem = sub_82140960(g_AIEventPool_82BACF90, 0x48);
        cAIEvent* pEvt = 0;
        if (pMem)
            pEvt = ::new (pMem) cThrowFinishedEvent((cScriptHost*)(pBrain ? pBrain + 0x20 : 0), bSucceeded);
        sub_82140A40(pMgr, pEvt);
    }
    pThis[0x78] = 1;
}
