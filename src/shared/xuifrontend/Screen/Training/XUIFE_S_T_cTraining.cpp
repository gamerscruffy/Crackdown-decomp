// z:\rtw\depts\prog\libraries\shared\xuifrontend\Screen/Training/XUIFE_S_T_cTraining.cpp (raw-offset pass; class not modelled)
// owner evidence: constructor 82658D78 allocates with this assert path (L"footer1", L"video"); the member below follows it

#include <stddef.h>
#include <xtl.h>
#include <xui.h>
#include <string>

extern int Linear_82658CF8(int p0, int p1);  // retail 82658CF8
extern int sub_826E04C8(int hObj);           // retail 826E04C8
extern void* sub_82381650(unsigned size, unsigned align, const char* file, unsigned line); // operator_new
extern char Glob_820E67CC[], Glob_820E61E8[], Glob_820E691C[], Glob_820E60E4[], Glob_820E681C[]; // vtables (retail addresses)
extern char Glob_820E3D70[];                                   // retail 820E3D70 (source path string)
extern int g_n82DE44A8;                                        // retail 82DE44A8, instance counter
extern void sub_82627528(void* pThis, int a, void* pB, int nZero); // base constructor
extern void sub_8265D338(void* pThis, void* pParam);           // retail 8265D338
extern void* XUIFE_SingletonInstance_82692260();
extern void* sub_82695410(void* pSingleton, HXUIOBJ hChild);
extern void* sub_82659470(void* pMem);                         // retail 82659470 (0x18-byte ref-counted tab set ctor)
extern void sub_82695300(void* pRef);
extern void* XUIFE_XUI_cElement_FindChild_82690F68(char* pThis, const std::wstring& rName);
extern void XUIFE_U_cObserverSet_Add_82696898(void* pSet, void* pOwner, unsigned long long pmf, unsigned long long nZero); // retail 82696898
extern void sub_8265D630(void* pThis, void* pChild, int nValue); // retail 8265D630
extern void sub_82659160();  // retail 82659160 (observer handler, member-function pointer {fn, 0})
extern void sub_82659218();  // retail 82659218 (observer handler)


// retail 82658D78: PROVISIONAL name; screen constructor (virtual base at +0x4). Holds a ref to the tab set at +0x88, looks up the "footer1" child (+0x9C) and
// the "video" child (+0x90) and registers this as an observer of every entry's element.
void* XUIFE_S_T_cTraining_Ctor_82658D78(char* pThis, int a, char* pParam)
{
    HXUIOBJ hChild = 0;
    char* pRef = pThis + 0x88;
    *(void**)(pThis + 4) = Glob_820E67CC;
    *(void**)(pThis + 0xD8) = Glob_820E61E8;
    *(int*)(pThis + 0xDC) = 0;
    ++g_n82DE44A8;
    sub_82627528(pThis, a, pParam, 0);
    *(void**)pThis = Glob_820E691C;
    *(void**)(pThis + *(int*)(*(int*)(pThis + 4) + 4) + 4) = Glob_820E60E4;
    *(void**)pRef = Glob_820E681C;
    *(int*)(pRef + 4) = 0;
    sub_8265D338(pThis + 0x94, pParam);
    {
        std::wstring sName(L"footer1");
        XuiElementGetChildById(*(HXUIOBJ*)(pParam + 4), sName.c_str(), &hChild);
        *(void**)(pThis + 0x9C) = sub_82695410(XUIFE_SingletonInstance_82692260(), hChild);
    }
    char* pTabs = 0;
    char* pMem = (char*)sub_82381650(0x18, 0x34, Glob_820E3D70, 0x2D);
    if (pMem != 0)
        pTabs = (char*)sub_82659470(pMem);
    sub_82695300(pRef);
    *(char**)(pRef + 4) = pTabs;
    if (pTabs != 0)
        ++*(int*)(pTabs + 4);
    {
        std::wstring sName(L"video");
        *(void**)(pThis + 0x90) = XUIFE_XUI_cElement_FindChild_82690F68(pParam, sName);
    }
    char* pIt = *(char**)(*(char**)(pThis + 0x8C) + 0xC);
    if (*(char**)(*(char**)(pThis + 0x8C) + 0x10) != pIt)
    {
        do
        {
            char* pEntry = (char*)Linear_82658CF8((int)pThis, (int)pIt);
            XUIFE_U_cObserverSet_Add_82696898(pEntry + 0x34, pThis, (unsigned long long)(unsigned)&sub_82659160 << 32, 0);
            XUIFE_U_cObserverSet_Add_82696898(pEntry + 0xC, pThis, (unsigned long long)(unsigned)&sub_82659218 << 32, 0);
            sub_8265D630(pThis + 0x94, pEntry != 0 ? pEntry + 4 : 0, *(int*)(pIt + 0x40));
            pIt += 0x44;
        } while (*(char**)(*(char**)(pThis + 0x8C) + 0x10) != pIt);
    }
    return pThis;
}

// retail 826590B8: PROVISIONAL name; returns the first 0x44-byte entry of the list at +0x8C whose element is enabled, or 0
char* XUIFE_S_T_cTraining_FindEnabledEntry_826590B8(char* pThis)
{
    char* pList = *(char**)(pThis + 0x8C);
    char* pEnd = *(char**)(pList + 0x10);
    for (char* pIt = *(char**)(pList + 0xC); pIt != pEnd; pIt += 0x44)
    {
        if (sub_826E04C8(*(int*)(Linear_82658CF8((int)pThis, (int)pIt) + 4)) != 0)
            return pIt;
        pEnd = *(char**)(*(char**)(pThis + 0x8C) + 0x10);
    }
    return 0;
}
