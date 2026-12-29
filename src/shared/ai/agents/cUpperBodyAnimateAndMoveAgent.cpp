// cUpperBodyAnimateAndMoveAgent (evidenced by the RetName string "UpperBodyAnimateAndMoveAgent"; agent base unmodelled)

#include "ai/cCharacterEntityIF.h"

extern void* sub_82140960(void* pPool, int nSize);      // cAIEvent pool allocate
extern void sub_82140A40(void* pMgr, void* pEvent);     // cAIEventManager::Post
extern void sub_8218A660(void* pEvent, void* pSubject, int bFlag); // cAnimationFinishedEvent ctor
extern char g_AIEventPool_82BACF90[];
extern char* g_pAIEventMgr_82DE23A4;

// retail 8219AD88 (no .pdata): RetName virtual of cUpperBodyAnimateAndMoveAgent (PROVISIONAL free-function form)
const char* cUpperBodyAnimateAndMoveAgent_RetName_8219AD88(void* pThis)
{
    return "UpperBodyAnimateAndMoveAgent";
}

extern void AI_cMoveAgent_Init_82190688(char* pThis);

// retail 8219AD98: vtable 8207E1D8 slot 8 - base update, then as the face variant (PROVISIONAL name)
void cUpperBodyAnimateAndMoveAgent_Slot8_8219AD98(char* pThis)
{
    AI_cMoveAgent_Init_82190688(pThis);
    char* pBrain = *(char**)(*(char**)(pThis + 0x58) + 0xC0);
    char* pAnim = pBrain + 0xA4C;
    if ((pAnim != 0 && *(unsigned char*)(pAnim + 0x2C) == 1) || (*(unsigned char*)(pBrain + 0xBB) & 1) != 0)
    {
        ((cCharacterEntityIF*)pBrain)->PlayUpperBodyAnimation();
        return;
    }
    char* pMgr = g_pAIEventMgr_82DE23A4;
    if (*(unsigned*)(pMgr + 0xA8) < 0x5DC)
    {
        void* pEvt = sub_82140960(g_AIEventPool_82BACF90, 0x48);
        if (pEvt)
            sub_8218A660(pEvt, pBrain + 0x20, 1);
        sub_82140A40(pMgr, pEvt);
    }
}

// retail 8219AE40: slot 10 of vtables 8207E1D8 / 8207E198 - on state change (1,3,3|4) posts cAnimationFinishedEvent
// (PROVISIONAL name)
void cUpperBodyAnimateAndMoveAgent_Slot10_8219AE40(char* pThis, int nA, int nB, int nC)
{
    if (nA == 1 && nB == 3 && (nC == 3 || nC == 4))
    {
        char* pBrain = *(char**)(*(char**)(pThis + 0x58) + 0xC0);
        char* pMgr = g_pAIEventMgr_82DE23A4;
        if (*(unsigned*)(pMgr + 0xA8) < 0x5DC)
        {
            void* pEvt = sub_82140960(g_AIEventPool_82BACF90, 0x48);
            if (pEvt)
                sub_8218A660(pEvt, pBrain ? pBrain + 0x20 : 0, 1);
            sub_82140A40(pMgr, pEvt);
        }
    }
}
