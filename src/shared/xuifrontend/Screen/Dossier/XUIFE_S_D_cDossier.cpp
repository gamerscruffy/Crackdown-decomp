// z:\rtw\depts\prog\libraries\shared\xuifrontend\Screen/Dossier/XUIFE_S_D_cDossier.cpp (raw-offset pass; class not modelled)
// owner evidence: constructor 82633D30 allocates four objects with this assert path (z:\rtw\...\Screen/Dossier/XUIFE_S_D_cDossier.cpp,
// lines 0x32, 0x35, 0x38, 0x3B); string L"replayVideoButton"; made by MakeScreenObject_8268FE50
#include <stddef.h>
#include <xtl.h>
#include <xui.h>
#include <string>
#include "fundamental/Memory.h"

extern char Glob_820E6874[], Glob_820E687C[], Glob_820E61E8[], Glob_820E691C[], Glob_820E686C[], Glob_820E681C[], Glob_820E68C0[], Glob_820E6884[]; // vtables (retail addresses)
extern int g_n82DE44A8;                                        // retail 82DE44A8, instance counter
extern void sub_82627528(void* pThis, int a, void* pB, int nZero); // base constructor
extern void sub_826350F8(void* pThis, void* pParam, int nZero);
extern char* XUIFE_SingletonInstance_82690D38();
extern void sub_8260A250(void* pThis, int nValue);
extern void sub_82695300(void* pRef);                          // ref release (counter in object at +4)
extern void sub_82695370(void* pRef);                          // ref release (counter in virtual base)
extern void* sub_826345B0(void* pMem, void* pParam, void* pRef, int nOne);
extern void* sub_82635388(void* pMem, void* pParam, void* pRef, int nOne);
extern void* sub_82635798(void* pMem, void* pParam, void* pRef, int nOne);
extern void sub_826342B0(void* pThis);
extern void* XUIFE_XUI_cElement_FindChild_82690F68(char* pThis, const std::wstring& rName);
extern int Linear_826FA9E0(int hObj, int nValue);
extern void XUIFE_U_cObserverSet_Add_82696898(void* pSet, void* pOwner, unsigned long long pmf, unsigned long long nZero); // retail 82696898
extern int sub_82634208(char* pThis);                      // retail 82634208 (observer handler, member-function pointer {fn, 0})

#define DOSSIER_PATH "z:\\rtw\\depts\\prog\\libraries\\shared\\xuifrontend\\Screen/Dossier/XUIFE_S_D_cDossier.cpp"

