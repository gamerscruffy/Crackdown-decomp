// z:\rtw\depts\prog\libraries\shared\xuifrontend\Screen/CharacterProfile/XUIFE_S_CP_cTabSet.cpp (raw-offset pass; class not modelled)
// owner evidence: constructor 82630780 allocates the three tab objects with this assert path (z:\rtw\...\Screen/CharacterProfile/
// XUIFE_S_CP_cTabSet.cpp, lines 0x31-0x33); strings L"dossier3" and L"header"; sole caller is XUIFE_S_CP_cCharacterProfile ctor 8262EDA0
#include <stddef.h>
#include <xtl.h>
#include <xui.h>
#include <string>
#include "fundamental/Memory.h"

extern char Glob_820E68E4[], Glob_820E6040[];                  // vtables (retail addresses)
extern int g_n82DE44A8;                                        // retail 82DE44A8, instance counter
extern char* g_p82DE3EA8;                                      // retail 82DE3EA8 (unmodeled global object; non-null while loading)
extern void* XUIFE_SingletonInstance_82692260();
extern void* sub_82695410(void* pSingleton, int hChild);
extern void* XUIFE_XUI_cElement_FindChild_82690F68(char* pThis, const std::wstring& rName);
extern void* XUIFE_XUI_cElement_FindTab_82624280(char* pThis, int nTab);
extern const wchar_t* sub_823CC2D0(int nId);
extern int Linear_8269BA98(int hObj, const wchar_t* pText);
extern void* sub_82630C08(void* pThis, void* pTab, void* pParent, int nA, int nB, int nC); // tab object ctor
extern void sub_8267FBE0(void* pVec, void* pRef);              // vector push_back of a ref
extern void sub_82697740(void* pRef);                          // ref destructor
extern void XUIFE_U_cObserverSet_Add_826957E8(char* pSet, void* pOwner); // XUIFE_U_cObserverSet.cpp (handler 82630B78 baked in)

#define TABSET_PATH "z:\\rtw\\depts\\prog\\libraries\\shared\\xuifrontend\\Screen/CharacterProfile/XUIFE_S_CP_cTabSet.cpp"

// pushes a ref-counted tab object (counter lives in its virtual base) onto the tab vector at +0x10
static void PushTab(char* pVec, char* pObj)
{
    struct { void* m_pVtbl; char* m_pObj; } ref;
    ref.m_pObj = pObj;
    ref.m_pVtbl = Glob_820E6040;
    if (pObj != 0)
        ++*(int*)(pObj + *(int*)(*(int*)(pObj + 4) + 4) + 8);
    sub_8267FBE0(pVec, &ref);
    ref.m_pVtbl = Glob_820E6040;
    sub_82697740(&ref);
}

// retail 82630780: PROVISIONAL name; constructor. Finds the "dossier3" tab-set child (+8) and its "header" child (+0xC), sets the
// header text, then builds three 0xD8-byte tab objects (tabs 1..3) into the vector at +0x10 and registers the observer
void* XUIFE_S_CP_cTabSet_Ctor_82630780(char* pThis, char* pParam, char* pOwner)
{
    char* pVec = pThis + 0x10;
    HXUIOBJ hChild = 0;
    *(void**)pThis = Glob_820E68E4;
    *(int*)(pThis + 4) = 0;
    *(int*)(pVec + 4) = 0;
    *(int*)(pVec + 8) = 0;
    *(int*)(pVec + 0xC) = 0;
    ++g_n82DE44A8;
    {
        std::wstring sName(L"dossier3");
        *(void**)(pThis + 8) = XUIFE_XUI_cElement_FindChild_82690F68(pParam, sName);
    }
    {
        std::wstring sName(L"header");
        XuiElementGetChildById(*(HXUIOBJ*)(*(char**)(pThis + 8) + 4), sName.c_str(), &hChild);
        *(void**)(pThis + 0xC) = sub_82695410(XUIFE_SingletonInstance_82692260(), (int)hChild);
    }
    {
        std::wstring sText(sub_823CC2D0(*(int*)(pOwner + 0x20)));
        Linear_8269BA98(*(int*)(*(char**)(pThis + 0xC) + 4), sText.c_str());
    }
    if (g_p82DE3EA8 != 0)
    {
        g_p82DE3EA8[0xB9] = 0;
        g_p82DE3EA8[0xB8] = 0;
    }
    char* pObj;
    char* pMem = new ((eMemType)52, TABSET_PATH, 0x31) char[0xD8];
    pObj = pMem != 0 ? (char*)sub_82630C08(pMem, XUIFE_XUI_cElement_FindTab_82624280(*(char**)(pThis + 8), 1), pOwner, 0, 0, 1) : 0;
    PushTab(pVec, pObj);
    pMem = new ((eMemType)52, TABSET_PATH, 0x32) char[0xD8];
    pObj = pMem != 0 ? (char*)sub_82630C08(pMem, XUIFE_XUI_cElement_FindTab_82624280(*(char**)(pThis + 8), 2), pOwner, 1, 0, 1) : 0;
    PushTab(pVec, pObj);
    pMem = new ((eMemType)52, TABSET_PATH, 0x33) char[0xD8];
    pObj = pMem != 0 ? (char*)sub_82630C08(pMem, XUIFE_XUI_cElement_FindTab_82624280(*(char**)(pThis + 8), 3), pOwner, 0, 1, 1) : 0;
    PushTab(pVec, pObj);
    XUIFE_U_cObserverSet_Add_826957E8(*(char**)(pThis + 8) + 0x110, pThis);
    return pThis;
}
