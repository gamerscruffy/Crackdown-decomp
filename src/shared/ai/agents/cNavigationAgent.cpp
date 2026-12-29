// z:\rtw\depts\prog\libraries\shared\ai\agents\cNavigationAgent.cpp (part)
#include <xtl.h>
#include <xboxmath.h>
#include <string.h>
#include "fundamental/Vector.h"
using namespace Fun_Runtime;

extern void sub_82192430(void* pThis, int nOwner);       // retail 82192430 (cNavigationAgent base ctor)
extern void* sub_82381650(int nSize, int a, const char* pFile, int nLine); // operator new (file/line)
extern float g_f82BAB360;
extern char Vtbl_8207E4F8[];
extern char Vtbl_8207E570[];
extern char Vtbl_8207E584[];
extern void sub_821A09E0();                  // retail 821A09E0 (callback)
extern void sub_821A0A00();                  // retail 821A0A00 (callback)

static const char s_cNavigationAgent_File[] = "z:\\rtw\\depts\\prog\\libraries\\shared\\ai\\agents\\cNavigationAgent.cpp";

// retail 821958B8 - PROVISIONAL name: cNavigationAgent constructor (base ctor, two list heads at +0xF0/+0x110, two 16-byte callback objects at +0x134/+0x138).
char* AI_cNavigationAgent_Construct_821958B8(char* pThis, int nOwner)
{
    sub_82192430(pThis, nOwner);
    *(void**)pThis = Vtbl_8207E4F8;
    *(char**)(pThis + 0xF0) = pThis + 0x100;
    *(char**)(pThis + 0x110) = pThis + 0x120;
    *(int*)(pThis + 0x130) = 0;
    *(float*)(pThis + 0x140) = g_vZero8306F480.m_Vector.x;
    *(float*)(pThis + 0x144) = g_vZero8306F480.m_Vector.y;
    *(float*)(pThis + 0x148) = g_vZero8306F480.m_Vector.z;
    *(float*)(pThis + 0x14C) = 1.0f;
    pThis[0x154] = 0;
    *(float*)(pThis + 0x150) = g_f82BAB360;
    pThis[0x155] = 0;
    int* p = (int*)sub_82381650(0x10, 0x26, s_cNavigationAgent_File, 0x29);
    if (p != 0)
    {
        p[1] = 0;
        p[3] = (int)pThis;
        p[2] = (int)sub_821A09E0;
        p[0] = (int)Vtbl_8207E570;
    }
    *(int**)(pThis + 0x134) = p;
    p = (int*)sub_82381650(0x10, 0x26, s_cNavigationAgent_File, 0x2A);
    if (p != 0)
    {
        p[1] = 0;
        p[3] = (int)pThis;
        p[2] = (int)sub_821A0A00;
        p[0] = (int)Vtbl_8207E584;
    }
    *(int**)(pThis + 0x138) = p;
    pThis[0xED] = 0;
    pThis[0xEC] = 0;
    pThis[0xD8] = 0;
    return pThis;
}

extern char* AI_cMoveAgentSub2_Hash_821924A0(char* pThis);

// retail 82195A60 - PROVISIONAL name: cNavigationAgent state-hash accumulate (the two small pointer lists at +0xF0/+0x110, then the scalar state at +0x140..+0x155).
char* AI_cNavigationAgent_Hash_82195A60(char* pThis)
{
    char* p = AI_cMoveAgentSub2_Hash_821924A0(pThis);
    for (unsigned int** pp = (unsigned int**)(p + 0x100); pp != *(unsigned int***)(p + 0xF0); pp++)
    {
        unsigned int nVal = **pp;
        *(unsigned short*)(p + 0x4A) += 1;
        *(double*)(p + 0x38) = (double)nVal + *(double*)(p + 0x38);
    }
    for (unsigned int** pp = (unsigned int**)(p + 0x120); pp != *(unsigned int***)(p + 0x110); pp++)
    {
        if (*pp != 0)
        {
            unsigned int nVal = **pp;
            *(unsigned short*)(p + 0x4A) += 1;
            *(double*)(p + 0x38) = (double)nVal + *(double*)(p + 0x38);
        }
    }
    double dAcc = (double)*(float*)(p + 0x140) + *(double*)(p + 0x38);
    *(double*)(p + 0x38) = dAcc;
    unsigned short nCount = *(unsigned short*)(p + 0x4A);
    *(unsigned short*)(p + 0x4A) = nCount + 1;
    dAcc = (double)*(float*)(p + 0x144) + dAcc;
    *(double*)(p + 0x38) = dAcc;
    *(unsigned short*)(p + 0x4A) = nCount + 2;
    *(unsigned short*)(p + 0x4A) = nCount + 6;
    *(double*)(p + 0x38) = (double)(unsigned char)p[0x155] + (double)(unsigned char)p[0x154] + (double)*(float*)(p + 0x150) + (double)*(float*)(p + 0x148) + dAcc;
    return p;
}