// retail 82633D30: PROVISIONAL name; screen constructor (virtual base at +4). Builds the shared 0x38-byte object (+0xC0 singleton
// value, ref at +0xB8) and three sub-objects held in ref slots +0xA0/+0xA8/+0xB0, then finds "replayVideoButton" and either
// hides it or observes it
void* XUIFE_S_D_cDossier_Ctor_82633D30(char* pThis, int a, char* pParam)
{
    char* pRef0 = pThis + 0xA0;
    char* pRef1 = pThis + 0xA8;
    char* pRef2 = pThis + 0xB0;
    char* pRef3 = pThis + 0xB8;
    *(void**)(pThis + 4) = Glob_820E6874;
    *(void**)(pThis + 0x88) = Glob_820E687C;
    *(void**)(pThis + 0xC4) = Glob_820E61E8;
    ++g_n82DE44A8;
    *(int*)(pThis + 0xC8) = 0;
    sub_82627528(pThis, a, pParam, 0);
    sub_826350F8(pThis + 0x88, pParam, 0);
    *(void**)pThis = Glob_820E691C;
    *(void**)(pThis + *(int*)(*(int*)(pThis + 4) + 4) + 4) = Glob_820E686C;
    *(void**)pRef0 = Glob_820E681C;
    *(int*)(pRef0 + 4) = 0;
    *(void**)pRef1 = Glob_820E68C0;
    *(int*)(pRef1 + 4) = 0;
    *(void**)pRef2 = Glob_820E68C0;
    *(int*)(pRef2 + 4) = 0;
    *(void**)pRef3 = Glob_820E681C;
    *(int*)(pRef3 + 4) = 0;
    *(int*)(pThis + 0xC0) = *(int*)(XUIFE_SingletonInstance_82690D38() + 4);

    char* pObj;
    char* pMem = new ((eMemType)52, DOSSIER_PATH, 0x32) char[0x38];
    if (pMem != 0)
    {
        *(int*)(pMem + 4) = 0;
        *(void**)pMem = Glob_820E6884;
        ++g_n82DE44A8;
        sub_8260A250(pMem + 0x10, 1);
        pMem[8] = 0;
        pObj = pMem;
    }
    else
        pObj = 0;
    sub_82695300(pRef3);
    *(char**)(pRef3 + 4) = pObj;
    if (pObj != 0)
        ++*(int*)(pObj + 4);

    pMem = new ((eMemType)52, DOSSIER_PATH, 0x35) char[0x6C];
    if (pMem != 0)
    {
        char* p = (char*)sub_826345B0(pMem, pParam, pRef3, 1);
        pObj = p != 0 ? p + *(int*)(*(int*)(p + 4) + 4) + 4 : 0;
    }
    else
        pObj = 0;
    sub_82695300(pRef0);
    *(char**)(pRef0 + 4) = pObj;
    if (pObj != 0)
        ++*(int*)(pObj + 4);

    pMem = new ((eMemType)52, DOSSIER_PATH, 0x38) char[0x54];
    pObj = pMem != 0 ? (char*)sub_82635388(pMem, pParam, pRef3, 1) : 0;
    sub_82695370(pRef1);
    *(char**)(pRef1 + 4) = pObj;
    if (pObj != 0)
        ++*(int*)(pObj + *(int*)(*(int*)pObj + 4) + 4);

    pMem = new ((eMemType)52, DOSSIER_PATH, 0x3B) char[0x54];
    pObj = pMem != 0 ? (char*)sub_82635798(pMem, pParam, pRef3, 1) : 0;
    sub_82695370(pRef2);
    *(char**)(pRef2 + 4) = pObj;
    if (pObj != 0)
        ++*(int*)(pObj + *(int*)(*(int*)pObj + 4) + 4);

    sub_826342B0(pThis);
    char* pButton;
    {
        std::wstring sName(L"replayVideoButton");
        pButton = (char*)XUIFE_XUI_cElement_FindChild_82690F68(pParam, sName);
    }
    char* pShared = *(char**)(pThis + 0xC0);
    if (pShared[0xC4] == 0 && pShared[0xC5] == 0)
    {
        Linear_826FA9E0(*(int*)(pButton + 4), 0);
        return pThis;
    }
    XUIFE_U_cObserverSet_Add_82696898(pButton + 0x34, pThis, (unsigned long long)(unsigned)&sub_82634208 << 32, 0);
    return pThis;
}

extern void ReleaseAtNeg0C(char* p);                           // retail 826340F0
extern int Linear_82627640(int p0);                            // retail 82627640
extern void sub_82636060(void* pOutStr, int nId);              // builds the "Los Muertos/<name>" std::wstring
extern void sub_82636B40(void* pOutStr, int nId);              // builds the "Los_Muertos_silhouettes/<name>" std::wstring
extern int Linear_8269B820(int p0, int p1);
extern int Linear_8269BAF0(int p0, int p1);
extern void sub_82659760(int a, int b, int c);                 // retail 82659760 (message/sound trigger)
extern void sub_826504D8(char* pObj, int nValue);
extern char* g_p835AA6C4;                                      // retail 835AA6C4
extern char* g_p82DE27E4;                                      // retail 82DE27E4
extern char* g_p82DE3EA8;                                      // retail 82DE3EA8 (non-null while loading)

