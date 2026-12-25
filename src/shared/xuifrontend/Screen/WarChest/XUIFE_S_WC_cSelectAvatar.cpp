// z:\rtw\depts\prog\libraries\shared\xuifrontend\Screen/WarChest/XUIFE_S_WC_cSelectAvatar.cpp (raw-offset pass; class not modelled)
#include "fundamental/Memory.h"

extern char Glob_820E61E8[]; // vtables (retail addresses)
extern char Glob_820E681C[];
extern int g_n82DE44A8;      // retail 82DE44A8, instance counter
extern void sub_82695300(void* pThis);
extern void* sub_826119A0(void* pMem, int a);

struct XUIFE_cRefStub
{
    void* m_pVtbl;
    char* m_pObj;
};

// retail 82655A10: PROVISIONAL name; one-shot open: takes a ref on the current selection, or creates a 0xF8-byte one
void XUIFE_S_WC_cSelectAvatar_Open_82655A10(char* pThis)
{
    if (pThis[0x1C] != 0)
        return;
    if (pThis[0xC] != 0)
    {
        XUIFE_cRefStub ref;
        char* p = *(char**)(*(char**)(pThis + 0x10) + 4);
        ref.m_pObj = p;
        if (p != 0)
            ++*(int*)(p + 4);
        *(int*)(pThis + 0x20) = 0;
        ref.m_pVtbl = Glob_820E681C;
        sub_82695300(&ref);
    }
    else
    {
        char* pMem = new ((eMemType)52, "z:\\rtw\\depts\\prog\\libraries\\shared\\xuifrontend\\Screen/WarChest/XUIFE_S_WC_cSelectAvatar.cpp", 0xD6) char[0xF8];
        char* p = 0;
        if (pMem != 0)
            p = (char*)sub_826119A0(pMem, 0);
        XUIFE_cRefStub refNew;
        XUIFE_cRefStub ref;
        refNew.m_pObj = p;
        ref.m_pObj = p;
        if (p != 0)
        {
            ++*(int*)(p + 4);
            ++*(int*)(p + 4);
        }
        *(int*)(pThis + 0x20) = 0;
        ref.m_pVtbl = Glob_820E681C;
        sub_82695300(&ref);
        refNew.m_pVtbl = Glob_820E681C;
        sub_82695300(&refNew);
    }
    pThis[0x1C] = 1;
}

// ---- functional pass: selection handlers (cPlayer sub-object at +0x4C) ----
extern void* sub_8254EF58();                 // SaveGame::cDeviceManager::RetInstance
extern int sub_8268DAB0(void* pMgr);
extern int Linear_8269B820(int hObj, int nShow);
extern void XUIFE_S_WC_cPlayer_Select_82654E28(char* pThis, unsigned nIndex);

// retail 82655F70: PROVISIONAL name; previous avatar; wraps to sub_8268DAB0's value from index 0
int XUIFE_S_WC_cSelectAvatar_SelectPrev_82655F70(char* pThis)
{
    char* pPlayer = *(char**)(pThis + 0x4C);
    int nCur = *(int*)(pPlayer + 0x10);
    int nIdx;
    if (nCur != 0)
        nIdx = nCur - 1;
    else
        nIdx = sub_8268DAB0(sub_8254EF58());
    XUIFE_S_WC_cPlayer_Select_82654E28(pPlayer, nIdx);
    return 0;
}

// retail 82655FD8: PROVISIONAL name; next avatar; wraps to 0
int XUIFE_S_WC_cSelectAvatar_SelectNext_82655FD8(char* pThis)
{
    unsigned nCur = *(unsigned*)(*(char**)(pThis + 0x4C) + 0x10);
    unsigned nMax = (unsigned)sub_8268DAB0(sub_8254EF58());
    unsigned nIdx = nCur + 1;
    if (!(nCur < nMax))
        nIdx = 0;
    XUIFE_S_WC_cPlayer_Select_82654E28(*(char**)(pThis + 0x4C), nIdx);
    return 0;
}

// retail 82656438: PROVISIONAL name; hides the +0x10 element, then caches the selection iterator of the object at
// +0xC (flag at +0x3C, 12 bytes at +0x40) when that object has its valid flag set
int XUIFE_S_WC_cSelectAvatar_CacheSelection_82656438(char* pThis)
{
    Linear_8269B820(*(int*)(*(char**)(pThis + 0x10) + 4), 0);
    char* pObj = *(char**)(pThis + 0xC);
    if (*(unsigned char*)(pObj + 0xD) == 0)
    {
        *(char*)(pThis + 0x3C) = 0;
        return 0;
    }
    int* pSrc = (int*)(pObj + 0x10);
    int* pDst = (int*)(pThis + 0x40);
    pDst[0] = pSrc[0];
    pDst[1] = pSrc[1];
    *(char*)(pThis + 0x3C) = 1;
    pDst[2] = pSrc[2];
    return 0;
}

extern void sub_8261AF98(void* pThis, int nArg);
extern char Glob_820E67FC[];
extern char Glob_820E67F0[];
extern char Glob_820E67F4[];

// retail 82655840: PROVISIONAL name; constructor (virtual base at +4) holding a ref-counted object and a 12-byte value
void* XUIFE_S_WC_cSelectAvatar_Ctor_82655840(char* pThis, char* pRef, int* pValue)
{
    char* pSub = pThis + 0x14;
    *(void**)(pThis + 4) = Glob_820E67FC;
    *(void**)(pThis + 0x24) = Glob_820E61E8;
    *(int*)(pThis + 0x28) = 0;
    ++g_n82DE44A8;
    sub_8261AF98(pThis, 0);
    *(void**)pThis = Glob_820E67F0;
    *(void**)(pThis + *(int*)(*(int*)(pThis + 4) + 4) + 4) = Glob_820E67F4;
    *(int*)(pThis + 0x10) = 0;
    *(void**)pSub = Glob_820E681C;
    *(int*)(pSub + 4) = 0;
    sub_82695300(pSub);
    char* pObj = *(char**)(pRef + 4);
    if (pObj == 0)
    {
        *(int*)(pSub + 4) = 0;
    }
    else
    {
        *(char**)(pSub + 4) = pObj;
        ++*(int*)(pObj + 4);
    }
    int* pDst = (int*)(pThis + 8);
    pDst[0] = pValue[0];
    pDst[1] = pValue[1];
    *(char*)(pThis + 0x1C) = 0;
    *(char*)(pThis + 0x1D) = 0;
    pDst[2] = pValue[2];
    return pThis;
}
