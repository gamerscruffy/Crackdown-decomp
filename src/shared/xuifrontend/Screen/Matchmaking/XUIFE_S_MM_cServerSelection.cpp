// z:\rtw\depts\prog\libraries\shared\xuifrontend\Screen/Matchmaking/XUIFE_S_MM_cServerSelection.cpp (raw-offset pass; class not modelled)
#include "fundamental/Memory.h"

extern char Glob_820E681C[]; // vtables (retail addresses)
extern void sub_82695300(void* pThis);
extern char Glob_820E5874[];
extern char Glob_820E6040[];
extern char Glob_820E6234[];
extern int g_n82DE44A8;      // retail 82DE44A8, instance counter
extern char* sub_82460250();
extern void XUIFE_G_cServer_ReleaseListener_82619560(char* pThis); // XUIFE_G_cServer.cpp
extern void sub_8265DC68(void* pThis);
extern char* XUIFE_SingletonInstance_82693448();
extern void sub_8260F658(void* pOut, void* pSrc);
extern void sub_8260B8D8(void* pThis, void* pArg);
extern void* sub_8269C3D8(void* pMem, void* pArgs, int a);
extern void sub_8268D670(void* pThis, void* pObj);
extern void sub_82695578(void* pSet, void* pThis, void* pFn);
extern void XUIFE_S_MM_cServerSelection_Callback_826678A0();

extern char Glob_820E586C[];
extern char Glob_820E69C4[];
extern char Glob_820E61E8[];
extern char Glob_820E691C[];
extern char Glob_820E5860[];
extern char Glob_820E5864[];
extern void sub_82627528(void* pThis, int a, void* pParam, int nZero); // base constructor
extern void sub_8261AF98(void* pThis, int nArg);

// retail 82667238: PROVISIONAL name; constructor (virtual base at +4, sub-objects at +0x88/+0x90), copies the current
// selection into a 0x198-byte screen request (same body as 826676C0)
void* XUIFE_S_MM_cServerSelection_Ctor_82667238(char* pThis, int a, char* pParam)
{
    char* pSub88 = pThis + 0x88;
    char* pSlot = pThis + 0x90;
    *(void**)(pThis + 4) = Glob_820E586C;
    *(void**)(pThis + 0x8C) = Glob_820E69C4;
    *(void**)(pThis + 0x98) = Glob_820E61E8;
    *(int*)(pThis + 0x9C) = 0;
    ++g_n82DE44A8;
    sub_82627528(pThis, a, pParam, 0);
    sub_8261AF98(pSub88, 0);
    *(void**)pThis = Glob_820E691C;
    *(void**)pSub88 = Glob_820E5860;
    *(void**)(pThis + *(int*)(*(int*)(pThis + 4) + 4) + 4) = Glob_820E5864;
    *(void**)pSlot = Glob_820E6040;
    *(int*)(pSlot + 4) = 0;
    XUIFE_G_cServer_ReleaseListener_82619560(sub_82460250());
    char aDest[0x108];
    sub_8265DC68(aDest);
    *(void**)aDest = Glob_820E6234;
    char* pSel = XUIFE_SingletonInstance_82693448();
    char aSrc[0x108];
    sub_8260F658(aSrc, pSel != 0 ? pSel + 8 : 0);
    *(void**)aSrc = Glob_820E6234;
    sub_8260B8D8(aDest, aSrc);
    char* pObj = 0;
    char* pMem = new ((eMemType)52, "z:\\rtw\\depts\\prog\\libraries\\shared\\xuifrontend\\Screen/Matchmaking/XUIFE_S_MM_cServerSelection.cpp", 0x2BA) char[0x198];
    if (pMem != 0)
        pObj = (char*)sub_8269C3D8(pMem, aDest, 1);
    sub_8268D670(pSlot, pObj);
    return pThis;
}

// retail 826676C0: PROVISIONAL name; constructor, copies the current selection into a 0x198-byte screen request
void* XUIFE_S_MM_cServerSelection_Ctor_826676C0(char* pThis)
{
    char* pSlot = pThis + 8;
    *(void**)pThis = Glob_820E5874;
    *(int*)(pThis + 4) = 0;
    *(void**)pSlot = Glob_820E6040;
    *(int*)(pSlot + 4) = 0;
    ++g_n82DE44A8;
    XUIFE_G_cServer_ReleaseListener_82619560(sub_82460250());
    char aDest[0x108];
    sub_8265DC68(aDest);
    *(void**)aDest = Glob_820E6234;
    char* pSel = XUIFE_SingletonInstance_82693448();
    char aSrc[0x108];
    sub_8260F658(aSrc, pSel != 0 ? pSel + 8 : 0);
    *(void**)aSrc = Glob_820E6234;
    sub_8260B8D8(aDest, aSrc);
    char* pObj = 0;
    char* pMem = new ((eMemType)52, "z:\\rtw\\depts\\prog\\libraries\\shared\\xuifrontend\\Screen/Matchmaking/XUIFE_S_MM_cServerSelection.cpp", 0x2F0) char[0x198];
    if (pMem != 0)
        pObj = (char*)sub_8269C3D8(pMem, aDest, 1);
    sub_8268D670(pSlot, pObj);
    sub_82695578(*(char**)(pThis + 0xC) + 0x138, pThis, (void*)XUIFE_S_MM_cServerSelection_Callback_826678A0);
    return pThis;
}
