#include <xtl.h>
#include <xboxmath.h>
#include <math.h>
#include "ai/cPointLockQuery.h"
// z:\rtw\depts\prog\libraries\shared\ai\agents\cIntelliFleeAgent.cpp (part)
extern void sub_82190688(void* pThis);       // retail 82190688 (cMoveAgent common init)
extern short sub_821FBA20(int a, int b, const char* pName); // retail 821FBA20 (cAIInterestingObjectManager type lookup)
extern unsigned char* g_pUnknown82DE2368;         // cAiManager instance
extern int g_i82BAB350;                      // retail 82BAB350
extern float g_f82BAB360;                    // retail 82BAB360
extern void StartPhase110(int p);            // retail 8219D9C8
extern char AI_cIntelliFleeAgent_IsThreatFar_8219D450(char* pThis); // retail 8219D450
extern int g_i82DFEAF0;                      // retail 82DFEAF0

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
extern void AI_cIntelliFleeAgent_Restart_8219D308(char* pThis); // retail 8219D308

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
        AI_cIntelliFleeAgent_Restart_8219D308(pThis);
}

// retail 8219E560 (PROVISIONAL name; vtable 8207E5A4 slot 23): when the object at +0xA0 is in state 4, calls virtual 0xA with the int at +0x9D4 of the linked object (+0x9C, stored 0x20 past its start); then steps the interval at +0xAC/+0xB0/+0xB4 and stores the chosen int in +0xB8. Returns whether the flag at +0xC equals 1.
bool cIntelliFleeAgent_Slot23_8219E560(char* pThis)
{
    if (*(int*)(*(char**)(pThis + 0xA0) + 0x14) == 4)
    {
        char* pLinked = *(char**)(pThis + 0x9C);
        pLinked = pLinked ? pLinked - 0x20 : 0;
        ((void (*)(char*, int))(*(void***)pThis)[0x28 / 4])(pThis, *(int*)(pLinked + 0x9D4));
        if (pThis[0xC] != 0)
        {
            float f0 = *(float*)(pThis + 0xB0);
            float f13 = *(float*)(pThis + 0xB4);
            int nResult;
            if (f0 > f13 || f0 > *(float*)(pThis + 0xAC))
            {
                if (f13 >= f0 || f13 > *(float*)(pThis + 0xAC))
                {
                    nResult = *(int*)(pThis + 0xBC);
                }
                else
                {
                    nResult = *(int*)(pThis + 0x2C);
                    *(float*)(pThis + 0xAC) = f13;
                }
            }
            else
            {
                *(float*)(pThis + 0xAC) = f0;
                nResult = 0;
            }
            *(int*)(pThis + 0xB8) = nResult;
        }
    }
    else
    {
        pThis[0xC] = 1;
        *(float*)(pThis + 0xAC) = *(float*)(pThis + 0xB0);
        *(int*)(pThis + 0xB8) = 0;
    }
    return pThis[0xC] == 1;
}

// retail 8219E488 (PROVISIONAL name; vtable 8207E5A4 slot 10): resets the base (Linear_82A27C60), unlinks the handle at +0x90 (vtable 8207B734: +4 prev, +8 next, +0xC target) and clears the state words.
extern void Linear_82A27C60(char* pThis); // retail 82A27C60
extern float g_f820ED64C;                 // retail 820ED64C
void cIntelliFleeAgent_Slot10_8219E488(char* pThis)
{
    Linear_82A27C60(pThis);
    char* pHandle = pThis + 0x90;
    if (*(int*)(pHandle + 0xC) != 0)
    {
        char* pPrev = *(char**)(pHandle + 4);
        char* pNext = *(char**)(pHandle + 8);
        *(char**)(pNext + 4) = pPrev;
        *(char**)(pPrev + 8) = pNext;
    }
    *(int*)(pHandle + 0xC) = 0;
    *(int*)(pThis + 0xA0) = 0;
    *(int*)(pThis + 0xBC) = 0;
    *(int*)(pThis + 0xB8) = 0;
    *(float*)(pThis + 0xAC) = g_f820ED64C;
}

