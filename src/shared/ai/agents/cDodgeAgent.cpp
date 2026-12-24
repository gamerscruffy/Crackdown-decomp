// PROVISIONAL file/class: cDodgeAgent (evidence: posts cDodgeFinishedEvent, retail ctor 82189B60; class name unconfirmed).

extern void* sub_82140960(void* pPool, int nSize);      // cAIEvent pool allocate
extern void sub_82140A40(void* pMgr, void* pEvent);     // cAIEventManager::Post
extern void sub_82189B60(void* pEvent, void* pSubject, int bFlag); // cDodgeFinishedEvent ctor
extern char g_AIEventPool_82BACF90[];
extern char* g_pAIEventMgr_82DE23A4;

// retail 8218D1A8 - PROVISIONAL name: when called with a zero flag, post a cDodgeFinishedEvent for the brain object and set done flag +0xF0.
void AI_cDodgeAgent_Finish_8218D1A8(char* pThis, unsigned char nFlag)
{
    if (nFlag == 0)
    {
        char* pMgr = g_pAIEventMgr_82DE23A4;
        char* pBrain = *(char**)(*(char**)(pThis + 0x58) + 0xC0);
        if (*(unsigned*)(pMgr + 0xA8) < 0x5DC)
        {
            void* pEvt = sub_82140960(g_AIEventPool_82BACF90, 0x48);
            if (pEvt)
                sub_82189B60(pEvt, pBrain ? pBrain + 0x20 : 0, 0);
            sub_82140A40(pMgr, pEvt);
        }
        pThis[0xF0] = 1;
    }
}

// retail 8218CA70 (no .pdata): RetName virtual of cDodgeAgent (PROVISIONAL free-function form; agent base unmodelled)
const char* cDodgeAgent_RetName_8218CA70(void* pThis)
{
    return "DodgeAgent";
}
