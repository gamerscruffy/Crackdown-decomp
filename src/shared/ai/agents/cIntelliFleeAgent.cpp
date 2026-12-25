// z:\rtw\depts\prog\libraries\shared\ai\agents\cIntelliFleeAgent.cpp (part)
extern void sub_82190688(void* pThis);       // retail 82190688 (cMoveAgent common init)
extern short sub_821FBA20(int a, int b, const char* pName); // retail 821FBA20 (cAIInterestingObjectManager type lookup)
extern char* g_pUnknown82DE2368;             // cAiManager instance
extern int g_i82BAB350;                      // retail 82BAB350
extern float g_f82BAB360;                    // retail 82BAB360

typedef int (*VFuncRetInt)(void* pThis);
typedef void (*VFuncVoidPtr)(void* pThis, void* pArg);
#define VSLOT(obj, off) (*(void***)(obj))[(off) / 4]

extern char* AI_cMoveAgent_Construct_821901D0(char* pThis, int nOwner);
extern char Vtbl_8207DA48[];
extern char Vtbl_8207E5A4[];
extern int g_aGlueResults_82BAAE84[2]; // retail 82BAAE84 ([0] is the shared default int)

// retail 8219C840 - PROVISIONAL name: cIntelliFleeAgent constructor (vtable 8207DA48, cMoveAgent base; owner stored at +0xE4, +0x124..+0x174 filled with the 82BAAE84 default).
char* AI_cIntelliFleeAgent_Construct_8219C840(char* pThis, int nOwner)
{
    AI_cMoveAgent_Construct_821901D0(pThis, nOwner);
    *(void**)pThis = Vtbl_8207DA48;
    *(int*)(pThis + 0xD0) = 0;
    *(int*)(pThis + 0xD8) = 0;
    *(void**)(pThis + 0xD4) = Vtbl_8207E5A4;
    *(int*)(pThis + 0xE4) = nOwner;
    *(int*)(pThis + 0xE8) = 0;
    *(int*)(pThis + 0xEC) = g_i82BAB350;
    *(float*)(pThis + 0xF0) = g_f82BAB360;
    *(float*)(pThis + 0xF4) = g_f82BAB360;
    *(float*)(pThis + 0xF8) = g_f82BAB360;
    *(float*)(pThis + 0xFC) = g_f82BAB360;
    *(float*)(pThis + 0x100) = g_f82BAB360;
    *(int*)(pThis + 0x104) = 0;
    *(int*)(pThis + 0x108) = 0;
    *(int*)(pThis + 0x10C) = 0;
    *(int*)(pThis + 0x110) = 0;
    *(float*)(pThis + 0x114) = g_f82BAB360;
    *(float*)(pThis + 0x118) = g_f82BAB360;
    *(float*)(pThis + 0x11C) = g_f82BAB360;
    pThis[0x120] = 0;
    pThis[0x121] = 0;
    pThis[0x122] = 0;
    pThis[0x123] = 0;
    for (int nOff = 0x124; nOff <= 0x174; nOff += 4)
        *(int*)(pThis + nOff) = g_aGlueResults_82BAAE84[0];
    *(short*)(pThis + 0x178) = 0;
    pThis[0x9B] = 0;
    return pThis;
}

// retail 8219CD60 - PROVISIONAL name: flee-agent init (cMoveAgent init, caches object id/pos from the brain object at +0x68, resets flee state, looks up the FleeingCharacter interesting-object type).
void AI_cIntelliFleeAgent_Init_8219CD60(char* pThis)
{
    sub_82190688(pThis);
    void* pObj = *(void**)(pThis + 0x68);
    *(int*)(pThis + 0xE8) = ((VFuncRetInt)VSLOT(pObj, 0x38))(pObj);
    pObj = *(void**)(pThis + 0x68);
    ((VFuncVoidPtr)VSLOT(pObj, 0x3C))(pObj, pThis + 0xD4);
    *(int*)(pThis + 0xEC) = g_i82BAB350;
    *(int*)(pThis + 0x10C) = 0;
    *(int*)(pThis + 0x110) = 0;
    *(float*)(pThis + 0x11C) = g_f82BAB360;
    *(int*)(pThis + 0x108) = 0;
    *(float*)(pThis + 0x100) = *(float*)(pThis + 0xFC);
    *(int*)(pThis + 0x104) = 0;
    pThis[0x122] = 0;
    pThis[0x120] = 0;
    pThis[0x121] = 0;
    pThis[0x123] = 0;
    pThis[0x9A] = 1;
    if (*(short*)(pThis + 0x178) == 0)
    {
        *(short*)(pThis + 0x178) = sub_821FBA20(*(int*)(g_pUnknown82DE2368 + 0x160), *(int*)(*(char**)(pThis + 0x58) + 0xC0), "Config\\InterestingObjects\\Types\\FleeingCharacter");
    }
}