// retail 82196638 - PROVISIONAL name: state-hash accumulate of a cNavigationAgent subclass (int list at +0x1A0, inline storage from +0x1B0).
char* AI_cNavigationAgentSub_Hash_82196638(char* pThis)
{
    char* p = AI_cNavigationAgent_Hash_82195A60(pThis);
    int* pEnd = *(int**)(p + 0x1A0);
    unsigned int nCount = (unsigned int)(((int)pEnd - (int)(p + 0x1A0)) - 0x10) >> 2;
    if (nCount != 0)
    {
        int* pItem = (int*)(p + 0x1B0);
        unsigned int i = 0;
        do
        {
            int nVal = *pItem;
            i++;
            pItem++;
            *(unsigned short*)(p + 0x4A) += 1;
            *(double*)(p + 0x38) = (double)nVal + *(double*)(p + 0x38);
        } while (i < ((unsigned int)((*(int*)(p + 0x1A0) - (int)(p + 0x1A0)) - 0x10) >> 2));
    }
    return p;
}

typedef void* (*VFuncRetPtrV)(void* pThis);
typedef void (*VFuncVoidV)(void* pThis);
typedef int (*VFuncIntArgInt)(void* pThis, int nArg, int nFlag);
typedef void (*VFuncVoidArgPtr)(void* pThis, void* pArg);
#define VSLOT(obj, off) (*(void***)(obj))[(off) / 4]

// retail 821955A0 - PROVISIONAL name: runs slot 0x60 then slot 0x64(nArg, 1) with the path object's (+0x68->+0x1AC) callback saved and restored around them; returns the slot 0x64 result.
int AI_cNavigationAgent_RunPreservingCallback_821955A0(char* pThis, int nArg)
{
    void* pPath = *(void**)(*(char**)(pThis + 0x68) + 0x1AC);
    void* pSaved = ((VFuncRetPtrV)VSLOT(pPath, 0x1C))(pPath);
    ((VFuncVoidV)VSLOT(pThis, 0x60))(pThis);
    int nRet = ((VFuncIntArgInt)VSLOT(pThis, 0x64))(pThis, nArg, 1);
    pPath = *(void**)(*(char**)(pThis + 0x68) + 0x1AC);
    ((VFuncVoidArgPtr)VSLOT(pPath, 0x18))(pPath, pSaved);
    return nRet;
}

// retail 823BEDD0 - PROVISIONAL name: erases the first nCount ints of a fixed vector whose storage starts at nData and end pointer is *pEnd.
__declspec(noinline) void FixedVector_ErasePrefix_823BEDD0(int* pEnd, int nData, int nCount)
{
    int* pDst = (int*)nData;
    int* pSrc = pDst + nCount;
    int nLeft = (int)((int*)*pEnd - pSrc);
    if (nLeft > 0)
        memmove_s(pDst, nLeft * 4, pSrc, nLeft * 4);
    *pEnd = (int)(pDst + nLeft);
}

// retail 82195DD0 - PROVISIONAL name: shrinks the two small pointer lists at +0xF0 and +0x110 back to their inline storage.
void AI_cNavigationAgent_CompactLists_82195DD0(char* pThis)
{
    int* pList = (int*)(pThis + 0xF0);
    int nData = (int)(pList + 4);
    FixedVector_ErasePrefix_823BEDD0(pList, nData, (*pList - nData) >> 2);
    pList = (int*)(pThis + 0x110);
    nData = (int)(pList + 4);
    FixedVector_ErasePrefix_823BEDD0(pList, nData, (*pList - nData) >> 2);
}

extern void AI_cMoveAgent_Reset_82190820(char* pThis);

