// z:\rtw\depts\prog\libraries\shared\ai\agents\cMoveToObjectAgent.cpp (part)
#include "fundamental/Vector.h"
#include "fundamental/Memory.h"
#include "ai/cSpatialQuery.h"
extern void AI_cMoveAgent_Reset_82190820(char* pThis);
extern void sub_82190688(void* pThis);       // retail 82190688 (cMoveAgent common init)
extern void* sub_82381650(int nSize, int a, const char* pFile, int nLine); // operator new (file/line)
extern void sub_82321630(const char* pMsg);  // retail 82321630 (GDb::ConsoleOutputA)
extern bool sub_821904D8(void* pA, void* pB);                  // retail 821904D8 (callback passed to the path object's slot 6)
extern void (*g_pfnRelease_82BA2BFC)(void*); // retail 82BA2BFC (function pointer variable)

typedef void (*VFuncVoidPtr)(void* pThis, void* pArg);
#define VSLOT(obj, off) (*(void***)(obj))[(off) / 4]

static const char s_cMoveToObjectAgent_File[] = "z:\\rtw\\depts\\prog\\libraries\\shared\\ai\\agents\\cMoveToObjectAgent.cpp";

extern char* AI_cMoveAgent_Construct_821901D0(char* pThis, int nOwner);
extern int sub_82A15580(void* pGrid, void* pKey);
extern void* Vtbl_8207DDA0[];
extern void* Vtbl_8207B734[];
extern float g_f82071FE0;
extern float Glob_820722DC;
extern float Glob_820722CC;
extern float g_f8207288C;
extern float g_f82BAB360;
extern int g_n82BAB350;
extern char g_82D20B58[];

// retail 82192A88 - PROVISIONAL name: cMoveToObjectAgent constructor (base construct, vtable 8207DDA0, zeroes the path/offset float blocks, looks up the +0xD0 handle in the spatial grid).
char* AI_cMoveToObjectAgent_Construct_82192A88(char* pThis, int nOwner)
{
    AI_cMoveAgent_Construct_821901D0(pThis, nOwner);
    float fZero = Glob_820722DC;
    *reinterpret_cast<void***>(pThis) = Vtbl_8207DDA0;
    *reinterpret_cast<float*>(pThis + 0xD4) = g_f82BAB360;
    *reinterpret_cast<float*>(pThis + 0xD8) = g_f82BAB360;
    for (int off = 0xE0; off <= 0xF4; off += 4)
        *reinterpret_cast<float*>(pThis + off) = fZero;
    for (int off = 0x10C; off <= 0x168; off += 4)
        *reinterpret_cast<float*>(pThis + off) = fZero;
    *reinterpret_cast<void**>(pThis + 0x170) = 0;
    *reinterpret_cast<int*>(pThis + 0x16C) = g_n82BAB350;
    *reinterpret_cast<float*>(pThis + 0x174) = g_f82BAB360;
    *reinterpret_cast<unsigned char*>(pThis + 0x178) = 1;
    for (int off = 0x17C; off <= 0x1A8; off += 4)
        *reinterpret_cast<float*>(pThis + off) = fZero;
    *reinterpret_cast<int*>(pThis + 0x1BC) = 0;
    *reinterpret_cast<int*>(pThis + 0x1C0) = -1;
    float fOne = Glob_820722CC;
    *reinterpret_cast<int*>(pThis + 0x1D0) = 0;
    *reinterpret_cast<void***>(pThis + 0x1C4) = Vtbl_8207B734;
    *reinterpret_cast<float*>(pThis + 0x1D4) = g_f82BAB360;
    float* pM = reinterpret_cast<float*>(pThis + 0x1E0);
    pM[0] = fOne; pM[1] = fZero; pM[2] = fZero; pM[4] = fZero; pM[5] = fOne; pM[6] = fZero;
    pM[8] = fZero; pM[9] = fZero; pM[10] = fOne; pM[12] = fZero; pM[13] = fZero; pM[14] = fZero;
    *reinterpret_cast<unsigned char*>(pThis + 0x220) = 0;
    *reinterpret_cast<unsigned char*>(pThis + 0x222) = 1;
    *reinterpret_cast<unsigned char*>(pThis + 0x223) = 0;
    pM[0] = fOne; pM[1] = fZero; pM[2] = fZero; pM[4] = fZero; pM[5] = fOne; pM[6] = fZero;
    pM[8] = fZero; pM[9] = fZero; pM[10] = fOne; pM[12] = fZero; pM[13] = fZero; pM[14] = fZero;
    *reinterpret_cast<int*>(pThis + 0xD0) = sub_82A15580(g_pSpatialGrid, g_82D20B58);
    char* pGrid = reinterpret_cast<char*>(g_pSpatialGrid);
    *reinterpret_cast<float*>(pThis + 0xD4) = (pGrid ? *reinterpret_cast<float*>(pGrid + 0xC) : fZero) * g_f8207288C;
    *reinterpret_cast<float*>(pThis + 0xD8) = (pGrid ? *reinterpret_cast<float*>(pGrid + 0xC) : fZero) * g_f82071FE0;
    return pThis;
}