extern void sub_82A20C20(int nOwner, void* pObj);    // retail 82A20C20
extern char* g_pUnknown82DE2674;                     // retail 82DE2674 (cGameManager instance)

// retail 8219D3D8 - PROVISIONAL name: releases the object at +0xD0 (slot 0x14, then freed through the manager at +0x1BC), clears it and stamps +0xEC with the game clock.
void AI_cIntelliFleeAgent_ReleaseObject_8219D3D8(char* pThis)
{
    int nOwner = *(int*)(g_pUnknown82DE2368 + 0x1BC);
    void* pObj = *(void**)(pThis + 0xD0);
    ((void (*)(void*))VSLOT(pObj, 0x14))(pObj);
    sub_82A20C20(nOwner, *(void**)(pThis + 0xD0));
    *(int*)(pThis + 0xD0) = 0;
    *(int*)(pThis + 0xEC) = *(int*)(*(char**)(g_pUnknown82DE2674 + 0x274) + 0x20);
}

extern void* sub_82140960(void* pPool, int nSize);      // cAIEvent pool allocate
extern void sub_82140A40(void* pMgr, void* pEvent);     // cAIEventManager::Post
extern void sub_8213FE38(void* pEvent, int nType, void* pSubject); // cAIEvent ctor
extern void sub_8218FC18(char* pThis);
extern char g_AIEventPool_82BACF90[];
extern char* g_pAIEventMgr_82DE23A4;
extern char Vtbl_8207E620[];
extern char Vtbl_8207E644[];
extern char Vtbl_8207E668[];
extern char Vtbl_8207C2F0[];
extern char Vtbl_820C49A0[];

static __forceinline void FleePostEvent(char* pBrain, int nType, char* pVtbl)
{
    char* pMgr = g_pAIEventMgr_82DE23A4;
    if (*(unsigned*)(pMgr + 0xA8) < 0x5DC)
    {
        int* p = (int*)sub_82140960(g_AIEventPool_82BACF90, 0x40);
        if (p)
        {
            sub_8213FE38(p, nType, pBrain ? pBrain + 0x20 : 0);
            p[0] = (int)pVtbl;
            p[5] = (int)Vtbl_8207C2F0;
            p[7] = (int)Vtbl_820C49A0;
        }
        sub_82140A40(pMgr, p);
    }
}

// retail 8219DA48 - PROVISIONAL name: flush pending flee events (flags +0x122/+0x120/+0x121 -> event types 0x7A/0x7B/0x7C); also releases running phase 1-3 state.
void AI_cIntelliFleeAgent_FlushEvents_8219DA48(char* pThis)
{
    char* pBrain = *(char**)(*(char**)(pThis + 0x58) + 0xC0);
    int nPhase = *(int*)(pThis + 0x110);
    if (nPhase == 1 || nPhase == 2 || nPhase == 3)
    {
        sub_8218FC18(pThis);
        *(int*)(pThis + 0x110) = 0;
    }
    if (pThis[0x122] != 0)
    {
        FleePostEvent(pBrain, 0x7A, Vtbl_8207E620);
        pThis[0x122] = 0;
    }
    if (pThis[0x120] != 0)
    {
        FleePostEvent(pBrain, 0x7B, Vtbl_8207E644);
        pThis[0x120] = 0;
    }
    if (pThis[0x121] != 0)
    {
        FleePostEvent(pBrain, 0x7C, Vtbl_8207E668);
        pThis[0x121] = 0;
    }
}

// retail 8219C7F0 (no .pdata): RetName virtual of cIntelliFleeAgent (PROVISIONAL free-function form; agent base unmodelled)
const char* cIntelliFleeAgent_RetName_8219C7F0(void* pThis)
{
    return "IntelliFleeAgent";
}
