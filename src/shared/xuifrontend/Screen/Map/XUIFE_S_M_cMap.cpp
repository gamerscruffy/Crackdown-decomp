// z:\rtw\depts\prog\libraries\shared\xuifrontend\Screen/Map/XUIFE_S_M_cMap.cpp (raw-offset pass)
#include "fundamental/Memory.h"
#include <string>

extern char Glob_820E617C[]; // vtables (retail addresses)
extern char Glob_820E61E8[];
extern char Glob_820E691C[];
extern char Glob_820E5F38[];
extern char Glob_820E68C0[];
extern int g_n82DE44A8;      // instance counter
extern void sub_82627528(void* pThis, int a, void* pB, int nZero); // base constructor
extern void sub_82695370(void* pThis);
extern void* sub_8263C6F8(void* pMem, void* pArg, int a);   // cIslandSetController ctor
extern void* XUIFE_SingletonInstance_8232ED50();
extern void* XUIFE_XUI_cElement_FindChild_82690F68(char* pThis, const std::wstring& rName);
extern void sub_826FA9E0(void* pElem, int a);

// retail 8263E700: PROVISIONAL name; constructor, builds the 0x150-byte cIslandSetController held by ref at +0x8C and
// hides the back button when the singleton's count at +0x10 is below 2
void* XUIFE_S_M_cMap_Ctor_8263E700(int* pThis, void* pUnused, void* pArg)
{
    int* pCtrl = 0;
    pThis[1] = (int)Glob_820E617C;
    pThis[0x24] = (int)Glob_820E61E8;
    pThis[0x25] = 0;
    ++g_n82DE44A8;
    sub_82627528(pThis, (int)pUnused, pArg, 0);
    pThis[0] = (int)Glob_820E691C;
    *(void**)((char*)pThis + *(int*)(pThis[1] + 4) + 4) = Glob_820E5F38;
    pThis[0x22] = (int)Glob_820E68C0;
    pThis[0x23] = 0;
    char* pMem = new ((eMemType)52, "z:\\rtw\\depts\\prog\\libraries\\shared\\xuifrontend\\Screen/Map/XUIFE_S_M_cMap.cpp", 0xD6) char[0x150];
    if (pMem != 0)
        pCtrl = (int*)sub_8263C6F8(pMem, pArg, 1);
    sub_82695370(pThis + 0x22);
    pThis[0x23] = (int)pCtrl;
    if (pCtrl != 0)
        ++*(int*)((char*)pCtrl + *(int*)(*pCtrl + 4) + 4);
    char* pSingleton = (char*)XUIFE_SingletonInstance_8232ED50();
    if (*(unsigned int*)(pSingleton + 0x10) < 2)
    {
        std::wstring sName(L"XuiBackButton1");
        char* pChild = (char*)XUIFE_XUI_cElement_FindChild_82690F68((char*)pArg, sName);
        sub_826FA9E0(*(void**)(pChild + 4), 0);
    }
    return pThis;
}