// retail 82192C98 - PROVISIONAL name: cMoveToObjectAgent restart (base init, clears path state, allocates 50 zeroed vec3 at +0x170 when +0x222 set).
void AI_cMoveToObjectAgent_Restart_82192C98(char* pThis)
{
    sub_82190688(pThis);
    *(float*)(*(char**)(*(char**)(pThis + 0x58) + 0x14) + 0x120) = 0.0f;
    pThis[0xA8] = 0;
    ((void (*)(void*))VSLOT(pThis, 0x60))(pThis);
    pThis[0x223] = 0;
    if (pThis[0x222] != 0)
    {
        float* p = (float*)sub_82381650(0x258, 0x26, s_cMoveToObjectAgent_File, 0x98);
        if (p != 0)
        {
            for (int i = 0; i < 0x32; i++)
            {
                p[i * 3] = 0.0f;
                p[i * 3 + 1] = 0.0f;
                p[i * 3 + 2] = 0.0f;
            }
        }
        *(float**)(pThis + 0x170) = p;
    }
}

// retail 82192D68 - PROVISIONAL name: cMoveToObjectAgent state reset (resets the base, clears the path state at +0x68, releases the object at +0x170).
void AI_cMoveToObjectAgent_Reset_82192D68(char* pThis)
{
    AI_cMoveAgent_Reset_82190820(pThis);
    int nState = *(int*)(pThis + 0x68);
    *(int*)(nState + 0x94) = 0;
    *(int*)(nState + 0x78) = 0;
    *(unsigned*)(*(int*)(*(int*)(pThis + 0x58) + 0x14) + 0x120) = 0x3DCCCCCDu;
    *(char*)(pThis + 0xA8) = 1;
    void* pPath = *(void**)(*(int*)(pThis + 0x68) + 0x1AC);
    ((VFuncVoidPtr)VSLOT(pPath, 0x18))(pPath, (void*)sub_821904D8);
    if (*(char*)(pThis + 0x222) != 0 && *(int*)(pThis + 0x170) != 0)
    {
        g_pfnRelease_82BA2BFC(*(void**)(pThis + 0x170));
        *(int*)(pThis + 0x170) = 0;
    }
}

extern char* sub_821903C0(char* pThis); // retail 821903C0 (cMoveAgent state-hash accumulate; returns pThis)

// retail 82192E20 - PROVISIONAL name: state-hash accumulate (base accumulate, then adds its fields, the +0x170 vec3 list and the +0x184 vec3 / +0x1AC float lists into the double at +0x38; bumps the count at +0x4A per field).
char* AI_cMoveToObjectAgent_Hash_82192E20(char* pThis)
{
    char* p = sub_821903C0(pThis);
    double* pAcc = reinterpret_cast<double*>(p + 0x38);
    unsigned short* pCnt = reinterpret_cast<unsigned short*>(p + 0x4A);
    *pCnt += 3;
    *pAcc = (double)(unsigned char)p[0x223] + *(float*)(p + 0xD8) + *(float*)(p + 0xD4) + *pAcc;
    *pCnt += 3;
    *pAcc = *(float*)(p + 0xE4) + *(float*)(p + 0xE8) + *(float*)(p + 0xE0) + *pAcc;
    *pCnt += 3;
    *pAcc = *(float*)(p + 0xF0) + *(float*)(p + 0xF4) + *(float*)(p + 0xEC) + *pAcc;
    float* pVec = *reinterpret_cast<float**>(p + 0x170);
    if (pVec)
    {
        for (unsigned int i = 0; i < *reinterpret_cast<unsigned int*>(p + 0x16C); ++i)
        {
            *pCnt += 3;
            *pAcc = (pVec[2] + pVec[1]) + pVec[0] + *pAcc;
            pVec += 3;
        }
    }
    float* pArr = reinterpret_cast<float*>(p + 0x17C);
    float* pExtra = reinterpret_cast<float*>(p + 0x1AC);
    for (int i = 0; i < *reinterpret_cast<int*>(p + 0x1BC); ++i)
    {
        *pCnt += 3;
        *pAcc = (pArr[0] + pArr[2]) + pArr[1] + *pAcc;
        *pCnt += 1;
        *pAcc = *pExtra + *pAcc;
        pArr += 3;
        ++pExtra;
    }
    *pCnt += 1;
    *pAcc = (double)(unsigned char)p[0x221] + *pAcc;
    return p;
}

