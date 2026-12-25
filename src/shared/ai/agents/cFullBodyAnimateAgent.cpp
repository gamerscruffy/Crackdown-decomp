// cFullBodyAnimateAgent (evidenced by the RetName string "FullBodyAnimateAgent"; agent base unmodelled)

// retail 8218F960 (no .pdata): RetName virtual of cFullBodyAnimateAgent (PROVISIONAL free-function form)
const char* cFullBodyAnimateAgent_RetName_8218F960(void* pThis)
{
    return "FullBodyAnimateAgent";
}

// retail 8218FA10 - PROVISIONAL name: cFullBodyAnimateAgent stop handler (when +0x78 is set: switches the entity's animation mode field to 1 and clears its +0xA81, as cCharacterEntityIF::StopFullBodyAnimation does).
void AI_cFullBodyAnimateAgent_Stop_8218FA10(char* pThis)
{
    if (pThis[0x78] == 0)
        return;
    char* pEntity = *(char**)(*(char**)(pThis + 0x58) + 0xC0);
    char* pHost = *(char**)(pEntity + 0x124);
    unsigned char* pByte = (unsigned char*)((pHost ? pHost - 0x20 : (char*)0) + 0x1430 + 0x4A0);
    *pByte = (*pByte & 0x1F) | 0x20;
    pEntity[0xA81] = 0;
}

extern void* sub_82140960(void* pPool, int nSize);      // cAIEvent pool allocate
extern void sub_82140A40(void* pMgr, void* pEvent);     // cAIEventManager::Post
extern void sub_8218A660(void* pEvent, void* pSubject, int bFlag); // cAnimationFinishedEvent ctor
extern char g_AIEventPool_82BACF90[];
extern char* g_pAIEventMgr_82DE23A4;

// retail 8218FA58 - PROVISIONAL name: state-change handler; on (1,2,3|4) posts a cAnimationFinishedEvent for the brain (flag 0 only when brain+0xA79 is set and the new state is 4).
void AI_cFullBodyAnimateAgent_OnStateChange_8218FA58(char* pThis, int nA, int nB, int nC)
{
    if (nA == 1 && nB == 2 && (nC == 3 || nC == 4))
    {
        char* pBrain = *(char**)(*(char**)(pThis + 0x58) + 0xC0);
        int bFlag = 1;
        if (*(unsigned char*)(pBrain + 0xA79) != 0 && nC == 4)
            bFlag = 0;
        char* pMgr = g_pAIEventMgr_82DE23A4;
        if (*(unsigned*)(pMgr + 0xA8) < 0x5DC)
        {
            void* pEvt = sub_82140960(g_AIEventPool_82BACF90, 0x48);
            if (pEvt)
                sub_8218A660(pEvt, pBrain + 0x20, bFlag);
            sub_82140A40(pMgr, pEvt);
        }
    }
}
