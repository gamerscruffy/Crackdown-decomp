// z:\rtw\depts\prog\libraries\shared\ai\Brain/cCharacterBrain.cpp (raw-offset pass)
#include "fundamental/Memory.h"
#include "ai/cAiTimeEstimate.h"

extern char Glob_8207BDD0[]; // vtables (retail addresses)
extern char Glob_8207BE10[];
extern char Glob_8207CB08[];
extern char Glob_8207B4D0[];
extern void* sub_82A1B948(void* pThis, void* pOwner, void* pDesc); // retail 82A1B948 (3 args; Graph.cpp)
extern void sub_8231BB08(void* pThis);
void sub_8215FE40(char* pThis); // retail 8215FE40, defined below

// retail 8215D900: PROVISIONAL name; constructor (two bases at +0 and +0x20, a 0x18-byte callback object at +0x80)
int* cCharacterBrain_Ctor_8215D900(int* pThis, void* pOwner, void* pDesc)
{
    sub_82A1B948(pThis, pOwner, pDesc);
    sub_8231BB08(pThis + 8);
    pThis[0] = (int)Glob_8207BDD0;
    pThis[8] = (int)Glob_8207BE10;
    pThis[0x1E] = 0;
    *(char*)(pThis + 0x1F) = 0;
    *((char*)pThis + 0x7D) = 0;
    *((char*)pThis + 0x7E) = 0;
    *((char*)pThis + 0x7F) = 0;
    pThis[0x21] = 0;
    pThis[0x20] = 0;
    pThis[0x23] = 0;
    pThis[0x22] = (int)Glob_8207CB08;
    for (int n = 0x24; n <= 0x55; ++n)
        pThis[n] = 0;
    int* pCb = (int*)new ((eMemType)38, "z:\\rtw\\depts\\prog\\libraries\\shared\\ai\\Brain/cCharacterBrain.cpp", 0xB9) char[0x18];
    if (pCb != 0)
    {
        pCb[4] = (int)pThis;
        pCb[0] = (int)Glob_8207B4D0;
        pCb[2] = (int)sub_8215FE40;
        pCb[3] = 0;
    }
    pThis[0x20] = (int)pCb;
    return pThis;
}

// retail 8215FE40 (PROVISIONAL name): callback installed by the constructor (cCharacterBrain, +0x78/+0x80 sub-objects).
void sub_8215FE40(char* pThis)
{
    void** pA = *reinterpret_cast<void***>(pThis + 0x78);
    (*reinterpret_cast<void(**)(void*, int)>(reinterpret_cast<char*>(*pA) + 0x58))(pA, 0);
    void** pB = *reinterpret_cast<void***>(pThis + 0x80);
    (*reinterpret_cast<void(**)(void*, int)>(reinterpret_cast<char*>(*pB) + 0xC))(pB, 1);
    *reinterpret_cast<int*>(pThis + 0x84) = 0;
}

// retail 8215F228 (PROVISIONAL name): releases the object at +0x90 and clears the four flag bytes at +0x7C.
void sub_8215F228(char* pThis)
{
    void** pObj = *reinterpret_cast<void***>(pThis + 0x90);
    if (pObj != 0)
    {
        (*reinterpret_cast<void(**)(void*)>(reinterpret_cast<char*>(*pObj) + 0x24))(pObj);
        *reinterpret_cast<int*>(pThis + 0x90) = 0;
    }
    pThis[0x7E] = 0;
    pThis[0x7D] = 0;
    pThis[0x7C] = 0;
    pThis[0x7F] = 0;
}

extern void* sub_82185520(unsigned int nSize); // retail 82185520, declared only (allocator)
extern void* sub_82160028(void* pMem, int nA, int nB); // retail 82160028, declared only (constructor)

// retail 8215FFD0 (PROVISIONAL name): allocates a 400-byte object and constructs it, or returns null.
void* sub_8215FFD0(int nA, int nB)
{
    void* pMem = sub_82185520(400);
    if (pMem == 0)
    {
        return 0;
    }
    return sub_82160028(pMem, nA, nB);
}

typedef void* (*PfnGetVec)(void* pOut, void* pSelf);
typedef void (*PfnApplyVec)(void* pThis, void* pVec);

// retail 8215FB40 (PROVISIONAL name): fetches the vector from the object at +0xC0 (its +0x20 sub-object, slot 0xC) and passes it to virtual 0x30.
void sub_8215FB40(char* pThis)
{
    PfnApplyVec pfn = reinterpret_cast<PfnApplyVec*>(*reinterpret_cast<char**>(pThis))[0x30 / 4];
    char* pSub = *reinterpret_cast<char**>(pThis + 0xC0) + 0x20;
    char aBuf[16];
    void* pVec = reinterpret_cast<PfnGetVec*>(*reinterpret_cast<char**>(pSub))[0xC / 4](aBuf, pSub);
    pfn(pThis, pVec);
}