// retail 82196188 - PROVISIONAL name (cNavigationAgent family, vtable slot 49): publishes the data block's +0x134 to the
// brain, runs vslot 18 and, unless bKeepLists, shrinks the two pointer lists.
void AI_cNavigationAgent_Restart_82196188(char* pThis, bool bKeepLists)
{
    int nValue = *(int*)(*(char**)(pThis + 0x68) + 0x134);
    *(int*)(*(char**)(*(char**)(pThis + 0x58) + 0xC0) + 0xAA0) = nValue;
    pThis[0x9A] = 1;
    typedef void (*tSelf)(void*);
    (*(tSelf**)pThis)[0x48 / 4](pThis);
    if (!bKeepLists)
    {
        int* pList = (int*)(pThis + 0xF0);
        int nData = (int)(pList + 4);
        FixedVector_ErasePrefix_823BEDD0(pList, nData, (*pList - nData) >> 2);
        pList = (int*)(pThis + 0x110);
        nData = (int)(pList + 4);
        FixedVector_ErasePrefix_823BEDD0(pList, nData, (*pList - nData) >> 2);
    }
}

// retail 82196228 - PROVISIONAL name: empty range query
int AI_cNavigationAgent_GetNothing_82196228(char* pThis, int* pOutA, int* pOutB)
{
    *pOutA = 0;
    *pOutB = 0;
    return 0;
}

// retail 82196240 - PROVISIONAL name: whether the node is acceptable: with a restricting sphere (+0x140, radius +0x150)
// it must lie inside it, otherwise it must not be in the pointer list at +0xF0.
bool AI_cNavigationAgent_AcceptsNode_82196240(char* pThis, char* pNode)
{
    if (pThis[0x154])
    {
        __declspec(align(16)) float vPos[4];
        vPos[0] = *(float*)(pNode + 4);
        vPos[1] = *(float*)(pNode + 8);
        vPos[2] = *(float*)(pNode + 0xC);
        float fRadius = *(float*)(pThis + 0x150);
        XMVECTOR vDelta = __vsubfp(__lvx(vPos, 0), *(XMVECTOR*)(pThis + 0x140));
        __declspec(align(16)) XMVECTOR vDist = __vmsum3fp(vDelta, vDelta);
        return !(vDist.x > fRadius * fRadius);
    }
    char** pEnd = *(char***)(pThis + 0xF0);
    char** pIt = (char**)(pThis + 0x100);
    while (pIt != pEnd && *pIt != pNode)
        ++pIt;
    return pEnd == pIt;
}

// retail 82195D18 - PROVISIONAL name: cNavigationAgent reset
void sub_82195D18(void* pThis)
{
    char* p = (char*)pThis;
    AI_cMoveAgent_Reset_82190820(p);
    p[0x9A] = 1;
    typedef void (*tSelf)(void*);
    (*(tSelf**)p)[0x64 / 4](p);
    if (*(int*)(p + 0x130) != 0)
    {
        typedef void (*tStop)(void*, int);
        void* pSub = *(void**)(p + 0x134);
        (*(tStop**)pSub)[0xC / 4](pSub, 1);
        pSub = *(void**)(p + 0x138);
        (*(tStop**)pSub)[0xC / 4](pSub, 1);
        *(int*)(p + 0x130) = 0;
    }
    char* q = *(char**)(p + 0x68);
    *(int*)(q + 0x78) = 0;
    *(float*)(q + 0x94) = 0.0f;
}

// retail 82196700 - PROVISIONAL name: reset of a cNavigationAgent subclass; sets bits 3..4 of the flag byte at +0x18D0 on the character containing the brain's +0x124 sub-object, clears brain+0xA80.
void AI_cNavigationAgentSub_Reset_82196700(char* pThis)
{
    sub_82195D18(pThis);
    char* pBrain = *(char**)(*(char**)(pThis + 0x58) + 0xC0);
    char* pSub = *(char**)(pBrain + 0x124);
    char* pChar = (pSub != 0) ? pSub - 0x20 : 0;
    pChar[0x18D0] = (pChar[0x18D0] & 0xE7) | 8;
    pBrain[0xA80] = 0;
}