// retail 821937C8 - PROVISIONAL name: cMoveToObjectAgent failure handler (+0x223 = bVanished; logs "Object vanished!" / "I can't find a way :(" when +0x178 debug flag set, then finishes via slot 0x48).
void AI_cMoveToObjectAgent_OnFail_821937C8(char* pThis, char bVanished)
{
    pThis[0x223] = bVanished;
    const char* pMsg;
    if (bVanished == 0)
    {
        if (pThis[0x178] == 0) goto finish;
        pMsg = "I can't find a way :(";
    }
    else
    {
        int nState = *(int*)(pThis + 0x1D0);
        if (nState != 0 && nState != 0x20)
        {
            pThis[0x9A] = 1;
            return;
        }
        if (pThis[0x178] == 0) goto finish;
        pMsg = "Object vanished!";
    }
    sub_82321630(pMsg);
finish:
    *(int*)(*(char**)(*(char**)(pThis + 0x58) + 0xC0) + 0xAA0) = *(int*)(*(char**)(pThis + 0x68) + 0x134);
    pThis[0x9A] = 1;
    ((void (*)(void*, int))VSLOT(pThis, 0x48))(pThis, 0);
}

extern void sub_82A2B340(void* pPath);
extern void sub_82A2B438(void* pPath, int nCount);
extern void sub_82A2B378(void* pPath);
extern void AI_cMoveAgent_SetPath_821919B0(char* pThis, char* pPath, int nTarget);
extern unsigned char sub_82193898(char* pThis, void* pArg, void* pA, void* pB, int nCount, int nFlag);

// retail 82195630 - PROVISIONAL name: (re)builds the agent's path from pTarget: with flag 0xBB&1 clear it makes a one-point path to the target's position and calls SetPath, otherwise it runs 82193898 on the +0x17C/+0x1AC arrays.
bool AI_cMoveToObjectAgent_BuildPath_82195630(char* pThis, char* pTarget, int nFlag)
{
    *reinterpret_cast<int*>(pThis + 0x1BC) = 0;
    *reinterpret_cast<int*>(pThis + 0x1C0) = -1;
    ((void(*)(void*))(*reinterpret_cast<void***>(pThis))[0x54 / 4])(pThis);
    if (!(*reinterpret_cast<unsigned char*>(pTarget + 0xBB) & 1))
    {
        if (*reinterpret_cast<int*>(pThis + 0x1BC) > 0)
            *reinterpret_cast<int*>(pThis + 0x1C0) = 0;
        else
            *reinterpret_cast<int*>(pThis + 0x1C0) = -1;
        char path[0x30];
        sub_82A2B340(path);
        *reinterpret_cast<int*>(path + 0x8) = 0;
        *reinterpret_cast<float*>(path + 0x24) = Glob_820722DC;
        sub_82A2B438(path, 1);
        *reinterpret_cast<int*>(path + 0x8) = 1;
        char posBuf[0x10];
        float* pPos = ((float*(*)(void*, void*))(*reinterpret_cast<void***>(pTarget + 0x20))[0xC / 4])(posBuf, pTarget + 0x20);
        float* pOut = *reinterpret_cast<float**>(path + 0x14);
        pOut[0] = pPos[0];
        pOut[1] = pPos[1];
        pOut[2] = pPos[2];
        **reinterpret_cast<int**>(path + 0xC) = -1;
        **reinterpret_cast<int**>(path + 0x10) = -1;
        **reinterpret_cast<int**>(path + 0x18) = 0;
        AI_cMoveAgent_SetPath_821919B0(pThis, path, 0);
        sub_82A2B378(path);
        return true;
    }
    void* pRes = ((void*(*)(void*, void*))(*reinterpret_cast<void***>(pThis))[0x58 / 4])(pThis, pTarget);
    return sub_82193898(pThis, pRes, pThis + 0x17C, pThis + 0x1AC, *reinterpret_cast<int*>(pThis + 0x1BC), nFlag) == 1;
}