// retail 8219E6D8 (PROVISIONAL name; vtable 8207E5A4 slot 22): walks the chain of nodes registered for pArg (node table at +0x50 of the object at +4, indexed by *pArg); each node's virtual 0x8 (0x20/4) must accept (id from the linked object +0x9D4, pArg, a stack record, nArg) or the walk returns 0; the next node is found through the node's child table (+0x6C, count +0x70, stride 0x10, key at +8, child at +0xC). Then forwards to 82A27D10.
extern char Vtbl_8207CAF4[]; // retail 8207CAF4
extern int sub_82A27D10(char* pThis, int* pArg, int nArg); // retail 82A27D10
int cIntelliFleeAgent_Slot22_8219E6D8(char* pThis, int* pArg, int nArg)
{
    char* pTable = *(char**)(*(char**)((char*)pArg + 4) + 0x50);
    char* pNode;
    if (pTable == 0)
        pNode = 0;
    else
        pNode = *(char**)(pTable + pArg[0] * 4);
    struct sRecord { void* pVtbl; int nValue; } record;
    record.nValue = 0;
    record.pVtbl = Vtbl_8207CAF4;
    while (pNode != 0)
    {
        char* pLinked = *(char**)(pThis + 0x90 + 0xC);
        pLinked = pLinked ? pLinked - 0x20 : 0;
        char bOk = ((char (*)(char*, int, int*, void*, int))(*(void***)pNode)[0x20 / 4])(pNode, *(int*)(pLinked + 0x9D4), pArg, &record, nArg);
        if (!bOk)
            return 0;
        unsigned nChildren = *(unsigned*)(pNode + 0x70);
        unsigned i = 0;
        if (nChildren == 0)
            break;
        char* pChildren = *(char**)(pNode + 0x6C);
        char* pKey = pChildren + 8;
        while (*(int**)pKey != pArg)
        {
            ++i;
            pKey += 0x10;
            if (i >= nChildren)
                goto done;
        }
        pNode = *(char**)(pChildren + i * 0x10 + 0xC);
        if (pNode == 0)
            break;
    }
done:
    return sub_82A27D10(pThis, pArg, nArg);
}

extern float g_f820ED814;  // retail 820ED814

// retail 8219D658 - PROVISIONAL name: when in state 1 switches to state 4 and rolls a random float in [+0x114, +0x118] into +0x11C using the cAiManager LCG (seed +0x23C, clears +0x240).
void AI_cIntelliFleeAgent_PickRandomTime_8219D658(char* pThis)
{
    if (*(int*)(pThis + 0x108) != 1)
        return;
    float fMin = *(float*)(pThis + 0x114);
    float fRange = *(float*)(pThis + 0x118) - fMin;
    *(int*)(pThis + 0x108) = 4;
    char* pMgr = (char*)g_pUnknown82DE2368;
    *(int*)(pMgr + 0x240) = 0;
    unsigned int nSeed = *(unsigned int*)(pMgr + 0x23C) * 0x41C64E6Du + 0x3039;
    *(unsigned int*)(pMgr + 0x23C) = nSeed;
    unsigned int nRand = (nSeed >> 16) & 0x7FFF;
    *(float*)(pThis + 0x11C) = ((float)nRand * fRange) * g_f820ED814 + fMin;
}

// retail 8219D6D0 - PROVISIONAL name: ends the flee: in states 2/3 sets bits 3..4 of the character flag byte (+0x18D0 via brain+0x124) and clears brain+0xA80; states 2/3/4 return to state 1.
void AI_cIntelliFleeAgent_EndFlee_8219D6D0(char* pThis)
{
    int nState = *(int*)(pThis + 0x108);
    if (nState == 2 || nState == 3)
    {
        char* pBrain = *(char**)(*(char**)(pThis + 0x58) + 0xC0);
        char* pSub = *(char**)(pBrain + 0x124);
        char* pChar = (pSub != 0) ? pSub - 0x20 : 0;
        pChar[0x18D0] = (pChar[0x18D0] & 0xE7) | 8;
        pBrain[0xA80] = 0;
    }
    nState = *(int*)(pThis + 0x108);
    if (nState == 2 || nState == 3 || nState == 4)
        *(int*)(pThis + 0x108) = 1;
}