extern short sub_821FBA20(int a, int b, const char* pName); // retail 821FBA20 (cAIInterestingObjectManager type lookup)
extern char* g_pUnknown82DE2368;                     // cAiManager instance
extern void sub_82190688(void* pThis);               // retail 82190688 (cMoveAgent common init)
extern unsigned int g_nKey_8306BC3C;                 // key passed to the interest object's vslot 1 test
extern unsigned int g_nRandSeed_8306BC44;            // LCG seed (x*0x41C64E6D+0x3039, result = (x>>16)&0x7FFF)
extern unsigned int g_nRandAux_8306BC48;

// retail 82192520 - PROVISIONAL name: cNavigationAgent base init. Runs the cMoveAgent init, then, if the owning
// character's interest object (character+0x18A0) passes its vslot-1 test, rolls a random int in [+0x2CC,+0x2D0]
// of its data block into this+0xE8 and a random float in [+0x2C0,+0x2BC range] into this+0xE4.
void sub_82192520(void* pThis)
{
    typedef char (*tTest)(void*, unsigned int);
    char* p = (char*)pThis;
    sub_82190688(pThis);
    int nBrainSub = *(int*)(*(int*)(*(int*)(p + 0x58) + 0xC0) + 0x124);
    int nChar = nBrainSub - 0x20;
    if (nBrainSub == 0)
        nChar = 0;
    char* pObj = *(char**)(nChar + 0x18A0);
    if (pObj == 0)
        return;
    if ((*(tTest**)(pObj + 0x34))[1](pObj + 0x34, g_nKey_8306BC3C) == 0)
        return;
    char* pData = *(char**)(pObj + 0x98);
    unsigned int nMin = *(unsigned int*)(pData + 0x2CC);
    unsigned int nRange = *(unsigned int*)(pData + 0x2D0) - nMin + 1;
    g_nRandSeed_8306BC44 = g_nRandSeed_8306BC44 * 0x41C64E6D + 0x3039;
    unsigned int nRand = (g_nRandSeed_8306BC44 >> 16) & 0x7FFF;
    *(unsigned int*)(p + 0xE8) = (nRange != 0 ? nRand % nRange : 0) + nMin;
    float fMin = *(float*)(pData + 0x2BC);
    g_nRandSeed_8306BC44 = g_nRandSeed_8306BC44 * 0x41C64E6D + 0x3039;
    unsigned int nRand2 = (g_nRandSeed_8306BC44 >> 16) & 0x7FFF;
    g_nRandAux_8306BC48 = 0;
    *(float*)(p + 0xE4) = (float)nRand2 * (*(float*)(pData + 0x2C0) - fMin) * 3.051851e-05f + fMin;
}

// retail 82195C28: cNavigationAgent init.
void sub_82195C28(void* pThis)
{
    typedef void* (*tGet)(void*);
    typedef void (*tSet)(void*, void*);
    typedef void (*tVirtual)(void*);
    char* p = (char*)pThis;
    sub_82192520(pThis);
    p[0x9A] = 1;
    p[0x155] = 0;
    int* pList = (int*)(p + 0xF0);
    FixedVector_ErasePrefix_823BEDD0(pList, (int)(p + 0x100), (*pList - (int)(p + 0x100)) >> 2);
    pList = (int*)(p + 0x110);
    FixedVector_ErasePrefix_823BEDD0(pList, (int)(p + 0x120), (*pList - (int)(p + 0x120)) >> 2);
    void* pAgent = *(void**)(p + 0x58);
    void* pTarget = (*(tGet**)pAgent)[0x34 / 4](pAgent);
    *(void**)(p + 0x130) = pTarget;
    if (pTarget)
    {
        void* pA = *(void**)(p + 0x134);
        (*(tSet**)pA)[0x8 / 4](pA, pTarget);
        void* pB = *(void**)(p + 0x138);
        (*(tSet**)pB)[0x8 / 4](pB, *(void**)(p + 0x130));
        if (*(int*)(*(char**)(p + 0x130) + 0x14) == 4)
            (*(tVirtual**)pThis)[0x60 / 4](pThis);
    }
}

