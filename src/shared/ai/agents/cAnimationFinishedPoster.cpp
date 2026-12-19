// PROVISIONAL file: agent handler that posts cAnimationFinishedEvent (owner class unconfirmed; see docs/BLOCKED.md).

extern void* sub_82140960(void* pPool, int nSize);      // cAIEvent pool allocate
extern void sub_82140A40(void* pMgr, void* pEvent);     // cAIEventManager::Post
extern void sub_8218A660(void* pEvent, void* pSubject, int bFlag); // cAnimationFinishedEvent ctor
extern char g_AIEventPool_82BACF90[];
extern char* g_pAIEventMgr_82DE23A4;

// retail 821B0E90 - PROVISIONAL name: on state change (1,3,3|4) post an animation-finished event for the object at brain+0x14->+0x128.
void AI_cAnimationFinishedPoster_OnStateChange_821B0E90(char* pThis, int nA, int nB, int nC)
{
    if (nA == 1 && nB == 3 && (nC == 3 || nC == 4))
    {
        char* pMgr = g_pAIEventMgr_82DE23A4;
        char* pObj = *(char**)(*(char**)(*(char**)(pThis + 0x58) + 0x14) + 0x128);
        if (*(unsigned*)(pMgr + 0xA8) < 0x5DC)
        {
            void* pEvt = sub_82140960(g_AIEventPool_82BACF90, 0x48);
            if (pEvt)
                sub_8218A660(pEvt, pObj ? pObj + 0x20 : 0, 1);
            sub_82140A40(pMgr, pEvt);
        }
    }
}

extern void* g_pClass_82DEC6BC;

// retail 82197828 - PROVISIONAL name: on (1,3,3|4) posts AnimationFinished and clears anim-state bits
void AI_cAnimationFinishedPoster_OnStateChange_82197828(char* pThis, int nA, int nB, int nC)
{
    if (nA == 1 && nB == 3 && (nC == 3 || nC == 4))
    {
        char* pBrain = *(char**)(*(char**)(pThis + 0x58) + 0xC0);
        char bKind = ((char(*)(void*, void*))(*(void***)(pBrain + 0x34))[1])(pBrain + 0x34, g_pClass_82DEC6BC);
        char* pMgr = g_pAIEventMgr_82DE23A4;
        if (bKind != 0)
        {
            if (*(unsigned*)(pMgr + 0xA8) < 0x5DC)
            {
                void* pEvt = sub_82140960(g_AIEventPool_82BACF90, 0x48);
                if (pEvt)
                    sub_8218A660(pEvt, pBrain + 0x20, 1);
                sub_82140A40(pMgr, pEvt);
            }
            char* pVeh = *(char**)(pBrain + 0x124);
            pVeh = pVeh ? pVeh - 0x20 : 0;
            pVeh[0x18D0] = (pVeh[0x18D0] & 0xE7) | 8;
            pBrain[0xA80] = 0;
        }
    }
}
