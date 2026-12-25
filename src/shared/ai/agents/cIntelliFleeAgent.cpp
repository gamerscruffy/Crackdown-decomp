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

extern char g_Unknown82DF03C4[]; // retail 82DF03C4 (data object)

// retail 8219C7E0: vtable 8207E5A4 slot 1 - returns the address of the data object at 82DF03C4 (PROVISIONAL name)
void* cIntelliFleeAgent_Slot1_8219C7E0()
{
    return g_Unknown82DF03C4;
}


extern char g_Unknown82DF02B0[]; // retail 82DF02B0 (data object)

// retail 8219C800: vtable 8207E5A4 slot 8 - returns the address of the data object at 82DF02B0 (PROVISIONAL name)
void* cIntelliFleeAgent_Slot8_8219C800()
{
    return g_Unknown82DF02B0;
}


// retail 8219E650: vtable 8207E5A4 slot 19 - forwards (this, &entry) to virtual slot 0xF, entry = 20-byte record picked by the index table of the argument (PROVISIONAL name)
void cIntelliFleeAgent_Slot19_8219E650(char* pThis, int* pArg)
{
    typedef void (*tFn)(void*, void*);
    tFn pFn = (*(tFn**)pThis)[0x3C / 4];
    char* pTable = (char*)pArg[1];
    int nIndex = *(int*)(*(char**)(pTable + 0x3C) + pArg[0] * 4);
    pFn(pThis, *(char**)(pTable + 0x18) + nIndex * 20);
}

extern int sub_82A271F0(int);

// retail 8219E230: vtable 8207E5A4 slot 6 - true when sub_82A271F0(this) returns non-zero in its low byte (PROVISIONAL name)
bool cIntelliFleeAgent_Slot6_8219E230(void* pThis)
{
    return (sub_82A271F0((int)pThis) & 0xFF) != 0;
}

extern void cMoveAgent_PopInactive_82160940(char* pThis);   // retail 82160940
extern void sub_821FBD60(void* pThis, int nId);              // retail 821FBD60 (RemoveDynamicObject)
extern void AI_cMoveAgent_Reset_82190820(char* pThis);
extern void sub_8219D6D0(char* pThis);                       // retail 8219D6D0
extern void sub_8219D890(char* pThis);                       // retail 8219D890
extern void sub_8219D308(char* pThis);                       // retail 8219D308

// retail 821859E8: vtable 8207E5A4 slot 3 - forwards to virtual slot 2 with the 20-byte records (+4) picked by the +0x38 and
// +0x3C index tables of the argument (PROVISIONAL name)
void cIntelliFleeAgent_Slot3_821859E8(char* pThis, int nArg1, int* pArg, int nArg3)
{
    typedef void (*tFn)(void*, int, void*, void*, int);
    tFn pFn = (*(tFn**)pThis)[2];
    char* pTable = (char*)pArg[1];
    int nIndex2 = *(int*)(*(char**)(pTable + 0x38) + pArg[0] * 4);
    int nIndex3 = *(int*)(*(char**)(pTable + 0x3C) + pArg[0] * 4);
    char* pRecords = *(char**)(pTable + 0x18);
    pFn(pThis, nArg1, pRecords + nIndex2 * 20 + 4, pRecords + nIndex3 * 20 + 4, nArg3);
}

// retail 8219CE40 - PROVISIONAL name: stops the flee agent (pops the move state, releases the object at +0xD0 and the dynamic
// object at +0x178, clears the brain flags and resets the move agent)
void AI_cIntelliFleeAgent_Stop_8219CE40(char* pThis)
{
    char* pMove = *(char**)(*(char**)(pThis + 0x58) + 0x14);
    if (*(unsigned char*)(pMove + 0x180))
    {
        const int nMode = *(int*)(pMove + 0x12C);
        *(unsigned char*)(pMove + 0x180) = 0;
        if (nMode == 2)
            cMoveAgent_PopInactive_82160940(pMove);
    }
    if (*(int*)(pThis + 0xD0))
        AI_cIntelliFleeAgent_ReleaseObject_8219D3D8(pThis);
    char* pData = *(char**)(*(char**)(pThis + 0x58) + 0xC0);
    char* pObj = *(char**)(pData + 0x124);
    pObj = pObj ? pObj - 0x20 : 0;
    pObj += 0x1430;
    sub_8218FC18(pThis);
    *(unsigned char*)(pObj + 0x4A0) = (*(unsigned char*)(pObj + 0x4A0) & 0xE7) | 8;
    *(unsigned char*)(pData + 0xA80) = 0;
    const unsigned short nId = *(unsigned short*)(pThis + 0x178);
    if (nId)
    {
        sub_821FBD60(*(void**)(g_pUnknown82DE2368 + 0x160), nId);
        *(unsigned short*)(pThis + 0x178) = 0;
    }
    char* pBrain = *(char**)(pThis + 0x68);
    ((void (*)(void*, int))VSLOT(pBrain, 0x3C))(pBrain, *(int*)(pThis + 0xE8));
    AI_cMoveAgent_Reset_82190820(pThis);
}

// retail 8219D248 - PROVISIONAL name: ends the current flee phase (copies the brain's +0x134 into the target data, pops the move
// state, then stamps +0xEC with the clock or runs 8219D308)
void AI_cIntelliFleeAgent_EndPhase_8219D248(char* pThis, bool bStamp)
{
    *(int*)(*(char**)(*(char**)(pThis + 0x58) + 0xC0) + 0xAA0) = *(int*)(*(char**)(pThis + 0x68) + 0x134);
    *(unsigned char*)(pThis + 0x9A) = 1;
    ((void (*)(void*))VSLOT(pThis, 0x48))(pThis);
    char* pMove = *(char**)(*(char**)(pThis + 0x58) + 0x14);
    if (*(unsigned char*)(pMove + 0x180))
    {
        *(unsigned char*)(pMove + 0x180) = 0;
        if (*(int*)(pMove + 0x12C) == 2)
            cMoveAgent_PopInactive_82160940(pMove);
    }
    sub_8219D6D0(pThis);
    sub_8219D890(pThis);
    if (bStamp)
        *(int*)(pThis + 0xEC) = g_i82BAB350;
    else
        sub_8219D308(pThis);
}