// retail 8215FC48 (PROVISIONAL name): as 8215FB40 but through virtual 0x38.
void sub_8215FC48(char* pThis)
{
    PfnApplyVec pfn = reinterpret_cast<PfnApplyVec*>(*reinterpret_cast<char**>(pThis))[0x38 / 4];
    char* pSub = *reinterpret_cast<char**>(pThis + 0xC0) + 0x20;
    char aBuf[16];
    void* pVec = reinterpret_cast<PfnGetVec*>(*reinterpret_cast<char**>(pSub))[0xC / 4](aBuf, pSub);
    pfn(pThis, pVec);
}

extern char* g_pAIManager_82DE2368;
extern char* sub_821C5268(double dArg, char* pA, int nB, int nC); // retail 821C5268, declared only
extern char* sub_821E92A0(int nA, int nB); // retail 821E92A0, declared only
extern void sub_8215B8B0(double dArg, void* pOut); // retail 8215B8B0, declared only
extern void sub_8215BDF0(double dArg, void* pOut, int nA, int nB, int nC, int nD, int nE); // retail 8215BDF0, declared only

// retail 8215FBA8 (PROVISIONAL name)
char* sub_8215FBA8(char* pThis, int nArg)
{
    char* pMgr = *reinterpret_cast<char**>(g_pAIManager_82DE2368 + 0x158);
    char* pRes = sub_821C5268(*reinterpret_cast<float*>(*reinterpret_cast<char**>(pThis + 0x78) + 0x40), pMgr, nArg, *reinterpret_cast<int*>(pThis + 0x14));
    if (pRes == 0 || (*reinterpret_cast<int*>(pRes + 0x14) != 4 && pRes[0x10] == 0))
    {
        char* pOther = sub_821E92A0(*reinterpret_cast<int*>(pMgr + 0x54), nArg);
        if (pOther == 0)
        {
            return 0;
        }
        pRes = *reinterpret_cast<char**>(pOther + 0x10);
        if (pRes == 0)
        {
            return 0;
        }
    }
    return pRes;
}

// retail 8215FEA0 (PROVISIONAL name)
void sub_8215FEA0(char* pThis, unsigned int nId, int nArg)
{
    unsigned int nCur = 0;
    char* pObj = *reinterpret_cast<char**>(*reinterpret_cast<char**>(g_pAIManager_82DE2368 + 0x158) + 0x50);
    if (pObj != 0)
    {
        nCur = *reinterpret_cast<unsigned int*>(pObj + 4);
    }
    float fVal = *reinterpret_cast<float*>(*reinterpret_cast<char**>(pThis + 0x78) + 0x40);
    char aBuf[32];
    if (nId == nCur)
    {
        sub_8215B8B0(fVal, aBuf);
        return;
    }
    sub_8215BDF0(fVal, aBuf, *reinterpret_cast<int*>(pThis + 0x14), nArg, nId, 0, 0);
}

// retail 82160EB8 (PROVISIONAL name): charges AI job 4, then runs virtual 0x10 of the object at +0x78.
void sub_82160EB8(char* pThis)
{
    AddEstimatedAiTime(4);
    void** pObj = *reinterpret_cast<void***>(pThis + 0x78);
    (*reinterpret_cast<void(**)(void*)>(reinterpret_cast<char*>(*pObj) + 0x10))(pObj);
}

extern void sub_82A1AEC8(void* pThis); // retail 82A1AEC8, declared only (base step)

static void CallSlot(char* pThis, int nOffset, int nSlot)
{
    void** pObj = *reinterpret_cast<void***>(pThis + nOffset);
    (*reinterpret_cast<void(**)(void*)>(reinterpret_cast<char*>(*pObj) + nSlot))(pObj);
}

// retail 8215F198 (PROVISIONAL name): base step, then one virtual call on each of four sub-objects, then clears the flag bytes.
void sub_8215F198(char* pThis)
{
    sub_82A1AEC8(pThis);
    CallSlot(pThis, 0xEC, 0x40);
    CallSlot(pThis, 0x14C, 0x54);
    CallSlot(pThis, 0x170, 0x40);
    CallSlot(pThis, 0x180, 0x54);
    pThis[0x7E] = 0;
    pThis[0x7D] = 0;
    pThis[0x7C] = 0;
    pThis[0x7F] = 0;
}