// retail 8219D890 - PROVISIONAL name: state (+0x104) 2 returns to 1; state 3 sets bits 3..4 of the character flag byte (+0x18D0 via brain+0x124), clears brain+0xA80 and returns to 1.
void AI_cIntelliFleeAgent_EndSubState_8219D890(char* pThis)
{
    if (*(int*)(pThis + 0x104) == 2)
        *(int*)(pThis + 0x104) = 1;
    if (*(int*)(pThis + 0x104) != 3)
        return;
    char* pBrain = *(char**)(*(char**)(pThis + 0x58) + 0xC0);
    char* pSub = *(char**)(pBrain + 0x124);
    char* pChar = (pSub != 0) ? pSub - 0x20 : 0;
    pChar[0x18D0] = (pChar[0x18D0] & 0xE7) | 8;
    pBrain[0xA80] = 0;
    *(int*)(pThis + 0x104) = 1;
}

extern "C" float sqrtf(float);
extern unsigned char sub_82A03148(void* pA, void* pB, float* pPos, float* pT, float* pNormal);

extern void* sub_82185520(unsigned int nSize); // retail 82185520 (pool allocate)

// retail 8219EB90 (PROVISIONAL name): factory for the 0x14-byte member object of vtable 8207E5A4 (registry entry 820F1C98).
char* cIntelliFleeAgent_Create_8219EB90()
{
    char* p = (char*)sub_82185520(0x14);
    if (p != 0)
    {
        *(int*)(p + 4) = 0;
        *(void**)p = Vtbl_8207E5A4;
        *(int*)(p + 0x10) = 0;
        return p;
    }
    return 0;
}

// retail 8219EBE8: vtable 8207E5A4 slot 2 (PROVISIONAL name): 0 when the segment from pFrom to pTo crosses the sphere around the last
// tracked object within the radius at +0xC, otherwise 1 with the segment length written to pLength.
int cIntelliFleeAgent_Slot2_8219EBE8(char* pThis, void* pUnused, float* pFrom, float* pTo, float* pLength)
{
    char* pList = *(char**)(*(char**)(pThis + 0x10) + 0xC0) + 0x994;
    void** ppBegin = *(void***)(pList + 0x18);
    if (ppBegin)
    {
        void** ppEnd = *(void***)(pList + 0x1C);
        if (ppEnd - ppBegin)
        {
            void* pObj = ppEnd[-1];
            if (pObj)
            {
                float afNormal[3] = { 0.0f, 0.0f, 0.0f };
                float fT = g_f82BAB360;
                float afBuffer[4];
                typedef float* (*tGetPos)(float*, void*);
                const float* pPos = (*(tGetPos**)pObj)[0x30 / 4](afBuffer, pObj);
                float afPos[3];
                afPos[0] = pPos[0];
                afPos[1] = pPos[1];
                afPos[2] = pPos[2];
                if (sub_82A03148(pFrom, pTo, afPos, &fT, afNormal) && !(fT > *(float*)(pThis + 0xC)))
                    return 0;
            }
        }
    }
    float x = pTo[0] - pFrom[0];
    float y = pTo[1] - pFrom[1];
    float z = pTo[2] - pFrom[2];
    *pLength = sqrtf(y * y + x * x + z * z);
    return 1;
}

extern void AI_cIdleAgent_StartPhase_8218FAF8(char* pThis, unsigned* pParams, unsigned char bA, unsigned char bB,
                                              unsigned char bC, float fA, float fB);

// retail 8219DC30: vtable 8207DA48 slot 10 (PROVISIONAL name): reacts to an (event, group, id) notification.
void cIntelliFleeAgent_Slot10_8219DC30(char* pThis, int nEvent, int nGroup, int nId)
{
    if (nEvent == 1)
    {
        if (nGroup == 2)
        {
            if (nId == 3)
            {
                if (*(int*)(pThis + 0x110) == 1)
                {
                    *(int*)(pThis + 0x110) = 2;
                    AI_cIdleAgent_StartPhase_8218FAF8(pThis, (unsigned*)(pThis + 0x124), 1, 1, 0, g_f82BAB360, g_f82BAB360);
                }
                if (*(int*)(pThis + 0x110) == 3)
                    AI_cIntelliFleeAgent_FlushEvents_8219DA48(pThis);
            }
            else if (nId == 4)
            {
                if (*(int*)(pThis + 0x110) == 2)
                {
                    *(int*)(pThis + 0x110) = 1;
                    AI_cIdleAgent_StartPhase_8218FAF8(pThis, (unsigned*)(pThis + 0x130), 0, 1, 0, 0.5f, g_f82BAB360);
                }
                if (*(int*)(pThis + 0x110) == 3)
                    AI_cIntelliFleeAgent_FlushEvents_8219DA48(pThis);
            }
        }
        else if (nGroup == 3 && (nId == 4 || nId == 3))
        {
            if (*(int*)(pThis + 0x108) == 2 || *(int*)(pThis + 0x108) == 3)
            {
                AI_cIntelliFleeAgent_EndFlee_8219D6D0(pThis);
                AI_cIntelliFleeAgent_PickRandomTime_8219D658(pThis);
            }
        }
    }
}

