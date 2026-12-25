// PROVISIONAL file: cExitVehicleAgent (evidence: cExitVehicleFinishedEvent posted by these handlers; class name unconfirmed).

extern void* sub_82140960(void* pPool, int nSize);      // cAIEvent pool allocate
extern void sub_82140A40(void* pMgr, void* pEvent);     // cAIEventManager::Post
extern void sub_821A9768(void* pEvent, void* pSubject, int bFlag); // cExitVehicleFinishedEvent ctor
extern char g_AIEventPool_82BACF90[];
extern char* g_pAIEventMgr_82DE23A4;

// retail 821A9F40 - PROVISIONAL name: on state change (4,0x10,3) post an exit-vehicle-finished event for the brain object and set done flag +0x68.
void AI_cExitVehicleAgent_OnStateChange_821A9F40(char* pThis, int nA, int nB, int nC)
{
    char* pMgr = g_pAIEventMgr_82DE23A4;
    if (nA == 4 && nB == 0x10 && nC == 3)
    {
        char* pBrain = *(char**)(*(char**)(pThis + 0x58) + 0xC0);
        if (*(unsigned*)(pMgr + 0xA8) < 0x5DC)
        {
            void* pEvt = sub_82140960(g_AIEventPool_82BACF90, 0x48);
            if (pEvt)
                sub_821A9768(pEvt, pBrain ? pBrain + 0x20 : 0, 1);
            sub_82140A40(pMgr, pEvt);
        }
        pThis[0x68] = 1;
    }
}

extern char* sub_82A11B20(void* pOwner, void* pTypeKey); // find/create component by type key
extern void sub_8213E580(void* p);
extern char g_AIComponentKey_82DED2DC[];

// retail 821A99A0 - PROVISIONAL name: if not done (+0x68 == 0), fill the component at the owner's +0x18 with this agent's target (+0x7C), code 0xC, and mark it dirty.
void AI_cExitVehicleAgent_PublishTarget_821A99A0(char* pThis)
{
    if (pThis[0x68] == 0)
    {
        char* pComp = sub_82A11B20(*(void**)(*(char**)(pThis + 0x58) + 0x18), g_AIComponentKey_82DED2DC);
        int nTarget = *(int*)(pThis + 0x7C);
        sub_8213E580(pComp + 0x10);
        *(int*)(pComp + 0x94) = nTarget;
        *(int*)(pComp + 0x98) = 0xC;
        pComp[4] = 1;
    }
}

extern char sub_821A9C80(char* pThis);
extern float g_f83071084;

// retail 821A9DE0 - PROVISIONAL name: per-update: if the brain's vehicle flag (+0x1551 bit 4) is clear, post the finished event and finish;
// otherwise retry sub_821A9C80 once per second until it succeeds, then publish code 0xD to the component.
void AI_cExitVehicleAgent_Update_821A9DE0(char* pThis)
{
    char* pMgr = g_pAIEventMgr_82DE23A4;
    if (pThis[0x68] != 0)
        return;
    char* pBrain = *(char**)(*(char**)(pThis + 0x58) + 0xC0);
    char* pVeh = *(char**)(pBrain + 0x124);
    pVeh = pVeh ? pVeh - 0x20 : 0;
    if ((*(unsigned char*)(pVeh + 0x1551) & 0x10) == 0)
    {
        if (*(unsigned*)(pMgr + 0xA8) < 0x5DC)
        {
            void* pEvt = sub_82140960(g_AIEventPool_82BACF90, 0x48);
            if (pEvt)
                sub_821A9768(pEvt, pBrain ? pBrain + 0x20 : 0, 1);
            sub_82140A40(pMgr, pEvt);
        }
        pThis[0x68] = 1;
        return;
    }
    if (pThis[0x69] == 0)
    {
        float fNow = g_f83071084;
        if (1.0f <= fNow - *(float*)(pThis + 0x6C))
        {
            if (sub_821A9C80(pThis) != 0)
                pThis[0x69] = 1;
            *(float*)(pThis + 0x6C) = fNow;
            *(float*)(pThis + 0x70) = *(float*)(pThis + 0x70) + 1.0f;
        }
    }
    if (pThis[0x69] != 0)
    {
        char* pComp = sub_82A11B20(*(void**)(*(char**)(pThis + 0x58) + 0x18), g_AIComponentKey_82DED2DC);
        sub_8213E580(pComp + 0x10);
        pComp[4] = 1;
        *(int*)(pComp + 0x98) = 0xD;
    }
}

