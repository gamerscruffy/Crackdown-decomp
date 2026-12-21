// z:\rtw\depts\prog\libraries\shared\xuifrontend\Screen/RollOfHonour/XUIFE_S_ROH_cTextStatistic.cpp (raw-offset pass; class not modelled)
#include <new>
#include <string>
#include "fundamental/Memory.h"

extern char Glob_820E681C[]; // vtables (retail addresses)
extern void sub_82695300(void* pThis);
extern char Glob_820E6530[];
extern int Linear_8264F3F0(int p0, int p1);
extern void sub_8264F060(void* pThis, void* pRef);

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