// retail 821957D8 - PROVISIONAL name: cMoveToObjectAgent set-flag (+0x222); frees the +0x170 buffer when set, allocates 50 zeroed vec3 when cleared.
void AI_cMoveToObjectAgent_SetFlag_821957D8(char* pThis, char bFlag)
{
    pThis[0x222] = bFlag;
    if (bFlag != 0)
    {
        if (*(void**)(pThis + 0x170) != 0)
        {
            g_pfnRelease_82BA2BFC(*(void**)(pThis + 0x170));
            *(void**)(pThis + 0x170) = 0;
        }
        return;
    }
    float* p = (float*)sub_82381650(0x258, 0x26, s_cMoveToObjectAgent_File, 0x49F);
    if (p == 0)
    {
        *(void**)(pThis + 0x170) = 0;
        return;
    }
    for (int i = 0; i < 0x32; i++)
    {
        p[i * 3] = 0.0f;
        p[i * 3 + 1] = 0.0f;
        p[i * 3 + 2] = 0.0f;
    }
    *(float**)(pThis + 0x170) = p;
}

// retail 821928E8 (no .pdata): RetName virtual of cMoveToObjectAgent (PROVISIONAL free-function form; agent base unmodelled)
const char* cMoveToObjectAgent_RetName_821928E8(void* pThis)
{
    return "MoveToObjectAgent";
}

