// z:\rtw\depts\prog\libraries\shared\xuifrontend\Screen/WarChest/XUIFE_S_WC_cPlayer.cpp (raw-offset pass; file tail of the path is a guess)
#include "fundamental/Memory.h"

extern char Glob_820E606C[]; // vtables (retail addresses)
extern char Glob_820E681C[];
extern char Glob_820E68C0[];
extern int g_n82DE44A8;      // instance counter
extern void sub_82690E78(void* pThis, void* pArg);
extern void* sub_82654FA0(void* pMem, void* pA, void* pB, int c);
extern void sub_82695370(void* pThis);

extern char Glob_820E6054[];
extern char Glob_820E61E8[];
extern char Glob_820E604C[];
extern void* XUIFE_SingletonInstance_8268CC10();
extern void sub_826804D0(void* pThis, void* pRef);
extern void sub_82695300(void* pThis);

// retail 82654620: PROVISIONAL name; constructor (virtual base at +0x10) that hands a 0xC-byte wrapper of the
// singleton to the base through a temporary ref
void* XUIFE_S_WC_cPlayer_Ctor_82654620(char* pThis)
{
    char* pObj = 0;
    *(void**)(pThis + 0x10) = Glob_820E6054;
    *(void**)(pThis + 0x14) = Glob_820E61E8;
    *(int*)(pThis + 0x18) = 0;
    *(int*)(pThis + 4) = 0;
    *(int*)(pThis + 8) = 0;
    *(int*)(pThis + 0xC) = 0;
    ++g_n82DE44A8;
    *(void**)(pThis + *(int*)(*(int*)(pThis + 0x10) + 4) + 0x10) = Glob_820E604C;
    char* pMem = new ((eMemType)52, "z:\\rtw\\depts\\prog\\libraries\\shared\\xuifrontend\\Screen/WarChest/XUIFE_S_WC_cPlayer.cpp", 0x21) char[0xC];
    if (pMem != 0)
    {
        void* pSingleton = XUIFE_SingletonInstance_8268CC10();
        *(int*)(pMem + 4) = 0;
        *(void**)(pMem + 8) = pSingleton;
        *(void**)pMem = Glob_820E61E8;
        ++g_n82DE44A8;
        pObj = pMem;
    }
    struct { void* m_pVtbl; char* m_pObj; } ref;
    ref.m_pObj = pObj;
    ref.m_pVtbl = Glob_820E681C;
    if (pObj != 0)
        ++*(int*)(pObj + 4);
    sub_826804D0(pThis, &ref);
    ref.m_pVtbl = Glob_820E681C;
    sub_82695300(&ref);
    return pThis;
}

extern void* XUIFE_S_WC_cPlayer_Ctor_82654920(char* pThis, void* pArgA, void* pArgB);
extern char* XUIFE_SingletonInstance_82691EE0();
extern void sub_82682EF0(void* pList, void* pPos, void* ppValue); // std::list<T*>::_Insert

// retail 826547B0: PROVISIONAL name; constructor (virtual base at +0x10) that creates one 0x18-byte player entry per 8-byte
// element of the list at pList+4 and adds each to the container through 826804D0; entries whose count drops to 0 are
// returned to the singleton's free list
void* XUIFE_S_WC_cPlayer_CtorFromList_826547B0(char* pThis, void* pArg, char* pList)
{
    *(void**)(pThis + 0x10) = Glob_820E6054;
    *(void**)(pThis + 0x14) = Glob_820E61E8;
    *(int*)(pThis + 0x18) = 0;
    *(int*)(pThis + 4) = 0;
    *(int*)(pThis + 8) = 0;
    *(int*)(pThis + 0xC) = 0;
    ++g_n82DE44A8;
    *(void**)(pThis + *(int*)(*(int*)(pThis + 0x10) + 4) + 0x10) = Glob_820E604C;
    char* pElem = *(char**)(*(char**)(pList + 4) + 4);
    if (*(char**)(*(char**)(pList + 4) + 8) != pElem)
    {
        do
        {
            struct { void* m_pVtbl; char* m_pObj; } ref;
            ref.m_pVtbl = Glob_820E681C;
            char* pObj = 0;
            char* pMem = new ((eMemType)52, "z:\\rtw\\depts\\prog\\libraries\\shared\\xuifrontend\\Screen/WarChest/XUIFE_S_WC_cPlayer.cpp", 0x27) char[0x18];
            if (pMem != 0)
                pObj = (char*)XUIFE_S_WC_cPlayer_Ctor_82654920(pMem, pArg, pElem);
            ref.m_pObj = pObj;
            if (pObj != 0)
                ++*(int*)(pObj + 4);
            sub_826804D0(pThis, &ref);
            if (pObj != 0 && --*(int*)(pObj + 4) == 0)
            {
                char* pSingleton = XUIFE_SingletonInstance_82691EE0();
                sub_82682EF0(pSingleton + 4, *(char**)(pSingleton + 8), &pObj);
                ref.m_pObj = 0;
            }
            pElem += 8;
        } while (*(char**)(*(char**)(pList + 4) + 8) != pElem);
    }
    return pThis;
}

