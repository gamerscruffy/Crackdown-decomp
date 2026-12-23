// z:\rtw\depts\prog\libraries\shared\xuifrontend\Screen/RollOfHonour/XUIFE_S_ROH_cTextStatistic.cpp (raw-offset pass; class not modelled)
#include <new>
#include <string>
#include "fundamental/Memory.h"

extern char Glob_820E681C[]; // vtables (retail addresses)
extern void sub_82695300(void* pThis);
extern char Glob_820E6530[];
extern int Linear_8264F3F0(int p0, int p1);
extern void sub_8264F060(void* pThis, void* pRef);

extern void sub_8269B320(int pElement, float* pA, float* pB);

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
    sub_8264F060(pThis, &ref);
    ref.m_pVtbl = Glob_820E681C;
    sub_82695300(&ref);
    *(void**)pThis = Glob_820E6530;
    new (pThis + 0x14) std::wstring();
    new (pThis + 0x30) std::wstring();
    return pThis;
}