// retail 8219AFC0 (PROVISIONAL name): cMoveToObjectAgent scalar deleting destructor (vtable 8207DDA0 slot 0): resets
// the vtable, unlinks the safe pointer at +0x1C4, runs the cMoveAgent destructor body and frees the block if bit 0 is set.
extern void sub_82190328(void* pThis); // retail 82190328 (cMoveAgent destructor body)
void* cMoveToObjectAgent_DeletingDtor_8219AFC0(char* pThis, unsigned nFlags)
{
    *(void***)pThis = Vtbl_8207DDA0;
    char* pNode = pThis + 0x1C4;
    *(void***)pNode = Vtbl_8207B734;
    if (*(int*)(pNode + 0xC))
    {
        *(int*)(*(char**)(pNode + 8) + 4) = *(int*)(pNode + 4);
        *(int*)(*(char**)(pNode + 4) + 8) = *(int*)(pNode + 8);
    }
    *(int*)pNode = 0x820E5958;
    sub_82190328(pThis);
    if (nFlags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

extern char g_aUnknown8306F480[];                  // retail 8306F480 (vec4)
extern void* g_pClass_cVehicle;           // retail 8309E218

struct MoveToSafeNode_
{
    void* pVtbl;
    MoveToSafeNode_* pPrev;
    MoveToSafeNode_* pNext;
    char* pTarget;
};

// retail 821936D0 - PROVISIONAL name: sets the object to move to (safe pointer at +0x1C4), zeroes the vector at
// +0x70, raises +0x220 and latches the object's bit 0 of +0xBB at +0x221.
void AI_cMoveToObjectAgent_SetObject_821936D0(char* pThis, char* pObject)
{
    __stvx(__lvx(g_aUnknown8306F480, 0), pThis + 0x70, 0);
    MoveToSafeNode_ tmp;
    char* t = pObject != 0 ? pObject + 0x20 : 0;
    tmp.pVtbl = Vtbl_8207B734;
    tmp.pTarget = t;
    if (t != 0)
    {
        MoveToSafeNode_* pList = reinterpret_cast<MoveToSafeNode_*>(t + 4);
        tmp.pNext = pList;
        tmp.pPrev = pList->pPrev;
        pList->pPrev = &tmp;
        tmp.pPrev->pNext = &tmp;
    }
    MoveToSafeNode_* n = reinterpret_cast<MoveToSafeNode_*>(pThis + 0x1C4);
    if (n->pTarget != 0)
    {
        n->pNext->pPrev = n->pPrev;
        n->pPrev->pNext = n->pNext;
    }
    n->pTarget = t;
    if (t != 0)
    {
        MoveToSafeNode_* pList = reinterpret_cast<MoveToSafeNode_*>(t + 4);
        n->pNext = pList;
        n->pPrev = pList->pPrev;
        pList->pPrev = n;
        n->pPrev->pNext = n;
        tmp.pNext->pPrev = tmp.pPrev;
        tmp.pPrev->pNext = tmp.pNext;
    }
    pThis[0x220] = 1;
    pThis[0x221] = pObject[0xBB] & 1;
}

// retail 82192FF8 - PROVISIONAL name: true if the target object holds pArg (vslot 0xFC), or, for a vehicle, any of
// its four occupants does.
bool AI_cMoveToObjectAgent_TargetHolds_82192FF8(char* pThis, void* pArg)
{
    char* pTarget = *(char**)(pThis + 0x1D0);
    char* pObject = pTarget != 0 ? pTarget - 0x20 : 0;
    if ((*(bool (**)(char*, void*))(*(char**)pObject + 0xFC))(pObject, pArg))
        return true;
    char* pIf = pObject + 0x34;
    if ((*(bool (**)(char*, void*))(*(char**)pIf + 4))(pIf, g_pClass_cVehicle))
    {
        char* pSeats = (*(char* (**)(char*))(*(char**)pObject + 0x4D8))(pObject);
        bool bHeld = false;
        for (unsigned char i = 0; i < 4; ++i)
        {
            char* pSeat = *(char**)(pSeats + (i + 0x2B) * 4);
            if (pSeat == 0)
                continue;
            char* pRider = *(char**)(pSeat + 0x38);
            if (pRider == 0 || pRider == (char*)0x20)
                continue;
            pRider -= 0x20;
            if ((*(bool (**)(char*, void*))(*(char**)pRider + 0xFC))(pRider, pArg))
            {
                bHeld = true;
                break;
            }
        }
        if (bHeld)
            return true;
    }
    return false;
}

extern void sub_821A09D0(); // retail 821A09D0 (candidate filter)
extern void sub_821A09F0(); // retail 821A09F0 (candidate filter)
extern int* sub_8215C2C8(void* pThis, void* pPos, float fRadius); // retail 8215C2C8
extern void AI_cNavigationAgent_PushRecent_82196878(char* pThis, int* pVal);

// retail 82196910 - PROVISIONAL name: picks the next node from the last entry of the candidate
// list (+0xF0) with either filter, or from the position query when the list is empty.
int cMoveToObjectAgent_PickNext_82196910(char* pThis, int** ppOut, int* pOutExtra)
{
    typedef char (*tPick)(char*, void*, int**, int*, void (*)());
    int nCount = (*(char**)(pThis + 0xF0) - (pThis + 0xF0) - 0x10) >> 2;
    if (nCount != 0)
    {
        void* pLast = *(*(void***)(pThis + 0xF0) - 1);
        if ((*(tPick**)pThis)[0x68 / 4](pThis, pLast, ppOut, pOutExtra, sub_821A09D0) == 0 &&
            (*(tPick**)pThis)[0x68 / 4](pThis, pLast, ppOut, pOutExtra, sub_821A09F0) == 0)
            return 0;
        AI_cNavigationAgent_PushRecent_82196878(pThis, *ppOut);
        return 1;
    }
    struct sPos { float x, y, z, w; };
    char* pObj = *(char**)(*(char**)(pThis + 0x58) + 0xC0);
    void* pQuery = *(void**)(*(char**)(pThis + 0x130) + 8);
    float fRadius = *(float*)(*(char**)(pThis + 0x68) + 0x40);
    sPos pos;
    typedef sPos* (*tGetPos)(sPos*, void*);
    *ppOut = sub_8215C2C8(pQuery, (*(tGetPos**)pObj)[0xB8 / 4](&pos, pObj), fRadius);
    *pOutExtra = 0;
    if (*ppOut == 0)
        return 0;
    AI_cNavigationAgent_PushRecent_82196878(pThis, *ppOut);
    return 1;
}