extern void cChaseAgent_Slot3_821903C0(char* pThis);

// retail 8219CA48: vtable 8207DA48 slot 3 (PROVISIONAL name): cChaseAgent state checksum plus the flee members.
void cIntelliFleeAgent_Slot3_8219CA48(char* pThis)
{
    cChaseAgent_Slot3_821903C0(pThis);
    double* pSum = (double*)(pThis + 0x38);
    unsigned short* pCount = (unsigned short*)(pThis + 0x4A);

    double dRest = (double)(__int64)(*(int*)(pThis + 0xD0) != 0);
    for (int i = 0x123; i >= 0x120; --i)
        dRest += (double)(__int64)*(unsigned char*)(pThis + i);
    dRest += *(float*)(pThis + 0x11C);
    dRest += *(float*)(pThis + 0x118);
    dRest += *(float*)(pThis + 0x114);
    for (int j = 0x110; j >= 0x104; j -= 4)
        dRest += (double)(__int64)*(int*)(pThis + j);
    dRest += *(float*)(pThis + 0x100);
    dRest += *(float*)(pThis + 0xFC);
    dRest += *(float*)(pThis + 0xF8);
    dRest += *(float*)(pThis + 0xF4);
    dRest += *(float*)(pThis + 0xF0);
    dRest += (double)(__int64)*(int*)(pThis + 0xEC);
    *pCount = *pCount + 18;
    *pSum = dRest + *pSum;

    for (int n = 0x124; n <= 0x16C; n += 0xC)
    {
        *pCount = *pCount + 1;
        int nTriple = *(int*)(pThis + n + 8) + *(int*)(pThis + n + 4) + *(int*)(pThis + n);
        *pSum = (double)(__int64)nTriple + *pSum;
    }
}

// retail 8219D308. PROVISIONAL name
void AI_cIntelliFleeAgent_Restart_8219D308(char* pThis)
{
    pThis[0x123] = 1;
    if ((unsigned char)AI_cIntelliFleeAgent_IsThreatFar_8219D450(pThis)) {
        pThis[0x120] = 1;
        StartPhase110((int)pThis);
        return;
    }
    AI_cIntelliFleeAgent_EndSubState_8219D890(pThis);
    AI_cIntelliFleeAgent_EndFlee_8219D6D0(pThis);
    if (*(int*)(pThis + 0x110) == 3) {
        *(int*)(pThis + 0x110) = 2;
        AI_cIdleAgent_StartPhase_8218FAF8(pThis, (unsigned*)(pThis + 0x124), 1, 1, 0, 0.5f, g_f82BAB360);
    }
    if (*(int*)(pThis + 0x110) == 0) {
        *(int*)(pThis + 0x110) = 1;
        AI_cIdleAgent_StartPhase_8218FAF8(pThis, (unsigned*)(pThis + 0x130), 0, 1, 0, 0.5f, g_f82BAB360);
    }
}

// retail 8219D450. PROVISIONAL name
char AI_cIntelliFleeAgent_IsThreatFar_8219D450(char* pThis)
{
    char* pCharacter = *(char**)(*(char**)(pThis + 0x58) + 0xC0);
    XMVECTOR vPos;
    (*(void (**)(XMVECTOR*, void*))(*(char**)pCharacter + 0xB8))(&vPos, pCharacter);
    float fBest = *(float*)(pThis + 0xF0) * *(float*)(pThis + 0xF0);
    char* pList = pCharacter + 0x994;
    char** pBegin = *(char***)(pList + 0x18);
    if (pBegin != 0 && (*(char***)(pList + 0x1C) - pBegin) != 0) {
        char* pLast = (*(char***)(pList + 0x1C))[-1];
        if (pLast != 0 &&
            (unsigned char)(*(char (**)(void*, int))(*(char**)(pLast + 0x14) + 4))(pLast + 0x14, g_i82DFEAF0) &&
            pLast[0x93] != 0) {
            XMVECTOR vTarget;
            (*(void (**)(XMVECTOR*, void*))(*(char**)pLast + 0x30))(&vTarget, pLast);
            XMVECTOR vDiff = XMVectorSubtract(vTarget, vPos);
            float fDistSq;
            XMStoreScalar(&fDistSq, XMVector3Dot(vDiff, vDiff));
            if (fDistSq < fBest) {
                fBest = fDistSq;
            }
        }
    }
    return !(fBest > *(float*)(pThis + 0xF8) * *(float*)(pThis + 0xF8));
}