// retail 8218E518 - PROVISIONAL name: flee-type navigation agent init (base init, abort via slot 0x44 when no target (+0x130) of kind 4, bumps a counter byte on the object at +0x1A4, resolves the FleeingCharacter interesting-object type into +0x160).
void AI_cNavigationAgentFlee_Init_8218E518(char* pThis)
{
    sub_82195C28(pThis);
    char* pTarget = *(char**)(pThis + 0x130);
    if (pTarget == 0 || *(int*)(pTarget + 0x14) != 4)
    {
        ((void (*)(void*, int))VSLOT(pThis, 0x44))(pThis, 0);
    }
    char* pObj = *(char**)(pThis + 0x1A4);
    pObj[0xAA] = pObj[0xAA] + 1;
    if (*(short*)(pThis + 0x160) == 0)
    {
        *(short*)(pThis + 0x160) = sub_821FBA20(*(int*)(g_pUnknown82DE2368 + 0x160), *(int*)(*(char**)(pThis + 0x58) + 0xC0), "Config\\InterestingObjects\\Types\\FleeingCharacter");
    }
}

// retail 8218E448 (no .pdata): RetName virtual of cNavigationAgent (PROVISIONAL free-function form; agent base unmodelled)
const char* cNavigationAgent_RetName_8218E448(void* pThis)
{
    return "NavigationAgent";
}

// retail 82140D68: vtable 8207E584 slot 4 - true when the pointer at +4 is set (PROVISIONAL name)
bool cNavigationAgent_Slot4_82140D68(char* pThis)
{
    return *(int*)(pThis + 4) != 0;
}

// retail 821750A0: vtable 8207E584 slot 1 - calls the function pointer at +8 with the argument at +0xC (PROVISIONAL name)
void cNavigationAgent_Slot1_821750A0(char* pThis)
{
    typedef void (*tFn)(void*);
    tFn pFn = *(tFn*)(pThis + 8);
    pFn(*(void**)(pThis + 0xC));
}

extern void cNavigationManager_RemoveEntry_821EA858(char* pThis, void* pEntry); // retail 821EA858
extern void sub_821EB298(void* pVector, void* ppEntry); // retail 821EB298 (pointer vector push_back)

// retail 8219FEA0: sibling table 8207E574 slot 2 (next to 8207E584) - stores pOther at +4 and pushes this onto the pointer
// vector at pOther+0x40 (PROVISIONAL name)
void cNavigationAgent_Slot2_8219FEA0(char* pThis, char* pOther)
{
    char* pSelf = pThis;
    *(char**)(pThis + 4) = pOther;
    sub_821EB298(pOther + 0x40, &pSelf);
}

// retail 8219FED8: sibling table 8207E574 slot 3 - leaves the navigation manager (+4) when asked and clears it (PROVISIONAL name)
void cNavigationAgent_Slot3_8219FED8(char* pThis, bool bRemove)
{
    if (bRemove)
        cNavigationManager_RemoveEntry_821EA858(*(char**)(pThis + 4), pThis);
    *(char**)(pThis + 4) = 0;
}

// retail 8219FF20: vtable 8207E584 slot 2 - stores pOther at +4 and pushes this onto the pointer vector at pOther+0x50 (PROVISIONAL name)
void cNavigationAgent_Slot2_8219FF20(char* pThis, char* pOther)
{
    char* pSelf = pThis;
    *(char**)(pThis + 4) = pOther;
    sub_821EB298(pOther + 0x50, &pSelf);
}

// retail 82196878 - PROVISIONAL name: pushes a value onto the fixed 10-entry recent list whose end pointer is at +0x1A0 (storage +0x1B0), dropping the oldest when full.
void AI_cNavigationAgent_PushRecent_82196878(char* pThis, int* pVal)
{
    int* pEnd = (int*)(pThis + 0x1A0);
    unsigned int nCount = (unsigned int)((*pEnd - (int)pEnd - 0x10) >> 2);
    if (nCount >= 10)
    {
        if ((int)(pThis + 0x1B0) == *pEnd)
            *pEnd -= 4;
        else
            FixedVector_ErasePrefix_823BEDD0(pEnd, (int)(pThis + 0x1B0), 1);
    }
    if (*pEnd != 0)
        *(int*)*pEnd = *pVal;
    *pEnd += 4;
}

