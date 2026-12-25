// z:\rtw\depts\prog\libraries\shared\xuifrontend\Screen/Music/XUIFE_S_M_cMusic.cpp (raw-offset pass; class not modelled)
#include "fundamental/Memory.h"

extern char Glob_820E6100[]; // vtables (retail addresses)
extern char Glob_820E61E8[];
extern char Glob_820E691C[];
extern char Glob_820E6824[];
extern char Glob_820E6040[];
extern char Glob_820E681C[];
extern int g_n82DE44A8;          // retail 82DE44A8, instance counter
extern int g_nUnknown82DE2560;   // retail 82DE2560
extern void sub_82627528(void* pThis, int a, void* pB, int nZero); // base constructor
extern void sub_82697740(void* pThis);
extern void sub_82695300(void* pThis);
extern void* sub_826763C8(void* pMem, void* pB, int nArg, int c);
extern void* sub_82675A48(void* pMem, void* pB, int nArg);

// retail 82676160: PROVISIONAL name; screen constructor holding refs to a 0xA8-byte and a 0x38-byte child object
void* XUIFE_S_M_cMusic_Ctor_82676160(char* pThis, int a, void* pB)
{
    char* pObj = 0;
    char* pObj2 = 0;
    *(void**)(pThis + 4) = Glob_820E6100;
    *(void**)(pThis + 0x9C) = Glob_820E61E8;
    *(int*)(pThis + 0xA0) = 0;
    ++g_n82DE44A8;
    sub_82627528(pThis, a, pB, 0);
    *(void**)pThis = Glob_820E691C;
    *(void**)(pThis + *(int*)(*(int*)(pThis + 4) + 4) + 4) = Glob_820E6824;
    *(void**)(pThis + 0x88) = Glob_820E6040;
    *(int*)(pThis + 0x8C) = 0;
    *(void**)(pThis + 0x94) = Glob_820E681C;
    *(int*)(pThis + 0x98) = 0;
    *(int*)(pThis + 0x90) = g_nUnknown82DE2560;
    char* pMem = new ((eMemType)0x34, "z:\\rtw\\depts\\prog\\libraries\\shared\\xuifrontend\\Screen/Music/XUIFE_S_M_cMusic.cpp", 0x2a) char[0xA8];
    if (pMem != 0)
        pObj = (char*)sub_826763C8(pMem, pB, *(int*)(pThis + 0x90), 1);
    sub_82697740(pThis + 0x88);
    *(char**)(pThis + 0x8C) = pObj;
    if (pObj != 0)
        ++*(int*)(pObj + *(int*)(*(int*)(pObj + 4) + 4) + 8);
    char* pMem2 = new ((eMemType)0x34, "z:\\rtw\\depts\\prog\\libraries\\shared\\xuifrontend\\Screen/Music/XUIFE_S_M_cMusic.cpp", 0x2b) char[0x38];
    if (pMem2 != 0)
        pObj2 = (char*)sub_82675A48(pMem2, pB, *(int*)(pThis + 0x90));
    sub_82695300(pThis + 0x94);
    *(char**)(pThis + 0x98) = pObj2;
    if (pObj2 != 0)
        ++*(int*)(pObj2 + 4);
    return pThis;
}