// retail 82634148: PROVISIONAL name; destructor body run from the secondary-base deleting dtor (82634078) with pSub = this + 0xC4:
// restores the vtables, releases the ref slots +0xB8/+0xB0/+0xA8/+0xA0 and the +0x88 sub-base
void XUIFE_S_D_cDossier_DtorBody_82634148(char* pSub)
{
    *(void**)(pSub - 0xC4) = Glob_820E691C;
    *(void**)(*(int*)(*(int*)(pSub - 0xC0) + 4) + pSub - 0xC0) = Glob_820E686C;
    *(void**)(pSub - 0xC) = Glob_820E681C;
    sub_82695300(pSub - 0xC);
    *(void**)(pSub - 0x14) = Glob_820E68C0;
    sub_82695370(pSub - 0x14);
    *(void**)(pSub - 0x1C) = Glob_820E68C0;
    sub_82695370(pSub - 0x1C);
    *(void**)(pSub - 0x24) = Glob_820E681C;
    sub_82695300(pSub - 0x24);
    char* pBase = (pSub - 0xC4 == 0) ? 0 : pSub - 0x3C;
    ReleaseAtNeg0C(pBase + 0x18);
    Linear_82627640((int)(pSub - 0x3C));
}

// retail 82634208: PROVISIONAL name; "replayVideoButton" observer handler (registered by the constructor). While loading it posts
// 82659760(0, 0x180, 0x2A7); otherwise sets a flag on the shared object (+0xC0) and forwards to 826504D8
int sub_82634208(char* pThis)
{
    if (g_p82DE3EA8 != 0)
    {
        sub_82659760(0, 0x180, 0x2A7);
        return 1;
    }
    char* pShared = *(char**)(pThis + 0xC0);
    char* pTarget;
    if (pShared[0xC5] == 0)
    {
        if (pShared[0xC4] == 0)
            return 1;
        (*(char**)(pThis + 0xC0))[0xC4] = 1;
        pTarget = *(char**)(pThis + 0xC0) + 0x8C;
    }
    else
    {
        pShared[0xC6] = 1;
        pTarget = *(char**)(pThis + 0xC0) + 0xA8;
    }
    sub_826504D8(pTarget, 1);
    return 1;
}

// retail 826342B0: PROVISIONAL name; called by the constructor: for each 12-byte entry of the vector at +0x94..+0x98 (entry[0] text
// element, [1] image element, [2] character info) shows either the "Los Muertos/<name>" picture or the silhouette, and sets the label
void sub_826342B0(void* pThisV)
{
    char* pThis = (char*)pThisV;
    char* pEntry = *(char**)(pThis + 0x94);
    if (*(char**)(pThis + 0x98) == pEntry)
        return;
    do
    {
        char* pGlobal = g_p835AA6C4;
        char cFlag = pGlobal[0x29C];
        char bA;
        if (cFlag == 0)
            bA = pGlobal[0x2C0] == 0 ? *(char*)(*(char**)(pEntry + 8) + 0x90) : 1;
        else
            bA = 1;
        char bB;
        if (g_p82DE27E4 == 0 || 1 < (unsigned)(*(int*)(g_p82DE27E4 + 0x304) - 3))
            bB = (cFlag == 0) ? *(char*)(*(char**)(pEntry + 8) + 0x94) : 1;
        else
            bB = 0;
        __declspec(align(8)) char aStr[sizeof(std::wstring)];
        std::wstring* pStr = (std::wstring*)aStr;
        int nId = *(int*)(*(char**)(pEntry + 8) + 0x20);
        if (bA == 0 || bB != 0)
        {
            if (bB == 0)
            {
                Linear_8269B820(*(int*)(*(char**)(pEntry + 4) + 4), 0);
                sub_82636B40(pStr, nId);
            }
            else
            {
                Linear_8269B820(*(int*)(*(char**)(pEntry + 4) + 4), 1);
                sub_82636060(pStr, nId);
            }
        }
        else
        {
            Linear_8269B820(*(int*)(*(char**)(pEntry + 4) + 4), 0);
            sub_82636060(pStr, nId);
        }
        Linear_8269BAF0(*(int*)(*(char**)pEntry + 4), (int)pStr->c_str());
        pStr->~basic_string();
        pEntry += 12;
    } while (*(char**)(pThis + 0x98) != pEntry);
}