extern void sub_8218FC80(void* pThis, char* pAnim, int a, int b, int c, float f1, float f2); // retail 8218FC80
extern float g_fUnknown8207047C;             // retail 8207047C

// retail 8219D8F0 - PROVISIONAL name: state 3 returns the held character to standing once its flag bit 3 is set
// (state 2); state 2 starts the animation at +0x154 when the bit clears (state 3).
void AI_cIntelliFleeAgent_UpdateCower_8219D8F0(char* pThis)
{
    if (*(int*)(pThis + 0x104) == 3)
    {
        char* pOwner = *(char**)(*(char**)(pThis + 0x58) + 0xC0);
        char* pRef = *(char**)(pOwner + 0x124);
        char* pTarget = pRef != 0 ? pRef - 0x20 : 0;
        if (pTarget[0x53C] & 8)
        {
            pRef = *(char**)(pOwner + 0x124);
            char* pBase = pRef != 0 ? pRef - 0x20 : 0;
            char* pSub = pBase + 0x1430;
            pSub[0x4A0] = (pSub[0x4A0] & 0xE7) | 8;
            pOwner[0xA80] = 0;
            *(int*)(pThis + 0x104) = 2;
        }
    }
    if (*(int*)(pThis + 0x104) == 2)
    {
        char* pRef = *(char**)(*(char**)(*(char**)(pThis + 0x58) + 0xC0) + 0x124);
        char* pTarget = pRef != 0 ? pRef - 0x20 : 0;
        if (!(pTarget[0x53C] & 8))
        {
            *(int*)(pThis + 0x104) = 3;
            sub_8218FC80(pThis, pThis + 0x154, 1, 0, 1, g_fUnknown8207047C, g_fUnknown8207047C);
        }
    }
}

extern unsigned sub_82186A98(void* pSet);                                  // retail 82186A98 (count)
float AI_cIntelliFleeAgent_PathWeight_8219EA58(char* pThis, const float* pFrom, const float* pPos); // retail 8219EA58
extern char g_Unknown82BAB350[];                                                  // retail 82BAB350 (tuning block)
extern const float g_fUnknown82BAAEEC;                                            // retail 82BAAEEC (lock radius)
extern const float g_flt82072F40;                                                 // retail 82072F40
extern unsigned char* g_pUnknown82DE2368;                                  // retail 82DE2368


// retail 8219EA58 (PROVISIONAL name): weights a flee position by how close the run from pFrom passes to the last known threat
float AI_cIntelliFleeAgent_PathWeight_8219EA58(char* pThis, const float* pFrom, const float* pPos)
{
    int nLink = *(int*)(pThis + 0x9C);
    float fBest = *(float*)(pThis + 0xA8);
    char* pObj = nLink ? (char*)(nLink - 0x20) : 0;
    char* pList = pObj + 0x994;
    void** ppBegin = *(void***)(pList + 0x18);
    if (ppBegin != 0 && *(void***)(pList + 0x1C) - ppBegin != 0)
    {
        void* pLast = (*(void***)(pList + 0x1C))[-1];
        if (pLast != 0)
        {
            float afOut[3] = { 0.0f, 0.0f, 0.0f };
            float fDistance = *(float*)(g_Unknown82BAB350 + 0x10);
            float afBuf[4];
            const float* pLastPos = ((const float* (*)(float*, void*))(*(void***)pLast)[0x30 / 4])(afBuf, pLast);
            float afLast[3] = { pLastPos[0], pLastPos[1], pLastPos[2] };
            float afTo[3] = { pPos[0], pPos[1], pPos[2] };
            float afFrom[3] = { pFrom[0], pFrom[1], pFrom[2] };
            if (sub_82A03148(afFrom, afTo, afLast, &fDistance, afOut) && fDistance < fBest)
                fBest = fDistance;
        }
    }
    float fOne = *(float*)(g_Unknown82BAB350 + 0x14);
    return fOne / (fOne + fBest) + fOne;
}