extern bool sub_824DED60(void* pThis);
extern char sub_82483C88(void* pBody); // cBody::IsUpsideDown
extern int sub_824D8E08(void* pThis, void* pOther, int nIndex);
extern int sub_824DA028(void* pBody, int nSeat);
extern int sub_824DFC00(char* pChar); // retail 824DFC00
extern char* g_pUnknown82DE2674;
extern unsigned int g_nUnknown8307107C;

// retail 824D9038 - PROVISIONAL name: is the seat that sub_824DA028 pairs with nSeat held by an occupant (+0xC40) that can be
// displaced (not attached, not sub_824DFC00, and seated more than 5 ticks ago)?
char AI_cExitVehicleAgent_IsSeatBlocked_824D9038(void* pBody, void* pVeh, int nSeat)
{
    char* p = (char*)pBody;
    int nOther = sub_824DA028(pBody, nSeat);
    int nCount = (int)(*(char**)(p + 0xC30) - (p + 0xC30) - 0x10) >> 2;
    if (nCount > nOther)
    {
        char* pChar = *(char**)(p + 0xC40 + nOther * 4);
        if (pChar)
        {
            char* pAttached = *(char**)(pChar + 0xBC);
            if ((!pAttached || !(pAttached - 0x20)) && sub_824DFC00(pChar) == 0)
            {
                unsigned int nNow = g_pUnknown82DE2674 ? g_nUnknown8307107C : 0;
                if (*(unsigned int*)pChar + 5 < nNow)
                    return 1;
            }
        }
    }
    return 0;
}

// retail 821A9C80 - PROVISIONAL name: can the character exit now? Always true after 4 retries (+0x70); else checks the body/seat state.
char AI_cExitVehicleAgent_CanExit_821A9C80(char* pThis)
{
    if (*(float*)(pThis + 0x70) > 4.0f)
        return 1;
    char* pBrain = *(char**)(*(char**)(pThis + 0x58) + 0xC0);
    char* pVeh = *(char**)(pBrain + 0x124);
    pVeh = pVeh ? pVeh - 0x20 : 0;
    char* pBody = *(char**)(pVeh + 0x15CC);
    if (sub_824DED60(pBody) == 0)
        return 0;
    if (sub_82483C88(pBody) == 0)
    {
        bool bBlocked;
        if (pBody[0x370] == 0 || *(int*)(pBody + 0x358) == 0 || *(char*)(*(int*)(pBody + 0x358) + 0x6B) == 0)
            bBlocked = false;
        else
            bBlocked = true;
        if (!bBlocked && ((int(*)(void*))(*(void***)pBody)[0x218 / 4])(pBody) == 0)
        {
            int nSeat = *(unsigned char*)(pVeh + 0x155E);
            if (sub_824D8E08(pBody, pVeh, nSeat) != 0)
                return 1;
            if (AI_cExitVehicleAgent_IsSeatBlocked_824D9038(pBody, pVeh, nSeat) != 0)
            {
                int nAlt = sub_824DA028(pBody, nSeat);
                if (sub_824D8E08(pBody, pVeh, nAlt) != 0)
                    return 1;
            }
            return 0;
        }
    }
    return 1;
}

// retail 821A9BF0 (no .pdata): RetName virtual of cExitVehicleAgent (PROVISIONAL free-function form; agent base unmodelled)
const char* cExitVehicleAgent_RetName_821A9BF0(void* pThis)
{
    return "ExitVehicleAgent";
}