// retail 82654920: PROVISIONAL name; constructor, builds the 0x90-byte child (virtual base at +0x4) and holds a ref
void* XUIFE_S_WC_cPlayer_Ctor_82654920(char* pThis, void* pArgA, void* pArgB)
{
    char* pSub1 = pThis + 8;
    char* pSub2 = pThis + 0x10;
    *(void**)(pThis + 0) = Glob_820E606C;
    *(int*)(pThis + 4) = 0;
    *(int*)(pSub1 + 4) = 0;
    *(void**)(pSub1 + 0) = Glob_820E681C;
    *(int*)(pSub2 + 4) = 0;
    *(void**)(pSub2 + 0) = Glob_820E68C0;
    g_n82DE44A8 = g_n82DE44A8 + 1;
    sub_82690E78(pSub1, pArgB);
    char* pMem = new ((eMemType)52, "z:\\rtw\\depts\\prog\\libraries\\shared\\xuifrontend\\Screen/WarChest/XUIFE_S_WC_cPlayer.cpp", 0x33) char[0x90];
    char* pChild = 0;
    if (pMem != 0)
        pChild = (char*)sub_82654FA0(pMem, pArgA, pArgB, 1);
    sub_82695370(pSub2);
    *(char**)(pSub2 + 4) = pChild;
    if (pChild != 0)
    {
        char* pVBase = pChild + *(int*)(*(int*)pChild + 4);
        *(int*)(pVBase + 4) = *(int*)(pVBase + 4) + 1;
    }
    return pThis;
}

// ---- functional pass: members between the cPlayer constructors and the cSelectAvatar constructor (82654FA0) ----
extern char Glob_820E69C4[];
extern char Glob_820E605C[];
extern char Glob_820E6060[];
extern char Glob_820E6068[];
extern char Glob_820ACE24[];
extern void sub_8261AF98(void* pThis, int nArg);
extern void sub_82695258(void* pThis);
extern char* sub_8254EFC8();                 // SaveGame::cCurrentSave::RetInstance
extern void sub_8254FC30(void* pFile);       // SaveGame::cFile::Close
extern void sub_8254FB48(void* pFile);       // SaveGame::cFile::Open
extern void sub_8245B9B8(void* pRef);        // RefPtr_Release
extern char* XUIFE_SingletonInstance_8268D7D0();
extern char* XUIFE_SingletonInstance_823508F8();
extern void sub_82628918(int nMgr, int nScreen, int a, int b, int c);

// retail 82654A98: PROVISIONAL name; constructor (virtual base at +4) that adopts a ref-counted object from pRef
void* XUIFE_S_WC_cPlayer_Ctor_82654A98(char* pThis, char* pRef)
{
    char* pSub = pThis + 8;
    *(void**)(pThis + 4) = Glob_820E69C4;
    *(void**)(pThis + 0x10) = Glob_820E61E8;
    *(int*)(pThis + 0x14) = 0;
    ++g_n82DE44A8;
    sub_8261AF98(pThis, 0);
    *(void**)pThis = Glob_820E605C;
    *(void**)(pThis + *(int*)(*(int*)(pThis + 4) + 4) + 4) = Glob_820E6060;
    *(void**)pSub = Glob_820E6068;
    *(int*)(pSub + 4) = 0;
    sub_82695258(pSub);
    char* pObj = *(char**)(pRef + 4);
    if (pObj == 0)
    {
        *(int*)(pSub + 4) = 0;
        return pThis;
    }
    *(char**)(pSub + 4) = pObj;
    char* pVBase = pObj + *(int*)(*(int*)(pObj + 0x10) + 4);
    *(int*)(pVBase + 0x14) = *(int*)(pVBase + 0x14) + 1;
    return pThis;
}

