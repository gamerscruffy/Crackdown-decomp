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

extern int sub_826E0418(int hObj);  // retail 826E0418
extern char* XUIFE_SingletonInstance_82690D38();

// retail 82637E20: PROVISIONAL name (method of the tab set built by 82637610); finds the first tab entry (8-byte entries in the
// vector at +0x18/+0x1C) accepted by 826E0418 and stores its second word into the singleton at +4.
int XUIFE_S_DS_cTabSet_Unknown82637E20(char* pThis)
{
    int* pFound = 0;
    int* pEnd = *(int**)(pThis + 0x1C);
    for (int* it = *(int**)(pThis + 0x18); it != pEnd && pFound == 0; it += 2)
    {
        if (sub_826E0418(*(int*)(*it + 4)) != 0)
            pFound = it;
    }
    char* pSingleton = XUIFE_SingletonInstance_82690D38();
    *(int*)(pSingleton + 4) = pFound[1];
    return 0;
}

extern int Linear_8269BAF0(int hObj, const wchar_t* pText); // retail 8269BAF0
extern int Linear_8269B820(int hObj, int nShow);            // retail 8269B820

// retail 82637EB0: PROVISIONAL name (tab set owner as above); shows the logo image (element at +0x10) of the first tab entry
// accepted by 826E0418, chosen by the entry's region id (+0x64 of its second word): 4 / 5 / other. When none is accepted the
// element at +0x24 decides whether the fallback logo is shown. (string-to-case mapping PROVISIONAL, from string address order)
int XUIFE_S_DS_cTabSet_UpdateLogo_82637EB0(char* pThis)
{
    int* pEnd = *(int**)(pThis + 0x1C);
    for (int* it = *(int**)(pThis + 0x18); it != pEnd; it += 2)
    {
        if (sub_826E0418(*(int*)(*it + 4)) != 0)
        {
            int nRegion = *(int*)(it[1] + 100);
            std::wstring sPath;
            if (nRegion == 4)
                sPath = L"vfs://xui-assets-3/corporation-logo-big.png";
            else if (nRegion == 5)
                sPath = L"vfs://xui-assets-3/tojina-logo-big.png";
            else
                sPath = L"vfs://xui-assets-3/agency-logo-big.png";
            Linear_8269BAF0(*(int*)(*(char**)(pThis + 0x10) + 4), sPath.c_str());
            Linear_8269B820(*(int*)(*(char**)(pThis + 0x10) + 4), 1);
            return 0;
        }
    }
    int bShow = sub_826E0418(*(int*)(*(char**)(pThis + 0x24) + 4));
    if (bShow != 0)
        Linear_8269BAF0(*(int*)(*(char**)(pThis + 0x10) + 4), L"vfs://xui-assets-3/losMuertos-big-logo-big.png");
    Linear_8269B820(*(int*)(*(char**)(pThis + 0x10) + 4), bShow != 0);
    return 0;
}