// retail 821967B0 - PROVISIONAL name: when the key *pArg is not in the recent list and (fewer than 2 path points, or the new point continues the last path segment with positive dot product) tail-calls virtual slot 0x54; otherwise returns 0.
int AI_cNavigationAgent_TryContinue_821967B0(char* pThis, float* pArg)
{
    int* pEnd = *(int**)(pThis + 0x1A0);
    int* p = (int*)(pThis + 0x1B0);
    int nKey = *(int*)pArg;
    if (p != pEnd)
    {
        do
        {
            if (*p == nKey)
                break;
            p++;
        } while (p != pEnd);
        if (p != pEnd)
            return 0;
    }
    unsigned int n = (unsigned int)((*(int*)(pThis + 0xF0) - (int)(pThis + 0xF0) - 0x10) >> 2);
    if (n >= 2)
    {
        float* pLast = *(float**)(pThis + (n + 0x3F) * 4);
        float* pPrev = *(float**)(pThis + (n + 0x3E) * 4);
        float fDx = pArg[1] - pLast[1];
        float fDy = pArg[3] - pLast[3];
        float fDot = fDy * (pLast[3] - pPrev[3]) + fDx * (pLast[1] - pPrev[1]);
        if (!(fDot > g_f82BAB360))
            return 0;
    }
    return ((int (*)(char*, float*))(*(void***)pThis)[0x54 / 4])(pThis, pArg);
}

// retail 82196090 - PROVISIONAL name: tops the candidate list (+0xF0, paired list +0x110) up to
// three entries from virtual 0x6C; leaves the state (virtual 0x44) when it stays empty.
void AI_cNavigationAgent_FillCandidates_82196090(char* pThis)
{
    typedef char (*tNext)(char*, int*, int*);
    int** ppEnd = (int**)(pThis + 0xF0);
    while ((unsigned int)((*(char**)ppEnd - (char*)ppEnd - 0x10) >> 2) < 3)
    {
        int nNode = 0;
        int nExtra = 0;
        if ((*(tNext**)pThis)[0x6C / 4](pThis, &nNode, &nExtra) == 0)
            break;
        if (*ppEnd != 0)
            **ppEnd = nNode;
        ++*ppEnd;
        if (*(int**)(pThis + 0x110) != 0)
            **(int**)(pThis + 0x110) = nExtra;
        ++*(int**)(pThis + 0x110);
        *(unsigned char*)(pThis + 0x155) = 1;
    }
    if (((*(char**)ppEnd - (char*)ppEnd - 0x10) >> 2) == 0)
        (*(void (***)(char*, int))pThis)[0x44 / 4](pThis, 0);
}

extern unsigned int sub_82186A98(void* pSet); // retail 82186A98 (count)
extern int* sub_82186C88(void* pSet, unsigned int nIndex); // retail 82186C88
extern unsigned int g_nFirstCandidate_82BAB350[2];

// retail 821963D8 - PROVISIONAL name: collects up to ten entries of pSet (from the first
// candidate index on) passing virtual 0x70 and pFilter, then returns one of them at random.
int AI_cNavigationAgent_PickRandom_821963D8(char* pThis, void* pSet, int* ppNode, int* ppEntry, char (*pFilter)(char*, char*))
{
    typedef char (*tAccept)(char*, int*);
    int* aEntries[10];
    char* aNodes[10];
    unsigned int nFound = 0;
    for (unsigned int i = g_nFirstCandidate_82BAB350[0]; i < sub_82186A98(pSet); ++i)
    {
        if (nFound >= 10)
            break;
        int* pEntry = sub_82186C88(pSet, i);
        char* pData = (char*)pEntry[1];
        char* pNode = *(char**)(pData + 0x18) + (*(int**)(pData + 0x3C))[pEntry[0]] * 20;
        if ((*(tAccept**)pThis)[0x70 / 4](pThis, pEntry) && pFilter(pThis, pNode))
        {
            aNodes[nFound] = pNode;
            aEntries[nFound] = pEntry;
            ++nFound;
        }
    }
    if (nFound != 0)
    {
        char* pMgr = g_pUnknown82DE2368;
        unsigned int nFirst = g_nFirstCandidate_82BAB350[0];
        unsigned int nRange = nFound - g_nFirstCandidate_82BAB350[1] - nFirst + 1;
        unsigned int nSeed = *(unsigned int*)(pMgr + 0x23C);
        *(int*)(pMgr + 0x240) = 0;
        nSeed = nSeed * 0x41C64E6D + 0x3039;
        *(unsigned int*)(pMgr + 0x23C) = nSeed;
        unsigned int nPick = ((nSeed >> 16) & 0x7FFF) % nRange + nFirst;
        *ppNode = (int)aNodes[nPick];
        *ppEntry = (int)aEntries[nPick];
        return 1;
    }
    return 0;
}
