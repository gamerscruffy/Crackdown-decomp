// cUpperBodyAnimateAndFaceAgent (evidenced by the RetName string "UpperBodyAnimateAndFaceAgent"; agent base unmodelled)

#include "ai/cCharacterEntityIF.h"

extern void* sub_82140960(void* pPool, int nSize);      // cAIEvent pool allocate
extern void sub_82140A40(void* pMgr, void* pEvent);     // cAIEventManager::Post
extern void sub_8218A660(void* pEvent, void* pSubject, int bFlag); // cAnimationFinishedEvent ctor
extern char g_AIEventPool_82BACF90[];
extern char* g_pAIEventMgr_82DE23A4;

// retail 8219AC98 (no .pdata): RetName virtual of cUpperBodyAnimateAndFaceAgent (PROVISIONAL free-function form)
const char* cUpperBodyAnimateAndFaceAgent_RetName_8219AC98(void* pThis)
{
    return "UpperBodyAnimateAndFaceAgent";
}

// retail 8219ACA8: vtable 8207E198 slot 8 - plays the upper-body animation while the character can, else posts
// cAnimationFinishedEvent (PROVISIONAL name)
void cUpperBodyAnimateAndFaceAgent_Slot8_8219ACA8(char* pThis)
{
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
