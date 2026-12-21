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
