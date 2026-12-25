// z:\rtw\depts\prog\libraries\shared\xuifrontend\Screen/RollOfHonour/XUIFE_S_ROH_cTextStatistic.cpp (raw-offset pass; class not modelled)
#include <new>
#include <string>
#include "fundamental/Memory.h"

extern char Glob_820E681C[]; // vtables (retail addresses)
extern void sub_82695300(void* pThis);
extern char Glob_820E6530[];
extern int Linear_8264F3F0(int p0, int p1);
extern char Glob_820E6360[]; // retail 820E6360 (base vtable)
extern int g_n82DE44A8;      // instance counter

extern int sub_8269B320(int pObj, float* pOut1, float* pOut2); // retail 8269B320: XuiSendMessage wrapper, HRESULT

// retail 8264F060: PROVISIONAL name; base constructor: sets the vtable, counts the instance, builds the scene reference at +8 (shared
// copy of pRef's object, refcount at +4) and clears the flag at +0x10.
char* sub_8264F060(char* pThis, char* pRef)
{
    char* pSub = pThis + 8;
    *(void**)pThis = Glob_820E6360;
    *(int*)(pThis + 4) = 0;
    *(void**)pSub = Glob_820E681C;
    *(int*)(pSub + 4) = 0;
    ++g_n82DE44A8;
    sub_82695300(pSub);
    char* pObj = *(char**)(pRef + 4);
    if (pObj == 0)
    {
        *(int*)(pSub + 4) = 0;
        *(pThis + 0x10) = 0;
        return pThis;
    }
    *(char**)(pSub + 4) = pObj;
    ++*(int*)(pObj + 4);
    *(pThis + 0x10) = 0;
    return pThis;
}

// retail 8264F398 PROVISIONAL name: queries the two floats of the widget's element (this+0xC -> +8 -> +4) and returns the second one truncated to int
int XUIFE_S_ROH_cTextStatistic_GetExtent_8264F398(char* pThis)
{
    float fA, fB;
    char* p = *(char**)(pThis + 0xC);
    p = *(char**)(p + 8);
    sub_8269B320(*(int*)(p + 4), &fA, &fB);
    return (int)fB;
}

// retail 8264F568: PROVISIONAL name; constructor, hands a 0x2C-byte widget built from the .xur scene to the base
void* XUIFE_S_ROH_cTextStatistic_Ctor_8264F568(char* pThis)
{
    char* pMem = new ((eMemType)52, "z:\\rtw\\depts\\prog\\libraries\\shared\\xuifrontend\\Screen/RollOfHonour/XUIFE_S_ROH_cTextStatistic.cpp", 0x21) char[0x2C];
    char* pObj = 0;
    if (pMem != 0)
    {
        std::wstring sScene(L"vfs://roll of honour/text statistic.xur");
        pObj = (char*)Linear_8264F3F0((int)pMem, (int)&sScene);
    }
    struct { void* m_pVtbl; char* m_pObj; } ref;
    ref.m_pObj = pObj;
    ref.m_pVtbl = Glob_820E681C;
    if (pObj != 0)
        ++*(int*)(pObj + 4);
    sub_8264F060(pThis, (char*)&ref);
    ref.m_pVtbl = Glob_820E681C;
    sub_82695300(&ref);
    *(void**)pThis = Glob_820E6530;
    new (pThis + 0x14) std::wstring();
    new (pThis + 0x30) std::wstring();
    return pThis;
}