// PROVISIONAL: true when somebody other than pOwner holds a point lock near pPos
static __forceinline bool IntelliFlee_IsLockedByOther(const float* pPos, float fRadius, void* pOwner)
{
    cPointLockQuery* pQuery = *(cPointLockQuery**)(g_pUnknown82DE2368 + 0x1C4);
    float afPos[3];
    afPos[0] = pPos[0];
    afPos[1] = pPos[1];
    afPos[2] = pPos[2];
    for (void** ppLock = pQuery->FindFirst(afPos, fRadius * fRadius); ppLock != 0; ppLock = pQuery->FindNext())
    {
        if (*ppLock != pOwner)
            return true;
    }
    return false;
}

// retail 8219E850 (PROVISIONAL name): scores pPos as a place to flee to
float AI_cIntelliFleeAgent_ScorePosition_8219E850(char* pThis, const float* pPos, unsigned nIndex)
{
    XMVECTOR vPos = *(const XMVECTOR*)pPos;
    float fRange = *(float*)(pThis + 0xA4);
    float fBest = fRange * fRange;
    int nLink = *(int*)(pThis + 0x9C);
    char* pObj = nLink ? (char*)(nLink - 0x20) : 0;
    char* pList = pObj + 0x994;
    void** ppBegin = *(void***)(pList + 0x18);
    if (ppBegin != 0 && *(void***)(pList + 0x1C) - ppBegin != 0)
    {
        void* pLast = (*(void***)(pList + 0x1C))[-1];
        if (pLast != 0)
        {
            XMVECTOR vBuf;
            XMVECTOR* pLastPos = ((XMVECTOR* (*)(XMVECTOR*, void*))(*(void***)pLast)[0x30 / 4])(&vBuf, pLast);
            XMVECTOR vDelta = XMVectorSubtract(vPos, *pLastPos);
            float fDistSq = XMVector3Dot(vDelta, vDelta).x;
            if (fDistSq < fBest)
                fBest = fDistSq;
        }
    }
    float fRangeSq = *(float*)(pThis + 0xA4) * *(float*)(pThis + 0xA4);
    float fScore;
    if (nIndex == *(unsigned*)(g_Unknown82BAB350 + 4))
        fScore = *(float*)(g_Unknown82BAB350 + 0x14);
    else
        fScore = (fRangeSq - fBest) / fRangeSq;

    nLink = *(int*)(pThis + 0x9C);
    pObj = nLink ? (char*)(nLink - 0x20) : 0;
    XMVECTOR vSelf;
    ((void (*)(XMVECTOR*, void*))(*(void***)pObj)[0xB8 / 4])(&vSelf, pObj);
    XMVECTOR vDelta = XMVectorSubtract(vSelf, vPos);
    float fDist = sqrtf(XMVector3Dot(vDelta, vDelta).x);
    fRange = *(float*)(pThis + 0xA4);
    if (fDist > fRange)
        fScore = (fDist / fRange - *(float*)(g_Unknown82BAB350 + 0x14)) + fScore;
    fScore = AI_cIntelliFleeAgent_PathWeight_8219EA58(pThis, (const float*)&vSelf, pPos) * fScore;

    nLink = *(int*)(pThis + 0x9C);
    pObj = nLink ? (char*)(nLink - 0x20) : 0;
    if (IntelliFlee_IsLockedByOther(pPos, g_fUnknown82BAAEEC, *(void**)(pObj + 0x9D4)))
        return g_flt82072F40;
    return fScore;
}

// retail 8219E7E8 (PROVISIONAL name): copies the set's position and passes it with its count to 8219E850.
void AI_cIntelliFleeAgent_FleeFrom_8219E7E8(void* pThis, char* pSet)
{
    unsigned nCount = sub_82186A98(pSet);
    float afPos[3];
    afPos[0] = *(float*)(pSet + 4);
    afPos[1] = *(float*)(pSet + 8);
    afPos[2] = *(float*)(pSet + 0xC);
    AI_cIntelliFleeAgent_ScorePosition_8219E850((char*)pThis, afPos, nCount);
}
