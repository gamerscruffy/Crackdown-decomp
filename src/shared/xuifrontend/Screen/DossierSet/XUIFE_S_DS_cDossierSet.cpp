// z:\rtw\depts\prog\libraries\shared\xuifrontend\Screen/DossierSet/XUIFE_S_DS_cDossierSet.cpp (raw-offset pass; class not modelled)
#include "fundamental/Memory.h"
#include <string>
#include "fundamental/cString.h"

extern char Glob_820E61E8[]; // vtables (retail addresses)
extern char Glob_820E681C[];
extern int g_n82DE44A8;      // retail 82DE44A8, instance counter
extern void sub_82695300(void* pThis);
extern char Glob_820E617C[];
extern char Glob_820E691C[];
extern char Glob_820E5F68[];
extern void sub_82627528(void* pThis, int a, void* pB, int c);
extern void* sub_82637610(void* pMem, int a, void* pB);

// retail 82637528: PROVISIONAL name; screen constructor (virtual base at +0x4) holding a ref to the 0x84-byte tab set
void* XUIFE_S_DS_cDossierSet_Ctor_82637528(char* pThis, int a, void* pB)
{
    char* pRef = pThis + 0x88;
    char* pChild = 0;
    *(void**)(pThis + 4) = Glob_820E617C;
    *(void**)(pThis + 0x90) = Glob_820E61E8;
    *(int*)(pThis + 0x94) = 0;
    ++g_n82DE44A8;
    sub_82627528(pThis, a, pB, 0);
    *(void**)pThis = Glob_820E691C;
    *(void**)(pThis + *(int*)(*(int*)(pThis + 4) + 4) + 4) = Glob_820E5F68;
    *(void**)pRef = Glob_820E681C;
    *(int*)(pRef + 4) = 0;
    char* pMem = new ((eMemType)52, "z:\\rtw\\depts\\prog\\libraries\\shared\\xuifrontend\\Screen/DossierSet/XUIFE_S_DS_cDossierSet.cpp", 0x23) char[0x84];
    if (pMem != 0)
        pChild = (char*)sub_82637610(pMem, a, pB);
    sub_82695300(pRef);
    *(char**)(pRef + 4) = pChild;
    if (pChild != 0)
        ++*(int*)(pChild + 4);
    return pThis;
}

extern void* XUIFE_XUI_cElement_FindChild_82690F68(char* pThis, const std::wstring& rName);

// retail 82637CF8: PROVISIONAL name (method of the 0x84-byte tab set built by 82637610); finds the map-region child element
// of the element at +0xC: 4 = "shaiGen", 5 = "losMuertos", 6 = "volk" (case-to-name order PROVISIONAL, from string address order).
void* XUIFE_S_DS_cTabSet_FindRegionChild_82637CF8(char* pThis, int nRegion)
{
    std::wstring sName;
    if (nRegion == 4)
        sName = L"shaiGen";
    else if (nRegion == 5)
        sName = L"losMuertos";
    else if (nRegion == 6)
        sName = L"volk";
    else
        return 0;
    return XUIFE_XUI_cElement_FindChild_82690F68(*(char**)(pThis + 0xC), sName);
}

extern bool XUIFE_XUI_cElement_HasChild_82692EF8(char* pElement, const std::wstring& rName); // retail 82692EF8: element has a child of that name

// retail 8263AF70: PROVISIONAL name (same tab-set owner as above); finds the "Xui_Button_BossName<n+1>" child under the element at +0x74 (bAlt) or +0x78 (!bAlt).
void* XUIFE_S_DS_cTabSet_FindBossNameButton_8263AF70(char* pThis, int nIndex, char bAlt)
{
    std::wstring sName(Fun_Runtime::cString::Format(L"Xui_Button_BossName%d", nIndex + 1).c_str());
    char* pElem = *(char**)(pThis + (bAlt == 0 ? 0x78 : 0x74));
    if (XUIFE_XUI_cElement_HasChild_82692EF8(pElem, sName))
        return XUIFE_XUI_cElement_FindChild_82690F68(pElem, sName);
    return 0;
}

// retail 8263B038: PROVISIONAL name (same owner); finds the hidden tab button under the element at +0x74 ("Tab2", bAlt) or +0x78 ("Tab1").
void* XUIFE_S_DS_cTabSet_FindHiddenTabButton_8263B038(char* pThis, char bAlt)
{
    std::wstring sName(Fun_Runtime::cString::Format(bAlt != 0 ? L"XuiButton_Tab2 Hidden" : L"XuiButton_Tab1 Hidden").c_str());
    char* pElem = *(char**)(pThis + (bAlt != 0 ? 0x74 : 0x78));
    if (!XUIFE_XUI_cElement_HasChild_82692EF8(pElem, sName))
        return 0;
    return XUIFE_XUI_cElement_FindChild_82690F68(pElem, sName);
}
