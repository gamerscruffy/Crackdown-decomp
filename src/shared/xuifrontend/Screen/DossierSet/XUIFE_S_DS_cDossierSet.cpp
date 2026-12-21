// z:\rtw\depts\prog\libraries\shared\xuifrontend\Screen/DossierSet/XUIFE_S_DS_cDossierSet.cpp (raw-offset pass; class not modelled)
#include "fundamental/Memory.h"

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