// retail 82654EF0: PROVISIONAL name; stores the 12-byte iterator at +0x10, closes the current save file, then
// calls slot 0 of the sub-object at +0x1C
void XUIFE_S_WC_cPlayer_SetSelection_82654EF0(char* pThis, int* pIter)
{
    int* pDst = (int*)(pThis + 0x10);
    pDst[0] = pIter[0];
    pDst[1] = pIter[1];
    *(char*)(pThis + 0xD) = 1;
    pDst[2] = pIter[2];
    if (*(int*)(sub_8254EFC8() + 4) != 0)
    {
        struct { void* m_pVtbl; char* m_pObj; } ref;
        char* pFile = *(char**)(sub_8254EFC8() + 4);
        if (pFile != 0)
            ++*(int*)(pFile + 4);
        ref.m_pObj = pFile;
        sub_8254FC30(pFile);
        ref.m_pVtbl = Glob_820ACE24;
        sub_8245B9B8(&ref);
    }
    char* pSub = pThis + 0x1C;
    (*(void (**)(void*))(*(int*)pSub))(pSub);
}

// retail 82654E28: PROVISIONAL name; builds an iterator for entry nIndex of the 0x54-byte entry list (end iterator if
// out of range) and hands it to 82654EF0
void XUIFE_S_WC_cPlayer_Select_82654E28(char* pThis, unsigned nIndex)
{
    struct { int m_nIndex; char m_bValid; char pad[3]; char* m_pEntry; } it;
    char* pList = XUIFE_SingletonInstance_8268D7D0();
    int nCount;
    if (*(char**)(pList + 8) != 0 &&
        nIndex < (unsigned)((*(int*)(XUIFE_SingletonInstance_8268D7D0() + 0xC) - *(int*)(pList + 8)) / 0x54))
    {
        it.m_nIndex = nIndex;
        it.m_pEntry = *(char**)(XUIFE_SingletonInstance_8268D7D0() + 8) + nIndex * 0x54;
        it.m_bValid = 1;
    }
    else
    {
        pList = XUIFE_SingletonInstance_8268D7D0();
        if (*(char**)(pList + 8) == 0)
            nCount = 0;
        else
            nCount = (*(int*)(pList + 0xC) - *(int*)(pList + 8)) / 0x54;
        it.m_pEntry = 0;
        it.m_nIndex = nCount;
        it.m_bValid = 0;
    }
    XUIFE_S_WC_cPlayer_SetSelection_82654EF0(pThis, &it.m_nIndex);
}

// retail 82654C48: PROVISIONAL name; if every screen in the list at +0xC reports ready (flag at +0xC of +0x14->+0x7C)
// it opens the current save file, otherwise it raises a message when no save is loaded
void XUIFE_S_WC_cPlayer_OpenSave_82654C48(char* pThis)
{
    char* pList = *(char**)(pThis + 0xC);
    char* pEnd = *(char**)(pList + 8);
    for (char* pIt = *(char**)(pList + 4); pIt != pEnd; pIt += 8)
    {
        if (*(char*)(*(int*)(*(int*)(*(int*)(pIt + 4) + 0x14) + 0x7C) + 0xC) == 0)
            return;
    }
    if (*(int*)(sub_8254EFC8() + 4) == 0)
    {
        sub_82628918((int)XUIFE_SingletonInstance_823508F8(), 0x1F, 0, 0, 0);
        return;
    }
    struct { void* m_pVtbl; char* m_pObj; } ref;
    char* pFile = *(char**)(sub_8254EFC8() + 4);
    if (pFile != 0)
        ++*(int*)(pFile + 4);
    ref.m_pObj = pFile;
    char* pSub = pFile + 8;
    unsigned char bRet = (unsigned char)(*(int (**)(void*))(*(int*)pSub))(pSub);
    ref.m_pVtbl = Glob_820ACE24;
    sub_8245B9B8(&ref);
    if (bRet == 0)
    {
        char* pFile2 = *(char**)(sub_8254EFC8() + 4);
        if (pFile2 != 0)
            ++*(int*)(pFile2 + 4);
        ref.m_pObj = pFile2;
        sub_8254FB48(pFile2);
        ref.m_pVtbl = Glob_820ACE24;
        sub_8245B9B8(&ref);
    }
}
